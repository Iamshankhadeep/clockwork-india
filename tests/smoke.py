"""Run after make setup on a Mac with Metal ray tracing."""

import os
import subprocess
import sys
from io import BytesIO
from pathlib import Path

from PIL import Image, ImageStat

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import assets
from render import command
from timeline import SHOTS

# Pick lit moments with a mix of title cards, close-ups and wide shots.
FRAMES = (
    32,
    153,
    256,
    449,
    555,
    722,
    814,
    906,
    1090,
    1227,
    1337,
    1480,
    1547,
    1610,
    1704,
    1786,
    1888,
    2056,
    2187,
    2279,
    2460,
)


def read(args):
    proc = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if proc.returncode:
        raise RuntimeError(proc.stderr.decode(errors="replace"))
    return proc.stdout


def preview(kind, frame, w, h):
    png = read(command(kind, w, h, 8, frame, frame + 1, 1))
    with Image.open(BytesIO(png)) as image:
        if image.size != (w, h) or image.format != "PNG":
            raise ValueError(f"Wrong image format at {frame}")
        luminance = image.convert("L")
        stats = ImageStat.Stat(luminance)
        if not 4 < stats.mean[0] < 248 or stats.stddev[0] < 5:
            raise ValueError(f"Unexpectedly flat image at {frame}")
        return luminance.resize((32, 16)).tobytes()


def main():
    os.chdir(assets.ROOT)
    assets.verify()
    fingerprints = set()
    for shot, frame in zip(SHOTS, FRAMES, strict=True):
        if not shot.start <= frame < shot.stop:
            raise ValueError(f"Update the smoke test frame for {shot.name}")
        print(f"{shot.name}  {frame}", flush=True)
        fingerprints.add(preview("frame", frame, 640, 268))
    if len(fingerprints) != len(SHOTS):
        raise ValueError("Two shots rendered the same preview")
    if preview("demo", 575, 640, 268) == preview("study", 575, 640, 268):
        raise ValueError("Mesh inspection mode had no effect")
    preview("cover", 22, 360, 640)
    preview("cover", 33, 640, 360)
    size = 320 * 134 * 6
    frames = read(command("sequence", 320, 134, 4, 613, 615, 2))
    if len(frames) != size * 2 or frames[:size] == frames[size:]:
        raise ValueError("Missing or repeated RGB48 frame across the kite transition")
    print("Checked all 21 shots, the two covers, both offline modes and the RGB48 stream.")


if __name__ == "__main__":
    main()
