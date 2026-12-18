# Clockwork India

A mechanical journey through India in **C++17, Objective-C++ and Metal**. A peacock iris opens over a relief map. A kite crosses the lens in Agra, a miniature locomotive runs into the Western Ghats, and a lamp floats from the Kerala backwaters into Madurai.

![A split view of the Taj Mahal with brass triangle edges on the left and the lit miniature on the right](docs/images/mesh-study.jpg)

The renderer builds the miniatures from triangles at each shutter sample. The edit runs **2,572 frames at 24 fps** across 21 shots and 11 stops. This repository contains the source for the film and both cover layouts. All movie commands produce silent video.

## Render a first image

Use a Mac with Metal ray tracing and the Xcode Command Line Tools. This build has been tested on Apple silicon. The renderer compiles its Metal shader at runtime.

```sh
git clone https://github.com/Iamshankhadeep/clockwork-india.git
cd clockwork-india
make demo
open build/demo.png
```

The Agra demo works offline with just the native toolchain. To reproduce the mesh view above, run `make study`. For the locomotive, try `make study FRAME=891`. These commands omit the typeset lettering. Map and mountain scenes need the setup below.

## Render the journey

Add **Python 3.10+** for asset preparation. Movie commands also need **FFmpeg and ffprobe** with `libx264` for drafts or `hevc_videotoolbox` for the 10-bit master.

```sh
make setup
make frame FRAME=1485
make sample
open build/india-preview-0886-0934.mp4
```

Setup creates a local Python environment, fetches about 18 MB of [map data and open fonts](CREDITS.md) and verifies SHA-256 checksums. It builds the relief, height field, title atlas and engraved letter meshes under `build/assets/`. Rendering then works offline.

| Command | Output under `build/` |
| --- | --- |
| `make frame FRAME=1485` | `frame-1485.png` with the Madurai title |
| `make sample` | Two seconds on the viaduct at 1280 × 536 |
| `make film` | The full 640 × 268 draft at `india-draft-0000-2572.mp4` |
| `make covers` | `landscape.png` and `portrait.png` at 3840 × 2160 and 2160 × 3840 |
| `make master` | A 3840 × 1608 HEVC master and a 2160 × 3840 clockwise copy |

**Start with a short range.** A full master can take hours. The renderer pipes frames into FFmpeg, verifies each shot and caches completed shots so the same command can resume after an interruption.

```sh
python3 tools/render.py list
python3 tools/render.py movie --shot jaipur --preset preview
python3 tools/render.py movie --start 602 --stop 626 --preset hd --clockwise
```

[Explore the shots, cameras and materials](docs/guide.md) · [Read the input credits](CREDITS.md) · [Contribute](CONTRIBUTING.md)

## Checks

`make test` runs the offline Python tests. After setup, `make check` also renders a representative frame from each shot, tests both covers and both offline modes, and checks the raw video stream across the kite transition.

## License

The source, procedural models and accompanying documentation are released under the [MIT License](LICENSE). The soundtrack, finished film, fonts, geodata and generated assets are excluded. External inputs retain [their own terms](CREDITS.md).
