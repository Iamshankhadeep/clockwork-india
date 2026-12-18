"""Render individual stills, a range of shots or the full silent film."""

import argparse
import hashlib
import json
import os
import shutil
import subprocess as sp
import tempfile
from fractions import Fraction
from pathlib import Path

import assets
from assets import BUILD, ROOT
from timeline import FPS, FRAMES, PRESETS, SHOTS, passes, selection

NATIVE = BUILD / "clockwork"
FFMPEG = ["ffmpeg", "-hide_banner", "-nostdin", "-v", "error", "-xerror", "-y"]
CREDITS = (
    "Country outline adapted from Survey of India via DataMeet and India Geodata (CC BY 4.0, "
    "https://creativecommons.org/licenses/by/4.0/). Terrain from Mapzen, USGS SRTM and GMTED2010, "
    "NOAA ETOPO1. Rivers from Natural Earth."
)
COLOR = [
    "-colorspace",
    "bt709",
    "-color_trc",
    "bt709",
    "-color_primaries",
    "bt709",
    "-color_range",
    "tv",
]
TRANSFER = "setparams=range=limited:color_primaries=bt709:color_trc=bt709:colorspace=bt709"
TIMING = ["-video_track_timescale", "24000", "-movie_timescale", "24000"]


def command(mode, w, h, samples, first, stop, shutter):
    return [NATIVE, mode, *map(str, (w, h, samples, first, stop, shutter))]


def still(mode, frame, size, samples, name):
    w, h = size
    dest = BUILD / name
    with tempfile.TemporaryDirectory(dir=BUILD) as temp:
        pending = Path(temp) / dest.name
        with pending.open("wb") as image:
            sp.run(command(mode, w, h, samples, frame, frame + 1, 1), stdout=image, check=True)
        with pending.open("rb") as stream:
            header = stream.read(24)
        if not header.startswith(b"\x89PNG\r\n\x1a\n") or header[16:] != w.to_bytes(
            4, "big"
        ) + h.to_bytes(4, "big"):
            raise ValueError("Unexpected still dimensions")
        pending.replace(dest)
    print(dest.relative_to(ROOT))


def video_info(path, size, frames, ten_bit):
    """Check the stream, presentation order and time base before promoting it."""
    info = json.loads(
        sp.check_output(
            [
                "ffprobe",
                "-v",
                "error",
                "-show_streams",
                "-show_packets",
                "-show_entries",
                "packet=pts,dts,duration,flags",
                "-of",
                "json",
                path,
            ]
        )
    )
    if len(info["streams"]) != 1:
        raise ValueError(f"{path.name} must have one silent video track")
    stream = info["streams"][0]
    expected = {
        "width": size[0],
        "height": size[1],
        "codec_type": "video",
        "codec_tag_string": "hvc1" if ten_bit else "avc1",
        "pix_fmt": "yuv420p10le" if ten_bit else "yuv420p",
        "color_primaries": "bt709",
        "color_transfer": "bt709",
        "color_space": "bt709",
        "color_range": "tv",
        "sample_aspect_ratio": "1:1",
        "start_pts": 0,
        "duration_ts": frames * 1000,
        "time_base": "1/24000",
        "nb_frames": str(frames),
    }
    for key, value in expected.items():
        if stream.get(key) != value:
            raise ValueError(f"{path.name}: expected {key}={value}, got {stream.get(key)}")
    packets = info["packets"]
    if (
        Fraction(stream["avg_frame_rate"]) != FPS
        or len(packets) != frames
        or not packets[0]["flags"].startswith("K")
        or sorted(p["pts"] for p in packets) != list(range(0, frames * 1000, 1000))
        or any(p["duration"] != 1000 for p in packets)
        or any(a["dts"] >= b["dts"] for a, b in zip(packets, packets[1:]))
    ):
        raise ValueError(f"Invalid timing in {path.name}")


