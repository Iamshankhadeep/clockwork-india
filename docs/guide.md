# Renderer guide

[Back to Clockwork India](../README.md)

## Try the train first

Run `make study FRAME=891` and open `build/study.png`. The left side shows the triangles hitting the camera rays. The right side shows the same locomotive with brass, enamel, depth of field and steam.

Open [railcar.h](../src/railcar.h) and find `rail::wheel`. Each spoke is a small beveled slab inside a rotated coordinate system. Try changing the detailed wheel's spoke count from 12 to 16, rebuild with the same command, and compare the wheels. The angle still follows distance divided by wheel radius in `rail::loco`, so the coupling rods stay synchronized. To inspect the change in motion, run `make sample` after setup.

## Find a shot

Use `python3 tools/render.py list` for the edit in seconds. The table gives the first frame to include and the first frame to exclude. For example, `--start 613 --stop 615` renders the final frame in Agra and the first in Jaipur. The names also work with `--shot`.

| Shot | Start | Stop | Where to edit |
| --- | ---: | ---: | --- |
| peacock | 0 | 106 | [Enamel vanes and iris](../src/mayura.h) |
| atlas | 106 | 207 | [Relief, coastline and compass](../src/globe.h) |
| ladakh | 207 | 360 | [Monastery](../src/monastery.h) and [mountain pass](../src/range.h) |
| dome | 360 | 461 | [Taj Mahal dome mechanism](../src/agra.h) |
| agra | 461 | 614 | [Reflecting pools and keyframed camera](../src/agra.h) |
| jaipur | 614 | 766 | [Kite and Hawa Mahal](../src/pink.h) and [elephants](../src/tusker.h) |
| railway | 766 | 868 | [Rails across the miniature map](../src/globe.h) |
| ghats | 868 | 970 | [Viaduct and waterfalls](../src/ghats.h) with the [steam train](../src/railcar.h) |
| mumbai | 970 | 1122 | [Harbour](../src/harbour.h) and [waterfront traffic](../src/promenade.h) |
| hampi | 1122 | 1275 | [Stone chariot](../src/hampi.h) |
| alappuzha | 1275 | 1376 | [Houseboat and travelling lamp](../src/canals.h) |
| madurai | 1376 | 1529 | [Temple tank and towers](../src/sanctuary.h) |
| coast | 1529 | 1580 | [Bay of Bengal route](../src/coast.h) |
| wheel | 1580 | 1630 | [Konark wheel](../src/sun.h) |
| konark | 1630 | 1732 | [Sun Temple](../src/sun.h) and [horses](../src/ashva.h) |
| howrah | 1732 | 1834 | [Bridge trusses](../src/howrah.h) and [river camera](../src/east.h) |
| tram | 1834 | 1936 | [Kolkata streets and tram](../src/street.h) |
| assam | 1936 | 2088 | [Floodplain](../src/basin.h) and [rhinos](../src/rhino.h) |
| return | 2088 | 2240 | [Rising tokens](../src/souvenirs.h) and [illuminated route](../src/illuminate.h) |
| iris | 2240 | 2342 | [Closing camera move](../src/title.h) |
| india | 2342 | 2572 | [Engraved title and character lifts](../src/title.h) |

The two cover layouts have their own camera, lighting and composition in [gallery.h](../src/gallery.h). They reuse the film models. The native cover IDs 22 and 33 select the portrait and landscape lighting setups.

## How a frame is made

1. **Clock and camera.** [renderer.mm](../src/renderer.mm) divides a 0.56-frame exposure into time samples. [scenes.h](../src/scenes.h) dispatches the scene at each sample. The `cut` helper in [craft.h](../src/craft.h) supplies elapsed seconds and normalized progress. A camera can follow a target via `orbit` or use an explicit eye position via `camera`.
2. **Geometry.** In [core.h](../src/core.h), `Hold` establishes a local transform and restores the previous one when it goes out of scope. Boxes, tubes, lathed surfaces and [gears](../src/machine.h) append triangles to a shared mesh. Each vertex holds XYZ and a packed normal. Each triangle has one material word.
3. **Light.** The host builds a Metal acceleration structure for the moving mesh. [shader.metal](../src/shader.metal) traces rays through a sampled lens and shades the hits. The full-size and miniature steam plumes use different coordinate transforms. In study mode the shader projects triangle edges into the image and measures the distance from each hit to those edges.
4. **Image.** The post passes denoise the lens samples, construct six levels of bloom, composite binned dust and sample the bilingual title atlas. Native stills go through ImageIO. Movie frames go to FFmpeg as little-endian 16-bit RGB.
5. **Edit.** [timeline.py](../tools/timeline.py) divides the sequence into recoverable shots. Two short passes near the fast kite crossing use 192 different shutter times at master quality. [render.py](../tools/render.py) joins completed shots, checks frame timestamps and decodes the result before replacing the output.

When adding a material, keep the numeric IDs in `core.h` and `shader.metal` aligned. The host and shader also share the byte layout of `Vertex`, `Frame`, `Speck` and `Cell`. Preserve the include order of the scene headers. The native renderer compiles as one translation unit.

## Quality and formats

| Preset | Pixel dimensions | Samples per pixel | Shutter times | Video |
| --- | ---: | ---: | ---: | --- |
| draft | 640 × 268 | 4 | 1 | H.264 |
| preview | 1280 × 536 | 16 | 2 | H.264 |
| hd | 1920 × 804 | 36 | 4 | H.264 |
| master | 3840 × 1608 | 90 to 192 | 10 to 192 | 10-bit HEVC |

Movie files use Rec. 709 and 24 fps. The optional clockwise export rotates the pixels and pads the sides to preserve the full composition. At 4K the active picture is 1608 pixels wide with 276 pixels of black on either side. The 9:16 file is meant to be viewed with the phone turned.

Stills use one shutter time. To render the full-size covers with the original 768 samples per pixel, run `make covers SAMPLES=768`. The default of 64 is faster for adjusting the layout.

## Repeat a build

- Run `make` after editing C++ or Objective-C++. The frame and movie targets in the Makefile do this for you. Metal source is read on each invocation.
- Run `make assets` after editing [cartography.py](../tools/cartography.py) or [lettering.py](../tools/lettering.py). For a cached offline rebuild use `.venv/bin/python tools/assets.py --offline`.
- To use the locally installed typefaces from the original production, run `make assets FONT_SET=system`. This option needs the macOS supplemental collections listed in `lettering.py`. The default open fonts have slightly different letterforms. Switch back with `make assets FONT_SET=open`.
- Rerun the same movie command to resume. Each shot has a content digest. The cache key includes the executable, shader, generated asset checksums, timeline, movie script, preset and FFmpeg version. Changed inputs create a new cache. Old files under `build/shots/` can be removed when you no longer need to resume a render.
- All generated files stay under `build/` and `.venv/`. Leave room for the cached segments and the assembled movies. The encoder never stores a directory of raw frames.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| `xcrun` cannot find the compiler | Install the Xcode Command Line Tools with `xcode-select --install`. |
| Metal reports no ray tracing device | Run on a Mac with Metal ray tracing support. There is no CPU renderer. |
| Setup uses an older Python | Use a supported interpreter, for example `make setup PYTHON=python3.12`. |
| Input digest mismatch | Inspect the changed file at the [pinned source](../tools/inputs.json) and its license. An unexpected download is discarded. |
| Missing or damaged generated file | Run `make assets` and then `.venv/bin/python tools/assets.py --verify`. |
| FFmpeg reports an unavailable encoder | Check `ffmpeg -hide_banner -encoders`. Start with the draft preset if HEVC encoding is unavailable. |
