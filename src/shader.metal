#include <metal_raytracing>
#include <metal_stdlib>
using namespace metal;
using namespace raytracing;
typedef float3 V;
typedef float4 F;
constant float tau = 6.28318530718f;
constant V X = V(1, 0, 0), Y = V(0, 1, 0), Z = V(0, 0, 1);
// The matching CPU-side definitions live in core.h.
struct Frame {
    F eye, right, up, forward;
    F light, haze, grade, fx, ctl, params;
    F other, point;
    F text, title, tint, sky;
};
struct Vertex {
    packed_float3 p;
    uint n;
};
enum {
    EBON = 1,
    BRONZE,
    GOLD,
    BRASS,
    DARKGOLD,
    STEEL,
    TEAL,
    WOOD,
    WALNUT,
    STONE,
    MARBLE,
    IVORY,
    RUBY,
    OXIDE,
    BLACK,
    GLASS,
    LAMP,
    WATER,
    COPPER,
    GREEN,
    RED,
    SLATE,
    ROOF,
    CREAM,
    JADE,
    AMBER,
    YELLOW,
    INK,
    TAN,
    PEARL,
    ROSE,
    PAPER,
    ENAMEL,
    SILVER,
    PLATINUM,
    SKIN,
    BLUE,
    GLOW,
    MOSS,
    SAND,
    RIVER,
    BRICK,
    CHALK,
    DIM,
    CHAIN,
    ORANGE,
    LEAF,
    NIGHT,
    FROST,
    WINE,
    MAP,
    LETTER,
    RAIL,
    GOLDLEAF,
    MIRROR,
    RELIEF,
    SEA,
    HIMALAYA,
    BEACON
};
uint hash32(uint x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}
float u01(uint x) {
    return float(hash32(x) >> 8) * 5.96046448e-8f;
}
float h3(uint3 d) {
    return u01(d.x * 1234567u + d.y * 7219145u + d.z * 67321993u);
}
float noise(V x) {
    uint3 b = as_type<uint3>(int3(floor(x)));
    V f = fract(x);
    f = f * f * (3.f - 2.f * f);
    uint h = b.x * 1234567u + b.y * 7219145u + b.z * 67321993u;
    uint s = 1234567u, t = 7219145u, u = 67321993u;
    float4 v = mix(F(u01(h), u01(h + t), u01(h + u), u01(h + t + u)),
                   F(u01(h + s), u01(h + s + t), u01(h + s + u), u01(h + s + t + u)), f.x);
    return mix(mix(v.x, v.y, f.y), mix(v.z, v.w, f.y), f.z);
}
float fbm(V p) {
    return .57f * noise(p) + .26f * noise(p * 2.12f) + .12f * noise(p * 4.27f) + .05f * noise(p * 8.2f);
}
float2 disk(float x, float y) {
    float a = tau * x;
    return float2(cos(a), sin(a)) * sqrt(y);
}
V hemi(V n, float2 q) {
    V x = normalize(cross(abs(n.z) > .999f ? Y : Z, n));
    return x * q.x + cross(n, x) * q.y + n * sqrt(max(0.f, 1.f - dot(q, q)));
}
float s2(float x) {
    return x * x;
}
float s5(float x) {
    return x * x * x * x * x;
}
V unpack(uint d) {
    return V((uint3(d) >> uint3(0, 10, 20)) & 1023u) * (2.f / 1023.f) - 1.f;
}
struct Finish {
    V albedo;
    float metallic, rough;
};
Finish paint(uint m) {
    switch (m) {
    case EBON:
        return {V(.041, .034, .03), .38, .36};
    case BRONZE:
        return {V(.40, .165, .054), .88, .31};
    case GOLD:
        return {V(.97, .60, .17), .94, .22};
    case BRASS:
        return {V(.78, .417, .124), .87, .29};
    case DARKGOLD:
        return {V(.39, .23, .08), .88, .35};
    case STEEL:
        return {V(.275, .32, .35), .83, .27};
    case TEAL:
        return {V(.04, .21, .205), .60, .34};
    case WOOD:
        return {V(.26, .113, .052), .09, .4};
    case WALNUT:
        return {V(.118, .047, .022), .09, .38};
    case STONE:
        return {V(.34, .24, .162), .09, .63};
    case MARBLE:
        return {V(.90, .808, .626), .04, .245};
    case IVORY:
        return {V(.81, .61, .34), .18, .31};
    case RUBY:
        return {V(.62, .033, .005), .58, .135};
    case OXIDE:
        return {V(.072, .255, .212), .4, .48};
    case BLACK:
        return {V(.008, .013, .017), .37, .32};
    case GLASS:
        return {V(.043, .114, .135), .66, .14};
    case LAMP:
        return {V(13.8, 5.05, .91), -1, .1};
    case WATER:
        return {V(.012, .092, .102), .48, .14};
    case COPPER:
        return {V(.78, .289, .104), .92, .225};
    case GREEN:
        return {V(.015, .115, .073), .18, .256};
    case RED:
        return {V(.52, .063, .019), .28, .32};
    case SLATE:
        return {V(.062, .093, .103), .56, .36};
    case ROOF:
        return {V(.288, .106, .047), .19, .55};
    case CREAM:
        return {V(.82, .537, .28), .09, .41};
    case JADE:
        return {V(.088, .43, .385), .53, .18};
    case AMBER:
        return {V(1.95, .603, .069), -1, .1};
    case YELLOW:
        return {V(.97, .50, .016), .38, .2};
    case INK:
        return {V(.02, .032, .042), .1, .43};
    case TAN:
        return {V(.60, .335, .137), .22, .46};
    case PEARL:
        return {V(.965, .915, .808), .07, .23};
    case ROSE:
        return {V(.85, .405, .27), .16, .48};
    case PAPER:
        return {V(.66, .451, .246), .05, .62};
    case ENAMEL:
        return {V(.033, .085, .103), .47, .238};
    case SILVER:
        return {V(.725, .78, .8), .86, .203};
    case PLATINUM:
        return {V(.77, .68, .51), .76, .28};
    case SKIN:
        return {V(.51, .251, .107), .11, .39};
    case BLUE:
        return {V(.022, .076, .155), .55, .24};
    case GLOW:
        return {V(26, 13.5, 4.4), -1, .1};
    case MOSS:
        return {V(.065, .102, .044), .08, .65};
    case SAND:
        return {V(.52, .315, .15), .09, .55};
    case RIVER:
        return {V(.018, .17, .19), .51, .18};
    case BRICK:
        return {V(.42, .104, .04), .1, .54};
    case CHALK:
        return {V(.654, .535, .396), .15, .53};
    case DIM:
        return {V(.465, .164, .038), -1, .1};
    case CHAIN:
        return {V(.122, .101, .078), .88, .29};
    case ORANGE:
        return {V(.88, .196, .033), .165, .37};
    case LEAF:
        return {V(.087, .164, .069), .115, .56};
    case NIGHT:
        return {V(.008, .017, .025), .29, .31};
    case FROST:
        return {V(.141, .27, .334), .39, .28};
    case WINE:
        return {V(.16, .015, .019), .41, .33};
    case MAP:
        return {V(.275, .159, .081), .34, .5};
    case LETTER:
        return {V(1, .698, .289), .73, .28};
    case RAIL:
        return {V(.087, .098, .104), .81, .24};
    case GOLDLEAF:
        return {V(.89, .51, .119), .61, .26};
    case HIMALAYA:
        return {V(.386, .36, .34), .049, .655};
    case RELIEF:
        return {V(.583, .308, .103), .277, .556};
    case SEA:
        return {V(.013, .112, .113), .385, .453};
    case MIRROR:
        return {V(.165, .268, .257), .41, .084};
    default:
        return {V(.5), 0, .5};
    }
}
V environment(V D, constant Frame &f, float rough = 0) {
    float d = clamp(dot(f.light.xyz, D), -1.f, 1.f);
    float v = smoothstep(-.32f, .65f, D.z);
    V c = mix(V(.049, .028, .019), f.sky.xyz * f.sky.w, v);
    float rim = exp(-s2((D.z - .19f) / (.265f + rough * .67f)));
    c += (f.haze.xyz * (.73f + .21f * D.z)) * rim;
    float side = dot(D, normalize(V(-f.light.y, f.light.x, 0)));
    c += f.sky.xyz * (1.34f * pow(abs(side), 7.f) * smoothstep(-.075f, .16f, D.z) + .1f) * f.sky.w;
    float width = .035f + rough * rough * .49f;
    c += f.tint.xyz *
         (.19f * pow(saturate(d), 3.f) + .63f * pow(saturate(d), 12.f) +
          .2f * exp((d - 1.f) / width) / width) *
         f.light.w;
    return c;
}
float3 brdf(V N, V D, V L, float r, V kd, V ks) {
    float nl = saturate(dot(N, L)), nv = saturate(dot(N, -D));
    V H = normalize(L - D);
    float nh = saturate(dot(N, H)), vh = saturate(dot(-D, H));
    float a = s2(r), aa = a * a;
    float distribution = aa / max(1.e-6f, s2(nh * nh * (aa - 1.f) + 1.f));
    float k = s2(r + 1.f) * .125f;
    float vis = .25f / ((nv * (1.f - k) + k) * (nl * (1.f - k) + k));
    V fres = ks + (1.f - ks) * s5(1.f - vh);
    return nl * (kd + min(fres * distribution * vis, V(5.5f)));
}
V lighting(V D, V P, V n, device const uint *mid, uint index, primitive_acceleration_structure as,
           constant Frame &f, float4 rnd, float2 r2, float dist) {
    uint code = mid[index];
    uint m = code & 255;
    Finish b = paint(m);
    float tint = float((code >> 8) & 255);
    if (tint > 0.f)
        b.albedo *= tint / 128.f;
    if (m == BEACON) {
        float on = smoothstep(1.142f, 2.182f, f.ctl.x);
        return mix(V(.33, .049, .008), V(14.71, 7.16, 1.99), on * on);
    }
    if (b.metallic < 0)
        return b.albedo;
    float scale = clamp(1.f - dist / 90.f, .08f, 1.f);
    float3 q = P * 1.78f;
    float broad = fbm(q * .88f);
    float mottle = noise(q * 7.76f);
    float fine = noise(q * 62.6f);
    float fleck = scale * (fine - .5f);
    float r = b.rough;
    if (m == HIMALAYA) {
        float ridge = fbm(P * V(.27, .17, .19));
        float l = P.z + ridge * 7.1f + 3.78f * max(0.f, n.z) + .75f * mottle - 2.636f;
        float snow = smoothstep(11.171f, 13.697f, l);
        V stone = mix(V(.197, .138, .119), V(.137, .189, .235), smoothstep(3.1f, 10.1f, l));
        b.albedo = mix(stone, V(.968, .959, .928), snow);
        b.albedo *= .733f + .372f * ridge + .169f * broad;
        r = .539f + .178f * (1.f - snow);
    }
    if (m == RELIEF) {
#ifdef CLOCKWORK_COVER
        // In the portrait cover the map stands vertically behind the buildings.
        float elevation = ((12.226f - P.y) / (7.136f / 3.65f) - .316f) / .111f;
#else
        float elevation = P.z;
#endif
        float high = smoothstep(.31f, .56f, elevation + .066f * (broad - .5f));
        float ridge = smoothstep(.699f, 1.539f, elevation + .063f * broad);
        V plain = mix(V(.243, .114, .037), V(.649, .374, .126),
                      smoothstep(.25, .71, broad * .74f + mottle * .26f));
        b.albedo = mix(mix(plain, V(.074, .159, .101), high), V(.962, .872, .676), ridge);
        float ripple = abs(fract((elevation + broad * .008f) * 34.f) - .5f);
        b.albedo *= .69f + .297f * smoothstep(.012f, .082f, ripple);
        b.albedo = mix(b.albedo, V(.83, .52, .221), .28f * smoothstep(.41f, .48f, ripple));
    }
    if (m == SEA) {
        b.albedo *= .54f + .72f * broad + .28f * fbm(P * V(.7, 4.38, 1));
    }
    if (m == WOOD || m == WALNUT || m == MAP) {
        float vein = fbm(q * V(.52, 8, 8) + broad * 3.7f);
        float lines = sin(q.y * 95.f + vein * 14.f);
        b.albedo *= .51f + .68f * vein + .33f * broad + .11f * lines * scale + fleck * .21f;
        r += .14f * (vein - .5f);
    } else if (m == MARBLE || m == PEARL || m == IVORY) {
        float vein = fbm(q * .87f + V(.2, .4, .2) * mottle);
        b.albedo *= .95f + .18f * (vein - .5f) - .16f * exp(-abs(vein - .44f) * 76.f);
    } else if (m == WATER || m == RIVER || m == MIRROR) {
        float t = f.ctl.x;
        float2 uv = P.xy * (m == RIVER ? 1.8f : 1.f);
        float w = noise(V(uv * float2(1.f, 8.f), t * .43f));
        float w2 = noise(V(uv * float2(3.5f, 21.f) + w * .61f, t * .83f));
        float k = m == MIRROR ? .34f : 1.f;
        n = normalize(n + V((mottle - .5f) * .067f, (w - .5f) * .152f + (w2 - .5f) * .116f, 0) * k);
        b.albedo *= .43f + .96f * broad;
        r += .025f * (w2 - .5f);
    } else {
        float patina = (broad - .5f) * .81f + (mottle - .5f) * .4f + fleck * .39f;
        if (b.metallic > .78f) {
            float spot = smoothstep(.18f, .35f, patina);
            b.albedo = mix(b.albedo, V(.034, .089, .065), spot * .7f);
            r += spot * .13f;
        }
        b.albedo *= clamp(.97f + patina, .32f, 1.47f);
        r = clamp(r + .18f * patina + .11f * fleck, .1f, .9f);
        V det = V(mottle - .5f, fine - .5f, noise(q * 35.1f) - .5f);
        n = normalize(n + det * scale * (r * .21f));
    }
    V kd = b.albedo * (1.f - b.metallic);
    V ks = mix(V(.045f), b.albedo, b.metallic);
    if ((code & 65536u) != 0u) {
        V u = f.right.xyz, w = f.up.xyz, d = f.forward.xyz;
        float t = f.ctl.x - 614.f / 24.f;
        V L = normalize(-d * .626f + u * (t * .86f + .412f) + w * .771f);
        V surface = kd * (.25f + .29f * abs(dot(n, w))) + ks * V(.44f, .268f, .115f);
        V gold = brdf(n, D, L, max(r, .28f), kd, ks) * V(1, .694, .461) * 1.607f;
        return (surface + gold) * (.718f / f.grade.y);
    }
    V L = normalize(f.light.xyz + hemi(f.light.xyz, disk(rnd.x, rnd.y)) * f.up.w);
    float e = max(.00017f, dist * .000025f);
    ray sh(P + n * e, L, e, 200.f);
    intersector<triangle_data> o;
    o.assume_geometry_type(geometry_type::triangle);
    o.accept_any_intersection(true);
    auto test = o.intersect(sh, as);
    float lit = (test.type == intersection_type::none) ? 1.f : 0.f;
    V col = brdf(n, D, f.light.xyz, max(r, .18f), kd, ks) * f.light.w * f.tint.xyz * lit;
    float nv = saturate(dot(-D, n));
    V R = reflect(D, n);
    V A = hemi(n, disk(rnd.z, rnd.w));
    V sky = f.sky.xyz * (.55f + .39f * n.z + .18f * dot(n, V(-.45f, -.89f, 0))) * f.sky.w;
    sky += V(.21, .102, .05) * (.83f - .61f * n.z);
    V reflectance = ks + (max(V(1.f - r), ks) - ks) * s5(1.f - nv);
    V env = environment(R, f, r);
    V fill = kd * sky + reflectance * env * (.89f - r * .43f);
    intersector<triangle_data> tracer;
    tracer.assume_geometry_type(geometry_type::triangle);
    bool liquid = m == WATER || m == RIVER || m == MIRROR;
    bool metal = b.metallic > .61f && r < .389f;
    if (metal && r2.x < .57f) {
        float2 blur = disk(r2.x / .57f, r2.y);
        A = normalize(R + hemi(R, blur) * r * r * 2.15f);
        if (dot(A, n) < .07f)
            A = R;
    }
    V dir = liquid ? R : A;
    ray ambient(P + e * n, dir, e, liquid ? 220.f : (metal ? 2.7f * f.grade.w : f.grade.w));
    auto ao = tracer.intersect(ambient, as);
    if (ao.type != intersection_type::none) {
        float occ = 1.f - smoothstep(0.f, metal ? 2.7f * f.grade.w : f.grade.w, ao.distance);
        Finish other = paint(mid[ao.primitive_id] & 255);
        if (liquid) {
            float3 reflection = other.albedo;
            if (other.metallic >= 0)
                reflection *= V(.29f, .26f, .219f) +
                              .25f * f.tint.xyz * f.light.w * (.6f + .4f * dot(-R, f.light.xyz));
            fill = kd * sky + reflectance * mix(reflection, env, 1.f - exp(-ao.distance * .018f));
        } else {
            V bounce =
                other.metallic >= 0 ? other.albedo * .23f : min(other.albedo * .24f, V(.76, .35, .12));
            fill = mix(fill, fill * .11f + bounce * (kd + ks * .4f), occ * .92f);
        }
    }
    col += f.grade.x * fill;
    if (f.point.w > 0) {
        V v = f.point.xyz - P;
        col += brdf(n, D, normalize(v), max(r, .34f), kd, ks) * V(1, .45, .148) * f.point.w /
               (.25f + dot(v, v));
    }
    if (m == LETTER && f.ctl.x >= 63.f) {
        float scratches = noise(P * V(56, 104, 69));
        float light =
            smoothstep(-.79f, .66f, P.y) * .51f + .299f + .132f * sin(P.x * 2.1f + f.ctl.x * .86f);
        col += V(1, .598, .174) * light * (.391f + .571f * broad + .291f * scratches);
    }
#ifdef CLOCKWORK_COVER
    if (m == RELIEF) {
        float high = smoothstep(.14f, .5f, n.z);
        float hMap = ((12.226f - P.y) / (7.136f / 3.65f) - .316f) / .111f;
        float crest = smoothstep(.51f, 1.42f, hMap);
        V relief = V(.334, .127, .026) * (.242f + .782f * broad + .372f * mottle + 1.137f * high);
        relief += V(.192f, .128f, .058f) * crest;
        relief += V(.109, .059, .005) * smoothstep(.0f, .41f, -n.x + .19f * n.z);
        col = col * (.956f + .366f * high) + relief;
    }
    if (m == LETTER)
        col += V(.129, .063, .021);
    if (f.params.x > f.params.y && P.y > 9.24f && P.z > 5.3f &&
        (m == BRASS || m == TEAL || m == JADE || m == GOLD || m == GOLDLEAF)) {
        V v = V(-3.712f, 5.149f, 11.136f) - P;
        col += brdf(n, D, normalize(v), max(r, .341f), kd, ks) * V(1, .77, .433) * 33.107f /
               (.346f + dot(v, v));
    }
    if (f.params.x > f.params.y && P.y < 5.f && P.y > -14.71f && P.x > 3.871f) {
        V v = V(7.644f, -7.19f, 3.186f) - P;
        col += brdf(n, D, normalize(v), max(r, .33f), kd, ks) * V(1, .651, .334) * 6.714f /
               (.35f + dot(v, v));
    }
#endif
    return min(col, V(16));
}
float3 steam(V cam, V D, float depth, V rgb, constant Frame &f, float jitter) {
    float tx = f.ctl.z, t = f.ctl.x;
    V p = cam - V(tx, 0, 2.277f);
    float3 rel0 = (V(-.43f, -2.5f, -.073f) - p) / D;
    float3 rel1 = (V(10.3f, 2.42f, 5.16f) - p) / D;
    float t0 = max(0.f, max3(min(rel0.x, rel1.x), min(rel0.y, rel1.y), min(rel0.z, rel1.z)));
    float t1 = min(depth, min3(max(rel0.x, rel1.x), max(rel0.y, rel1.y), max(rel0.z, rel1.z)));
    if (t1 <= t0)
        return rgb;
    float step = (t1 - t0) / 19.f;
    float density = 0.f;
    V c = 0;
    for (int k = 0; k < 19; k++) {
        V q = p + (t0 + (k + jitter) * step) * D;
        float x = q.x + .028f;
        float s = max(x, .0f);
#ifdef CLOCKWORK_COVER
        float size = .134f + .138f * q.z + .063f * s;
#else
        float size = .184f + .18f * q.z + .117f * s;
#endif
        float dy = .13f * sin(t * 1.84f - 2.1f * x) * smoothstep(.1f, 1.f, x);
#ifdef CLOCKWORK_COVER
        float path = 1.058f * sqrt(s) / (1.f + .189f * s) + .027f * s +
                     .118f * sin(4.23f * (x - 3.413f * t)) * smoothstep(.1f, 1.2f, x);
#else
        float path = 1.003f * sqrt(s) + .081f * s +
                     .151f * sin(4.23f * (x - 3.413f * t)) * smoothstep(.1f, 1.2f, x);
#endif
        float radius2 =
            s2(q.y - dy) + s2(q.z - path) * smoothstep(-.7f, .36f, x) + s2(min(0.f, x) * 2.26f);
        if (radius2 > size * size * 2.f)
            continue;
        V uv = V(q.x - 3.681f * t, q.y + .171f * t, q.z - .77f * t);
        float noiseV = fbm(uv * 4.944f + 1.15f * noise(uv * 2.341f));
        float shape = .988f - smoothstep(.1f, .93f, radius2 / (size * size) + .68f * (noiseV - .45f));
#ifdef CLOCKWORK_COVER
        float a = step * (1.f - smoothstep(.61f, (f.ctl.y > 2.17f ? 3.23f : 4.44f), x)) *
                  max(shape, 0.f) * mix(2.046f, .27f, smoothstep(.33f, 3.016f, x));
        c += a * mix(V(.174, .21, .237), V(1.129, .937, .746),
                     saturate(.4f + (noiseV - .54f) * 1.74f + (q.z - path) * .38f));
#else
        float a = step * (1.f - smoothstep(3.6f, 10.3f, x)) * max(shape, 0.f) *
                  mix(2.17f, .31f, smoothstep(0.f, 4.3f, x));
        c += a * mix(V(.174, .21, .237), V(1.526, 1.083, .77),
                     saturate(.4f + (noiseV - .54f) * 1.74f + (q.z - path) * .38f));
#endif
        density += a;
    }
    return mix(rgb, c / max(.0001f, density), 1.f - exp(-density));
}

