"""The edit uses zero-based frame numbers and exclusive end points throughout."""

from dataclasses import dataclass

FPS = 24
FRAMES = 2572


@dataclass(frozen=True)
class Shot:
    name: str
    start: int
    stop: int
    samples: int = 96
    shutter: int = 12

    def clip(self, start, stop):
        left, right = max(self.start, start), min(self.stop, stop)
        if left < right:
            return Shot(self.name, left, right, self.samples, self.shutter)


SHOTS = (
    Shot("peacock", 0, 106, 100, 10),
    Shot("atlas", 106, 207),
    Shot("ladakh", 207, 360, 90, 10),
    Shot("dome", 360, 461),
    Shot("agra", 461, 614),
    Shot("jaipur", 614, 766),
    Shot("railway", 766, 868),
    Shot("ghats", 868, 970),
    Shot("mumbai", 970, 1122),
    Shot("hampi", 1122, 1275),
    Shot("alappuzha", 1275, 1376),
    Shot("madurai", 1376, 1529),
    Shot("coast", 1529, 1580),
    Shot("wheel", 1580, 1630),
    Shot("konark", 1630, 1732),
    Shot("howrah", 1732, 1834),
    Shot("tram", 1834, 1936),
    Shot("assam", 1936, 2088),
    Shot("return", 2088, 2240),
    Shot("iris", 2240, 2342),
    Shot("india", 2342, FRAMES),
)

# The kite passes very close to the lens. More distinct times within the
# shutter prevent its spokes from breaking up into a stack of hard edges.
KITE = (
    (605, 608, 96, 48),
    (608, 613, 192, 192),
    (613, 615, 96, 96),
    (615, 620, 192, 192),
    (620, 623, 96, 48),
    (623, 626, 96, 24),
)


@dataclass(frozen=True)
class Preset:
    width: int
    height: int
    samples: int
    shutter: int


PRESETS = {
    "draft": Preset(640, 268, 4, 1),
    "preview": Preset(1280, 536, 16, 2),
    "hd": Preset(1920, 804, 36, 4),
    "master": Preset(3840, 1608, 96, 12),
}


def selection(start=0, stop=FRAMES):
    if not 0 <= start < stop <= FRAMES:
        raise ValueError(f"Choose 0 <= start < stop <= {FRAMES}.")
    return [part for s in SHOTS if (part := s.clip(start, stop))]


def passes(shot, quality):
    """Yield contiguous renderer calls inside one encoded shot."""
    if quality != "master":
        preset = PRESETS[quality]
        yield Shot(shot.name, shot.start, shot.stop, preset.samples, preset.shutter)
        return
    pos = shot.start
    for a, b, samples, shutter in KITE:
        part = shot.clip(a, b)
        if part is not None:
            if pos < part.start:
                yield shot.clip(pos, part.start)
            yield Shot(shot.name, part.start, part.stop, samples, shutter)
            pos = part.stop
    if pos < shot.stop:
        yield shot.clip(pos, shot.stop)