def encoder(ten_bit):
    # No B-frames. Even a single frame at a cut can be joined on its own timeline.
    if ten_bit:
        return [
            "-c:v",
            "hevc_videotoolbox",
            "-profile:v",
            "main10",
            "-pix_fmt",
            "p010le",
            "-tag:v",
            "hvc1",
            "-b:v",
            "46M",
            "-maxrate",
            "72M",
            "-bufsize",
            "90M",
            "-g",
            "48",
            "-bf",
            "0",
        ]
    return [
        "-c:v",
        "libx264",
        "-x264-params",
        "colorprim=bt709:transfer=bt709:colormatrix=bt709",
        "-pix_fmt",
        "yuv420p",
        "-preset",
        "fast",
        "-crf",
        "16",
        "-g",
        "48",
        "-bf",
        "0",
    ]


def prerequisite(quality):
    for name in ("ffprobe", "ffmpeg"):
        if not shutil.which(name):
            raise ValueError(f"{name} is required for movies. See README.md.")
    codecs = sp.check_output(["ffmpeg", "-hide_banner", "-encoders"], text=True)
    codec = encoder(quality == "master")[1]
    if codec not in codecs:
        raise ValueError(f"Install an FFmpeg build with {codec} support.")


def cache_key(quality, resources):
    """Reuse a shot only when its renderer, assets and encoding settings agree."""
    stamp = hashlib.sha256()
    for path in (NATIVE, ROOT / "src/shader.metal", ROOT / "tools/timeline.py", Path(__file__)):
        stamp.update(assets.sha256(path).encode())
    stamp.update(quality.encode())
    stamp.update(resources.encode())
    stamp.update(sp.check_output(["ffmpeg", "-version"]).splitlines()[0])
    return stamp.hexdigest()[:20]


def encode(shot, quality, folder):
    preset = PRESETS[quality]
    w, h = preset.width, preset.height
    ten_bit = quality == "master"
    count = shot.stop - shot.start
    dest = folder / f"{shot.start:04}-{shot.stop:04}.mp4"
    digest = dest.with_suffix(".sha256")
    if dest.exists() and digest.is_file() and assets.sha256(dest) == digest.read_text().strip():
        video_info(dest, (w, h), count, ten_bit)
        print("Reusing", shot.name, dest.name, flush=True)
        return dest
    fmt = "p010le" if ten_bit else "yuv420p"
    scale = (
        "scale=w=iw:h=ih:flags=accurate_rnd+full_chroma_inp+full_chroma_int:"
        f"in_range=full:out_range=tv:out_color_matrix=bt709,format={fmt},setsar=1,{TRANSFER}"
    )
    print("Rendering", shot.name, dest.name, flush=True)
    with tempfile.TemporaryDirectory(dir=folder) as temp:
        pending = Path(temp) / dest.name
        args = [
            *FFMPEG,
            "-f",
            "rawvideo",
            "-pixel_format",
            "rgb48le",
            "-video_size",
            f"{w}x{h}",
            "-framerate",
            str(FPS),
            "-i",
            "-",
            "-vf",
            scale,
            "-an",
            *encoder(ten_bit),
            *COLOR,
            *TIMING,
            pending,
        ]
        # The stdout of each native pass goes directly into the same FFmpeg stdin.
        # If a pass fails, discard the unfinished shot and leave completed shots alone.
        with sp.Popen(args, stdin=sp.PIPE) as writer:
            try:
                for part in passes(shot, quality):
                    sp.run(
                        command(
                            "sequence", w, h, part.samples, part.start, part.stop, part.shutter
                        ),
                        stdout=writer.stdin,
                        check=True,
                    )
            finally:
                writer.stdin.close()
        if writer.returncode:
            raise sp.CalledProcessError(writer.returncode, args)
        video_info(pending, (w, h), count, ten_bit)
        pending.replace(dest)
    digest.write_text(assets.sha256(dest) + "\n")
    return dest


def finish(path, dest, size, frames, ten_bit):
    video_info(path, size, frames, ten_bit)
    sp.run([*FFMPEG, "-i", path, "-map", "0:v", "-f", "null", "-"], check=True)
    path.replace(dest)
    print(
        f"Verified {dest.relative_to(ROOT)} ({size[0]} × {size[1]}, {frames} frames at {FPS} fps)",
        flush=True,
    )