#ifdef CLOCKWORK_STUDY
// Measure each ray hit's distance from the projected triangle edges in pixels.
// Very small triangles get a fainter stroke to keep dense carvings legible.
float2 projectVertex(V v, V eye, constant Frame &f) {
    V d = v - eye;
    return float2(dot(d, f.right.xyz), dot(d, f.up.xyz)) * (f.params.x / f.forward.w) /
           max(.001f, dot(d, f.forward.xyz));
}
float cross2(float2 a, float2 b) {
    return a.x * b.y - a.y * b.x;
}
V meshView(device const Vertex *v, V eye, V P, V N, constant Frame &f) {
    float2 a = projectVertex(v[0].p, eye, f), b = projectVertex(v[1].p, eye, f),
           c = projectVertex(v[2].p, eye, f);
    float2 hit = projectVertex(P, eye, f);
    float x = abs(cross2(b - a, hit - a)) / max(.001f, length(b - a));
    float y = abs(cross2(c - b, hit - b)) / max(.001f, length(c - b));
    float z = abs(cross2(a - c, hit - c)) / max(.001f, length(a - c));
    float area = abs(cross2(b - a, c - a));
    float edge = (1.f - smoothstep(.23f, .58f, min(x, min(y, z)))) *
                 mix(.137f, .555f, smoothstep(1.f, 37.f, area));
    float fill = saturate(.38f + .6f * dot(N, normalize(V(.6f, -.73f, .38f))));
    V ink = mix(V(.004f, .012f, .019f), V(.021f, .064f, .083f), fill);
    float near = 1.f - smoothstep(.36f, 1.54f, abs(length(P - eye) / f.eye.w - 1.f));
    return mix(V(.009, .036, .071), ink + V(1.29f, .796f, .316f) * edge, near);
}
#endif

