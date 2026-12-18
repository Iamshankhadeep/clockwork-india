#include "gallery.h"
#import <CoreGraphics/CoreGraphics.h>
#import <ImageIO/ImageIO.h>
#import <Metal/Metal.h>
#include <charconv>
#include <unistd.h>

static_assert(sizeof(Vertex) == 16 && sizeof(Frame) == 256 && sizeof(Cell) == 160 &&
              sizeof(Speck) == 32);

using namespace std::chrono;
auto startTime = steady_clock::now();
double elapsed() {
    return duration<double>(steady_clock::now() - startTime).count();
}
id<MTLDevice> dev;
id<MTLCommandQueue> commands;
id<MTLLibrary> lib;
id<MTLComputePipelineState> pipeline(const char *name) {
    NSError *error = nil;
    auto f = [lib newFunctionWithName:[NSString stringWithUTF8String:name]];
    if (!f) {
        fprintf(stderr, "no %s\n", name);
        exit(1);
    }
    auto r = [dev newComputePipelineStateWithFunction:f error:&error];
    if (!r) {
        NSLog(@"%@", error);
        exit(1);
    }
    return r;
}
id<MTLBuffer> buf(size_t n, void *v = nullptr) {
    auto b = v ? [dev newBufferWithBytes:v length:n options:MTLResourceStorageModeShared]
               : [dev newBufferWithLength:n options:MTLResourceStorageModeShared];
    if (!b)
        throw runtime_error("Metal buffer allocation failed. Try a smaller frame.");
    return b;
}
id<MTLTexture> tex(int w, int h, MTLPixelFormat fmt = MTLPixelFormatRGBA16Float) {
    auto d = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:w height:h mipmapped:NO];
    d.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite;
    d.storageMode = MTLStorageModePrivate;
    auto texture = [dev newTextureWithDescriptor:d];
    if (!texture)
        throw runtime_error("Metal texture allocation failed. Try a smaller frame.");
    return texture;
}
void dispatch(id<MTLComputeCommandEncoder> ce, int w, int h) {
    [ce dispatchThreads:MTLSizeMake(w, h, 1) threadsPerThreadgroup:MTLSizeMake(16, 8, 1)];
    [ce endEncoding];
}
void complete(id<MTLCommandBuffer> cb) {
    [cb commit];
    [cb waitUntilCompleted];
    if (cb.error) {
        NSLog(@"%@", cb.error);
        exit(1);
    }
}

// ImageIO keeps the standalone demo independent of fonts, Python and encoders.
void png(const void *pixels, int width, int height) {
    auto space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto provider = CGDataProviderCreateWithData(nullptr, pixels, 3 * width * height, nullptr);
    auto image = CGImageCreate(width, height, 8, 24, 3 * width, space, kCGImageAlphaNone, provider,
                               nullptr, false, kCGRenderingIntentDefault);
    CGDataProviderRelease(provider);
    CGColorSpaceRelease(space);
    if (!image)
        throw runtime_error("Cannot create RGB image");
    NSMutableData *bytes = [NSMutableData data];
    auto destination = CGImageDestinationCreateWithData((__bridge CFMutableDataRef)bytes,
                                                        CFSTR("public.png"), 1, nullptr);
    if (!destination) {
        CGImageRelease(image);
        throw runtime_error("Cannot create image encoder");
    }
    CGImageDestinationAddImage(destination, image, nullptr);
    bool ok = CGImageDestinationFinalize(destination);
    CFRelease(destination);
    CGImageRelease(image);
    if (!ok || fwrite(bytes.bytes, 1, bytes.length, stdout) != bytes.length)
        throw runtime_error("Failed writing PNG");
}

int number(const char *value, int low, int high) {
    int n;
    const auto end = value + strlen(value);
    auto [next, ec] = from_chars(value, end, n);
    if (ec != errc() || next != end || n < low || n > high)
        throw invalid_argument(string("Expected an integer in [") + to_string(low) + ", " +
                               to_string(high) + "], got " + value);
    return n;
}