def movie(shots, quality, resources, clockwise):
    preset = PRESETS[quality]
    w, h = preset.width, preset.height
    ten_bit = quality == "master"
    prerequisite(quality)
    folder = BUILD / "shots" / cache_key(quality, resources)
    folder.mkdir(parents=True, exist_ok=True)
    paths = [encode(shot, quality, folder) for shot in shots]
    start, stop = shots[0].start, shots[-1].stop
    name = f"india-{quality}-{start:04}-{stop:04}"
    tags = [
        "-an",
        "-movflags",
        "+faststart",
        "-metadata",
        "title=Clockwork India",
        "-metadata",
        f"comment={CREDITS}",
        *COLOR,
        *TIMING,
    ]
    dest = BUILD / (name + ".mp4")
    # Write the list alongside the segments. Only safe, numeric basenames enter FFmpeg.
    with tempfile.TemporaryDirectory(dir=BUILD) as temp:
        pending = Path(temp) / dest.name
        with tempfile.NamedTemporaryFile(mode="w", dir=folder, suffix=".ffconcat") as edit:
            edit.write("ffconcat version 1.0\n")
            for path in paths:
                edit.write(f"file {path.name}\n")
            edit.flush()
            sp.run(
                [
                    *FFMPEG,
                    "-f",
                    "concat",
                    "-safe",
                    "1",
                    "-auto_convert",
                    "0",
                    "-i",
                    edit.name,
                    "-c:v",
                    "copy",
                    "-tag:v",
                    "hvc1" if ten_bit else "avc1",
                    *tags,
                    pending,
                ],
                check=True,
            )
        finish(pending, dest, (w, h), stop - start, ten_bit)
        if clockwise:
            width = w * 9 // 16
            target = BUILD / (name + "-90cw.mp4")
            filters = f"transpose=clock,pad={width}:{w}:{(width - h) // 2}:0:black,setsar=1,{TRANSFER}"
            sp.run(
                [*FFMPEG, "-i", dest, "-vf", filters, *encoder(ten_bit), *tags, pending],
                check=True,
            )
            finish(pending, target, (width, w), stop - start, ten_bit)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_subparsers(dest="mode", required=True)
    modes.add_parser("list", help="print the shot names and frame ranges")
    frame = modes.add_parser("frame", help="one labelled PNG")
    frame.add_argument("number", type=int)
    frame.add_argument("--preset", choices=PRESETS, default="hd")
    covers = modes.add_parser("covers", help="compose both 4K cover images")
    covers.add_argument("--samples", type=int, default=64)
    clip = modes.add_parser("movie", help="render an MP4 or resume interrupted shots")
    clip.add_argument("--preset", choices=PRESETS, default="draft")
    clip.add_argument("--shot", choices=[s.name for s in SHOTS])
    clip.add_argument("--start", type=int, help="first frame, inclusive")
    clip.add_argument("--stop", type=int, help="last frame, exclusive")
    clip.add_argument("--clockwise", action="store_true", help="also rotate into a 9:16 canvas")
    args = parser.parse_args()
    if args.mode == "list":
        for s in SHOTS:
            print(f"{s.name:12} [{s.start:4}, {s.stop:4})   {s.start / FPS:6.2f} s")
        return
    os.chdir(ROOT)
    try:
        if not NATIVE.exists():
            raise ValueError("Run make setup from the repository root.")
        resources = assets.verify()
        if args.mode == "frame":
            selection(args.number, args.number + 1)
            preset = PRESETS[args.preset]
            still(
                "frame",
                args.number,
                (preset.width, preset.height),
                preset.samples,
                f"frame-{args.number:04}.png",
            )
        elif args.mode == "covers":
            still("cover", 33, (3840, 2160), args.samples, "landscape.png")
            still("cover", 22, (2160, 3840), args.samples, "portrait.png")
        else:
            if args.shot:
                if args.start is not None or args.stop is not None:
                    parser.error("Use --shot or a frame range.")
                shots = [s for s in SHOTS if s.name == args.shot]
            else:
                shots = selection(
                    0 if args.start is None else args.start,
                    FRAMES if args.stop is None else args.stop,
                )
            movie(shots, args.preset, resources, args.clockwise)
    except (OSError, ValueError, sp.CalledProcessError) as exc:
        parser.exit(1, f"render: {exc}\n")


if __name__ == "__main__":
    main()