// One dispatch adds a batch of thin-lens samples from the current shutter
// slice.
kernel void trace(device const Vertex *v [[buffer(0)]], device const uint *mid [[buffer(1)]],
                  primitive_acceleration_structure as [[buffer(2)]], constant Frame &f [[buffer(3)]],
                  constant int4 &iter [[buffer(4)]],
                  texture2d<float, access::read_write> img [[texture(0)]],
                  uint2 p [[thread_position_in_grid]]) {
    float2 sz = f.params.xy;
    uint seed = hash32(p.x + 56321u * p.y + 137u);
    float4 base = F(u01(seed), u01(seed + 1), u01(seed + 2), u01(seed + 3));
    float4 base2 = F(u01(seed + 4), u01(seed + 5), u01(seed + 6), u01(seed + 7));
    float2 base3 = float2(u01(seed + 8), u01(seed + 9));
    float3 sum = 0;
    float df = 0;
    intersector<triangle_data> is;
    is.assume_geometry_type(geometry_type::triangle);
    for (int k = 0; k < iter.y; k++) {
        int idx = iter.x + k * iter.z;
        float4 rn = fract(base + F(.438579f, .319217f, .754877666f, .56984029f) * float(idx));
        float4 rn2 = fract(base2 + F(.417824f, .723642f, .61803399f, .41421356f) * float(idx));
        float2 rn3 = fract(base3 + float2(.87636f, .52873f) * float(idx));
        float2 uv = (float2(p) + rn.xy - .5f * sz) / sz.x * f.forward.w;
        float2 lens = disk(rn.z, rn.w) * f.right.w;
#ifdef CLOCKWORK_STUDY
        bool wire = (p.x + .5f) / sz.x < .394f + .162f * (.5f - (p.y + .5f) / sz.y);
        if (wire)
            lens = float2(0);
#endif
        V offset = lens.x * f.right.xyz + lens.y * f.up.xyz;
        V cam = f.eye.xyz + offset;
        V D = normalize(f.forward.xyz + f.right.xyz * uv.x - f.up.xyz * uv.y - offset / f.eye.w);
        ray rr(cam, D, .005f, 650.f);
        auto hit = is.intersect(rr, as);
        V col;
        float distance = hit.distance;
#ifdef CLOCKWORK_STUDY
        if (wire) {
            if (hit.type == intersection_type::none)
                sum += V(.014f, .048f, .087f) * (.95f - .48f * p.y / sz.y);
            else {
                uint i = hit.primitive_id * 3;
                sum += meshView(v + i, cam, cam + D * distance, unpack(v[i].n), f);
            }
            df += f.eye.w;
            continue;
        }
#endif
        if (hit.type == intersection_type::none) {
            col = environment(D, f);
            distance = 320.f;
        } else {
            uint i = hit.primitive_id;
            float2 uvw = hit.triangle_barycentric_coord;
            V N0 = unpack(v[i * 3].n), N1 = unpack(v[i * 3 + 1].n), N2 = unpack(v[i * 3 + 2].n);
            V N = normalize(N0 + (N1 - N0) * uvw.x + (N2 - N0) * uvw.y);
            if (dot(D, N) > 0)
                N = -N;
            V P = cam + D * distance;
            col = lighting(D, P, N, mid, i, as, f, rn2, rn3, distance);
        }
        if (f.ctl.y > .5f && f.ctl.y < 1.5f)
            col = steam(cam, D, distance, col, f, rn3.y);
        if (f.ctl.y > 1.5f && f.ctl.y < 2.5f) {
            V ax = V(cos(f.ctl.z), sin(f.ctl.z), 0), ay = V(-ax.y, ax.x, 0);
            V r = cam - f.other.yzw;
#ifdef CLOCKWORK_COVER
            float k = f.ctl.y - 1.5f;
            V q = V(dot(ax, r), dot(ay, r), r.z) * (1.f / k) + V(f.ctl.z, 0, 2.277f);
#else
            V q = V(dot(ax, r), dot(ay, r), r.z) * (1.f / .119f) + V(f.ctl.z, 0, 2.277f);
#endif
            V d = V(dot(ax, D), dot(ay, D), D.z);
#ifdef CLOCKWORK_COVER
            col = steam(q, d, distance / k, col, f, rn3.y);
#else
            col =
                mix(col, steam(q, d, distance / .119f, col, f, rn3.y), saturate(2.f * (f.ctl.y - 1.5f)));
#endif
        }
        float a = max(0.f, distance - f.other.x);
        float fog = 1.f - exp(-a * f.haze.w);
#ifdef CLOCKWORK_COVER
        if (hit.type != intersection_type::none) {
            uint id = mid[hit.primitive_id] & 255;
            if (id == RELIEF)
                fog *= .167;
            if (id == RIVER)
                fog *= .17;
            if (id == HIMALAYA && f.params.x > f.params.y)
                fog = .976f - (.97f - fog) * .593f;
        }
#endif
        float shaft = pow(saturate(dot(D, f.light.xyz)), 9.f);
        V mist = f.haze.xyz + f.tint.xyz * shaft * .523f * f.light.w;
        if (hit.type == intersection_type::none)
            fog = min(.73f, fog);
#ifdef CLOCKWORK_COVER
        sum += mix(col, mist, fog);
        df += distance;
#else
        V pathColor = mix(col, mist, fog);
        if (f.ctl.y > 2.95f && f.ctl.y < 3.05f && f.ctl.z > 0.f) {
            float deep = smoothstep(44.f, 87.f, distance);
            float drift = (f.ctl.x - 19.f) * .036f;
            float off = atan2(D.x, D.y);
            float height = D.z;
            float warmth = .03f + .97f * exp(-s2((off + .452f) / .309f));
            float intensity = f.ctl.z;
            if (deep > 0.f) {
                float3 st = V(off * 6.719f - drift, height * 28.714f, 1.961f + drift * .271f);
                float cloud = fbm(st + fbm(st * .746f) * 1.181f);
                float cirrus = fbm(st * V(1.915f, 2.51f, 1.f) + cloud);
                float bank = smoothstep(.394f, .753f, cloud * .821f + cirrus * .419f - .082f);
                V clear = mix(V(.641, .352, .195), V(.049, .126, .21), smoothstep(.001f, .168f, height));
                clear = mix(clear, V(.338f, .228f, .201f) + warmth * V(.87, .348, .117), bank * .681f);
                clear +=
                    V(.907, .496, .172) * warmth * (.071f + .819f * exp(-s2((height - .057f) / .058f)));
                clear += V(1, .495, .106) * .194f * pow(saturate(cirrus * 1.07f), 2.f);
                pathColor = mix(pathColor, clear, deep * .888f * intensity);
            }
            float scatter = (1.f - exp(-max(.0f, distance - 27.39f) * .045f));
            pathColor += V(.518, .209, .068) * .394f * warmth * intensity * scatter;
        }

        if (f.ctl.y > .5f && f.ctl.y < 1.5f && D.y > .016f) {
            float l0 = max(0.f, (1.52f - cam.y) / D.y);
            float l1 = min(distance, (16.391f - cam.y) / D.y);
            if (l1 > l0) {
                V pos = cam + D * mix(l0, l1, rn3.y);
                float p = pos.x + 1.457f * pos.z - .129f * pos.y;
                float rays = .37f * exp(-s2((p + 8.416f) / .477f)) +
                             .616f * exp(-s2((p + 5.37f) / 1.791f)) +
                             .86f * exp(-s2((p - 6.318f) / 2.776f));
                float slope = fbm(V(p * .864f, pos.y * .316f, f.ctl.x * .164f));
                float spray = exp(-s2((pos.x + 3.f) * .286f) - s2((pos.z + 5.87f) * .413f) -
                                  s2((pos.y - 5.967f) * .281f));
                pathColor +=
                    V(.044f, .0323f, .0162f) * rays * (.531f + slope * 1.066f) * (l1 - l0) * .137f;
                pathColor += spray * V(.078f, .127f, .142f) * (.666f + .41f * slope) * (l1 - l0) * .37f;
            }
        }
        sum += pathColor;
        df += distance;
#endif
    }
    F previous = (iter.x == 0) ? F(0) : img.read(p);
    img.write(previous + F(sum, df) / f.params.z, p);
}
kernel void lensDenoise(texture2d<float, access::read> input [[texture(0)]],
                        texture2d<float, access::write> output [[texture(1)]],
                        constant Frame &f [[buffer(0)]], constant int &dir [[buffer(1)]],
                        uint2 coord [[thread_position_in_grid]]) {
    F base = input.read(coord);
    float total = 1.f;
    V col = base.xyz;
    int2 step = dir == 0 ? int2(1, 0) : int2(0, 1);
    float2 uv = (float2(coord) + .5f - f.params.xy * .5f) / f.params.x * f.forward.w;
    float depth = max(.05f, base.w * rsqrt(1 + dot(uv, uv)));
    float coc = f.right.w * f.params.x / f.forward.w * abs(1.f / depth - 1.f / f.eye.w);
    float amount = clamp(sqrt(64.f / f.params.z), .6f, 2.f);
    float sigma = min(.32f + (.145f * amount) * coc, 3.1f);
    int radius = min(7, 1 + int(sigma * 2.f));
    for (int i = -radius; i <= radius; i++) {
        if (i == 0)
            continue;
        int2 pos = clamp(int2(coord) + step * i, int2(0), int2(f.params.xy) - 1);
        F v = input.read(uint2(pos));
        float a = exp(-.5f * s2(float(i) / sigma));
        float keep = exp(-abs(v.w - base.w) * 7.f / depth);
        float k = smoothstep(2.f, 14.f, coc);
        float dif = length(col / total - v.xyz);
        float w = a * mix(keep * exp(-dif * .32f), 1.f, k);
        col += v.xyz * w;
        total += w;
    }
    output.write(F(col / total, base.w), coord);
}
kernel void down(texture2d<float, access::read> input [[texture(0)]],
                 texture2d<float, access::write> output [[texture(1)]],
                 constant int &level [[buffer(0)]], uint2 p [[thread_position_in_grid]]) {
    uint2 q = p * 2;
    V c = .25f * (input.read(q).xyz + input.read(q + uint2(1, 0)).xyz + input.read(q + uint2(0, 1)).xyz +
                  input.read(q + uint2(1, 1)).xyz);
    if (level == 0)
        c = c * smoothstep(.35f, 1.8f, max(c.x, max(c.y, c.z)));
    output.write(F(c, 1), p);
}
constexpr sampler linearSampler(address::clamp_to_edge, filter::linear);
kernel void blur(texture2d<float, access::sample> src [[texture(0)]],
                 texture2d<float, access::write> out [[texture(1)]], constant int &dir [[buffer(0)]],
                 uint2 p [[thread_position_in_grid]]) {
    float2 sz = float2(src.get_width(), src.get_height());
    float2 uv = (float2(p) + .5f) / sz;
    float2 v = (dir == 0 ? float2(1.2f, 0) : float2(0, .95f)) / sz;
    F col = src.sample(linearSampler, uv) * .227027027f;
    col += .316216216f * (src.sample(linearSampler, uv + v * 1.3846153846f) +
                          src.sample(linearSampler, uv - v * 1.3846153846f));
    col += .07027027f * (src.sample(linearSampler, uv + v * 3.23076923f) +
                         src.sample(linearSampler, uv - v * 3.23076923f));
    out.write(col, p);
}
V filmic(V x) {
    return saturate((x * (2.51f * x + .03f)) / (x * (2.43f * x + .59f) + .14f));
}
struct Speck {
    F pos;
    F hue;
};
struct Cell {
    uint count;
    uint id[39];
};
// Combine bloom, binned dust and the shaped title atlas before packing RGB.
kernel void post(
    constant Frame &f [[buffer(0)]], device packed_uchar3 *bytes [[buffer(1)]],
    device const Speck *dust [[buffer(2)]], device const Cell *bins [[buffer(3)]],
    texture2d<float, access::sample> img [[texture(0)]],
    texture2d<float, access::sample> a [[texture(1)]], texture2d<float, access::sample> b [[texture(2)]],
    texture2d<float, access::sample> c [[texture(3)]], texture2d<float, access::sample> d [[texture(4)]],
    texture2d<float, access::sample> e [[texture(5)]], texture2d<float, access::sample> j [[texture(6)]],
    texture2d<float, access::sample> title [[texture(7)]], uint2 p [[thread_position_in_grid]]) {
    float2 uv = (float2(p) + .5f) / f.params.xy;
    float2 q = uv - .5f;
    float l = dot(q, q);
    F sampleCenter = img.sample(linearSampler, uv);
    V color = sampleCenter.xyz;
    float2 chromatic = q * dot(q, q) * .00111f;
    color.r = img.sample(linearSampler, uv + chromatic).r;
    color.b = img.sample(linearSampler, uv - chromatic).b;
    uint index = ((uint(f.params.x) + 31) / 32) * (p.y / 32) + (p.x / 32);
    uint count = bins[index].count;
    for (uint k = 0; k < count; k++) {
        Speck s = dust[bins[index].id[k]];
        float2 relative = (float2(p) + .5f - s.pos.xy) / s.pos.w;
        float d2 = dot(relative, relative);
        float v = smoothstep(-.084f, .052f, sampleCenter.w - s.pos.z);
        float val = exp(-d2 * 2.1f) * 1.36f + .092f * exp(-.639f * d2);
        val = mix(val, .762f * (1.f - smoothstep(.56f, 1.12f, d2)) + .113f * exp(-d2),
                  smoothstep(1.f, 7.f, s.pos.w * 1920.f / f.params.x));
        color += v * s.hue.xyz * s.hue.w * val;
    }
    V glow = a.sample(linearSampler, uv).xyz * .19f + b.sample(linearSampler, uv).xyz * .17f +
             c.sample(linearSampler, uv).xyz * .16f + d.sample(linearSampler, uv).xyz * .18f +
             e.sample(linearSampler, uv).xyz * .16f + j.sample(linearSampler, uv).xyz * .14f;
    V streak = V(0);
    for (int k = 1; k <= 10; k++) {
        float x = (float(k) / 10.f);
        float2 offset = float2(x * x * .076f, 0.f);
        float3 x1 = a.sample(linearSampler, uv + offset).rgb;
        float3 x2 = a.sample(linearSampler, uv - offset).rgb;
        streak += max(V(0), x1 + x2 - 1.48f) * (1.f - x);
    }
    color += glow * V(.403f, .375f, .359f) * f.fx.y;
    color += streak * V(.018f, .016f, .012f) * f.fx.z;

    color *= f.grade.y * max(.22f, 1.f - f.fx.x * l * 1.72f);
    color = filmic(max(V(0.f), color - .003f));
    color = pow(color, V(.483f));
    color += V(.009f, .022f, .029f) * s2(1.f - color.g);
    color = mix(V(dot(color, V(.276, .66, .064))), color, f.grade.z);
    if (f.text.x > .5f && f.text.w > .001f) {
        constexpr sampler glyph(address::clamp_to_edge, filter::linear, mip_filter::linear);
        float px = 2304.f / (f.params.x * .503f * f.title.x);
        float lod = log2(px);
        float2 rel = (uv - f.text.yz) * f.params.xy;
        float2 uvT = rel * px / float2(2304, 288) + .5f;
        float shadow = exp(-s2(rel.y / (f.params.y * .164f)) - s2(rel.x / (f.params.x * .275f)));
        color *= 1.f - .61f * shadow * f.text.w;
        if (all(uvT >= 0.f) && all(uvT < 1.f)) {
            float2 st = float2(uvT.x, (uvT.y + f.text.x - 1.f) / 12.f);
            float alpha = title.sample(glyph, st, level(max(0.f, lod - .37f))).r;
            float shade = title.sample(glyph, st - float2(0, .0022f), level(3.98f)).r;
            float gleam = exp(-s2((uvT.x - 1.41f * f.title.y + .24f) * 9.f));
            V ink = mix(V(1, .953, .833), V(.907, .719, .46), saturate((uvT.y - .01f) * 1.59f));
            ink += V(.095f, .176f, .249f) * gleam;
            color = mix(color * max(.25f, 1.f - shade * f.text.w * 1.67f), ink, alpha * f.text.w);
        }
    }
#ifdef CLOCKWORK_STUDY
    float divider = uv.x - .394f - .162f * (.5f - uv.y);
    if (abs(divider) * f.params.x < 1.05f)
        color = V(.96f, .795f, .487f);
#endif
    float grain = (u01(p.x + p.y * 31821u + uint(f.params.w) * 65423u) - .5f) * .012f;
    color = (color + grain) * f.fx.w;
    if (f.ctl.w > .5f) {
        device packed_ushort3 *deep = (device packed_ushort3 *)bytes;
        deep[p.y * uint(f.params.x) + p.x] = packed_ushort3(saturate(color) * 65535.f + .5f);
    } else
        bytes[p.y * uint(f.params.x) + p.x] = packed_uchar3(saturate(color) * 255.f + .5f);
}