int run(int argc, char **argv) {
    if (argc != 8) {
        fprintf(stderr, "Usage: build/clockwork {demo|study|frame|cover|sequence} "
                        "width height samples first "
                        "stop subframes\n"
                        "Frames are zero-based, stop is exclusive. Redirect stdout "
                        "to a PNG, or pipe "
                        "sequence RGB48LE to FFmpeg.\n");
        return 1;
    }
    const string mode = argv[1];
    const bool video = mode == "sequence";
    makingCover = mode == "cover";
    offlineDemo = mode == "demo" || mode == "study";
    if (!video && !makingCover && !offlineDemo && mode != "frame")
        throw invalid_argument("Unknown render mode");
    const int W = number(argv[2], 160, 4096), H = number(argv[3], 64, 4096),
              spp = number(argv[4], 1, 4096), begin = number(argv[5], 0, 2571),
              end = (!video && string(argv[6]) == "-") ? begin + 1 : number(argv[6], 1, 2572),
              sub = number(argv[7], 1, spp);
    if (W * H > 4096 * 2160)
        throw invalid_argument("Maximum pixel count is 4096 x 2160");
    if (begin >= end || (!video && end != begin + 1))
        throw invalid_argument("Stills require one frame, sequences a non-empty range");
    if (makingCover && (begin != (W > H ? 33 : 22) || sub != 1))
        throw invalid_argument("Use 33 for landscape or 22 for portrait covers "
                               "with one shutter sample");
    if (isatty(fileno(stdout)))
        throw invalid_argument("Redirect binary output to a file, or use make demo");
    Wpx = W;
    Hpx = H;
    if (spp % sub != 0)
        throw invalid_argument("Samples must be divisible by subframes");
    dev = MTLCreateSystemDefaultDevice();
    if (!dev || !dev.supportsRaytracing)
        throw runtime_error("This renderer needs a Metal device with ray tracing support.");
    commands = [dev newCommandQueue];
    if (!commands)
        throw runtime_error("Cannot create a Metal command queue");
    NSError *err = nil;
    NSString *s = [NSString stringWithContentsOfFile:@"src/shader.metal"
                                            encoding:NSUTF8StringEncoding
                                               error:&err];
    if (!s)
        throw runtime_error("Cannot open src/shader.metal. Run from the repository root.");
    if (makingCover)
        s = [@"#define CLOCKWORK_COVER 1\n" stringByAppendingString:s];
    if (mode == "study")
        s = [@"#define CLOCKWORK_STUDY 1\n" stringByAppendingString:s];
    lib = [dev newLibraryWithSource:s options:nil error:&err];
    if (!lib) {
        NSLog(@"%@", err);
        return 2;
    }
    auto trace = pipeline("trace");
    auto post = pipeline("post");
    auto blur = pipeline("blur");
    auto reduce = pipeline("down");
    auto img = tex(W, H, MTLPixelFormatRGBA32Float);
    auto fin = tex(W, H);
    auto aux = tex(W, H);
    auto lens = pipeline("lensDenoise");
    id<MTLTexture> bloom[6], tmp[6];
    for (int i = 0; i < 6; i++) {
        bloom[i] = tex(W >> (i + 1), H >> (i + 1));
        tmp[i] = tex(W >> (i + 1), H >> (i + 1));
    }
    auto out = buf(W * H * 6);
    auto descAlpha = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm
                                                                        width:2304
                                                                       height:3456
                                                                    mipmapped:YES];
    descAlpha.storageMode = MTLStorageModeShared;
    descAlpha.usage = MTLTextureUsageShaderRead;
    auto label = [dev newTextureWithDescriptor:descAlpha];
    if (!label)
        throw runtime_error("Cannot allocate the label texture");
    {
        vector<unsigned char> a(2304 * 3456);
        if (!offlineDemo && !makingCover) {
            Input input("labels.raw");
            input.read(a.data(), a.size());
            input.finish();
        }
        [label replaceRegion:MTLRegionMake2D(0, 0, 2304, 3456)
                 mipmapLevel:0
                   withBytes:a.data()
                 bytesPerRow:2304];
        auto cb = [commands commandBuffer];
        auto blit = [cb blitCommandEncoder];
        [blit generateMipmapsForTexture:label];
        [blit endEncoding];
        complete(cb);
    }
    fprintf(stderr, "%.2fs | %s | %d x %d | %d samples\n", elapsed(), dev.name.UTF8String, W, H, spp);
    for (int fi = begin; fi < end; ++fi) {
        @autoreleasepool {
            double t = elapsed(), bt = 0, gt = 0;
            for (int it = 0; it < sub; it++) {
                @autoreleasepool {
                    double g1 = elapsed();
                    // Stratify the 0.56-frame exposure. Rebuild moving geometry at each
                    // subframe.
                    T = (fi + .50f + ((it + .5f) / sub - .5f) * .56f) / 24.f;
                    if (makingCover)
                        jacket::set(begin);
                    else
                        create();
                    if (offlineDemo)
                        fr.text = F{};
                    if (g.vv.size() != 3 * g.mm.size() || g.mm.empty())
                        throw runtime_error("Invalid triangle mesh");
                    fr.params = F{float(W), float(H), float(spp), float(fi)};
                    fr.ctl.w = video ? 1 : 0;
                    gt += elapsed() - g1;
                    auto vb = buf(g.vv.size() * sizeof(Vertex), g.vv.data());
                    auto mb = buf(g.mm.size() * 4, g.mm.data());
                    auto tri = [MTLAccelerationStructureTriangleGeometryDescriptor descriptor];
                    tri.vertexBuffer = vb;
                    tri.vertexStride = sizeof(Vertex);
                    tri.triangleCount = g.mm.size();
                    tri.opaque = YES;
                    auto desc = [MTLPrimitiveAccelerationStructureDescriptor descriptor];
                    desc.geometryDescriptors = @[ tri ];
                    desc.usage = MTLAccelerationStructureUsageNone;
                    auto sizes = [dev accelerationStructureSizesWithDescriptor:desc];
                    auto accel = [dev newAccelerationStructureWithSize:sizes.accelerationStructureSize];
                    auto scratch = [dev newBufferWithLength:sizes.buildScratchBufferSize
                                                    options:MTLResourceStorageModePrivate];
                    if (!accel || !scratch)
                        throw runtime_error("Cannot allocate the ray tracing acceleration structure");
                    auto ac = [commands commandBuffer];
                    auto bu = [ac accelerationStructureCommandEncoder];
                    [bu buildAccelerationStructure:accel
                                        descriptor:desc
                                     scratchBuffer:scratch
                               scratchBufferOffset:0];
                    [bu endEncoding];
                    [ac commit];
                    int batch = max(1, min(16, 12500000 / (W * H)));
                    int num = spp / sub;
                    // Bounded dispatches keep the GPU responsive at 4K and high sample
                    // counts.
                    NSMutableArray<id<MTLCommandBuffer>> *batches = [NSMutableArray array];
                    for (int offset = 0; offset < num; offset += batch) {
                        auto cb = [commands commandBuffer];
                        auto ce = [cb computeCommandEncoder];
                        [ce setComputePipelineState:trace];
                        [ce setBuffer:vb offset:0 atIndex:0];
                        [ce setBuffer:mb offset:0 atIndex:1];
                        [ce setAccelerationStructure:accel atBufferIndex:2];
                        [ce setBytes:&fr length:sizeof(Frame) atIndex:3];
                        simd_int4 iter = {offset * sub + it, min(batch, num - offset), sub, it};
                        [ce setBytes:&iter length:16 atIndex:4];
                        [ce setTexture:img atIndex:0];
                        dispatch(ce, W, H);
                        [cb commit];
                        [batches addObject:cb];
                    }
                    [batches.lastObject waitUntilCompleted];
                    bt += ac.GPUEndTime - ac.GPUStartTime;
                    if (ac.error) {
                        NSLog(@"%@", ac.error);
                        return 3;
                    }
                    for (id<MTLCommandBuffer> batch in batches)
                        if (batch.error) {
                            NSLog(@"%@", batch.error);
                            return 3;
                        }
                }
            }
            // Denoise in two passes, build a six-level bloom pyramid, then composite.
            auto cb = [commands commandBuffer];
            for (int dir = 0; dir < 2; dir++) {
                auto ce = [cb computeCommandEncoder];
                [ce setComputePipelineState:lens];
                [ce setTexture:dir ? aux : img atIndex:0];
                [ce setTexture:dir ? fin : aux atIndex:1];
                [ce setBytes:&fr length:sizeof(Frame) atIndex:0];
                [ce setBytes:&dir length:4 atIndex:1];
                dispatch(ce, W, H);
            }
            for (int j = 0; j < 6; j++) {
                int w = W >> (j + 1), h = H >> (j + 1);
                auto ce = [cb computeCommandEncoder];
                [ce setComputePipelineState:reduce];
                [ce setTexture:j ? bloom[j - 1] : fin atIndex:0];
                [ce setTexture:bloom[j] atIndex:1];
                [ce setBytes:&j length:4 atIndex:0];
                dispatch(ce, w, h);
                for (int dir = 0; dir < 2; dir++) {
                    auto b = [cb computeCommandEncoder];
                    [b setComputePipelineState:blur];
                    [b setTexture:dir ? tmp[j] : bloom[j] atIndex:0];
                    [b setTexture:dir ? bloom[j] : tmp[j] atIndex:1];
                    [b setBytes:&dir length:4 atIndex:0];
                    dispatch(b, w, h);
                }
            }
            auto cp = [cb computeCommandEncoder];
            [cp setComputePipelineState:post];
            [cp setBytes:&fr length:sizeof(Frame) atIndex:0];
            [cp setBuffer:out offset:0 atIndex:1];
            auto motesBuffer = buf(motesList.size() * sizeof(Speck), motesList.data());
            auto binsBuffer = buf(bins.size() * sizeof(Cell), bins.data());
            [cp setBuffer:motesBuffer offset:0 atIndex:2];
            [cp setBuffer:binsBuffer offset:0 atIndex:3];
            [cp setTexture:fin atIndex:0];
            for (int j = 0; j < 6; j++)
                [cp setTexture:bloom[j] atIndex:j + 1];
            [cp setTexture:label atIndex:7];
            dispatch(cp, W, H);
            complete(cb);
            fprintf(stderr,
                    "frame %04d (%.3fs) %zu tris | geo %.3f bvh %.3f | %.3fs | total "
                    "%.2fs\n",
                    fi, T, g.mm.size(), gt, bt, elapsed() - t, elapsed());

            if (video) {
                const size_t bytes = size_t(W) * H * 6;
                if (fwrite(out.contents, 1, bytes, stdout) != bytes)
                    throw runtime_error("Failed writing frame");
            } else
                png(out.contents, W, H);
        }
    }
    if (fflush(stdout) != 0)
        throw runtime_error("Failed flushing output");
    return 0;
}
int main(int argc, char **argv) {
    @autoreleasepool {
        try {
            return run(argc, argv);
        } catch (const std::exception &e) {
            fprintf(stderr, "clockwork: %s\n", e.what());
            return 1;
        }
    }
}
