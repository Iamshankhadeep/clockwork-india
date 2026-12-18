import struct
from functools import lru_cache
from io import BytesIO
from pathlib import Path

import freetype as ft
import numpy as np
import uharfbuzz as hb
from fontTools.pens.basePen import BasePen
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont
from shapely import MultiPolygon, Polygon, constrained_delaunay_triangles, get_parts
from shapely.affinity import affine_transform
from shapely.geometry import Point
from shapely.ops import unary_union

# The local font collections are optional. The default set is fetched from
# Google Fonts and instantiated in RAM so HarfBuzz, FreeType and fontTools
# all see the same outlines and advance widths.
SYSTEM_DIR = Path("/System/Library/Fonts/Supplemental")
FONT_DIR = Path(__file__).resolve().parents[1] / "build" / "inputs" / "fonts"
OPEN_FAMILIES = {
    "Baskerville": ("librebaskerville", 660),
    "Bangla MN": ("notoserifbengali", 650),
    "Iowan Old Style": ("cinzel", 670),
    "Devanagari Sangam MN": ("notoserifdevanagari", 620),
    "Kannada MN": ("notoserifkannada", 620),
    "Malayalam MN": ("notoserifmalayalam", 620),
    "Tamil MN": ("notoseriftamil", 620),
    "Oriya MN": ("notoseriforiya", 620),
}
EN = ("Baskerville", 4)
BN = ("Bangla MN", 1)
TIT = ("Iowan Old Style", 6)


@lru_cache(None)
def face(name, num, use_system):
    if use_system:
        path = SYSTEM_DIR / (name + ".ttc")
        if not path.is_file():
            raise FileNotFoundError(f"Missing {path.name}. Use make assets FONT_SET=open.")
        data = path.read_bytes()
    else:
        family, weight = OPEN_FAMILIES[name]
        (path,) = (FONT_DIR / family).glob("*.ttf")
        with TTFont(path) as variable:
            axes = {axis.axisTag: axis.defaultValue for axis in variable["fvar"].axes}
            axes["wght"] = weight
            fixed = instantiateVariableFont(variable, axes, inplace=True)
            output = BytesIO()
            fixed.save(output)
            data = output.getvalue()
        num = 0
    return (
        hb.Font(hb.Face(data, num)),
        ft.Face(BytesIO(data), index=num),
        TTFont(BytesIO(data), fontNumber=num),
    )


def shape(text, kind, space=0):
    font, _, _ = face(*kind)
    b = hb.Buffer()
    b.add_str(text)
    b.guess_segment_properties()
    hb.shape(font, b, {"liga": False, "kern": True})
    units = font.face.upem
    cursor = 0
    for i, p in zip(b.glyph_infos, b.glyph_positions):
        if i.codepoint == 0:
            raise ValueError(f"Missing glyph in {text!r}")
        yield i.codepoint, cursor + p.x_offset, p.y_offset
        cursor += p.x_advance + space * units


def alpha(text, kind, size, space):
    h, ftf, _ = face(*kind)
    ftf.set_pixel_sizes(0, size)
    runs = []
    for i, x, y in shape(text, kind, space):
        ftf.load_glyph(i, ft.FT_LOAD_RENDER | ft.FT_LOAD_NO_HINTING)
        f = ftf.glyph
        img = f.bitmap
        if not img.width:
            continue
        a = np.array(img.buffer, np.uint8).reshape(img.rows, img.width)
        runs.append(
            (
                round(x * size / h.face.upem) + f.bitmap_left,
                -round(y * size / h.face.upem) - f.bitmap_top,
                a,
            )
        )
    xmin = min(x for x, y, a in runs)
    ymin = min(y for x, y, a in runs)
    xmax = max(x + a.shape[1] for x, y, a in runs)
    ymax = max(y + a.shape[0] for x, y, a in runs)
    ar = np.zeros((ymax - ymin, xmax - xmin), np.uint8)
    for x, y, a in runs:
        v = ar[y - ymin : y - ymin + a.shape[0], x - xmin : x - xmin + a.shape[1]]
        np.maximum(v, a, out=v)
    return ar


def over(dst, a, x, y):
    w, h = a.shape[1], a.shape[0]
    x -= w // 2
    y -= h // 2
    dst[y : y + h, x : x + w] = a


def layout(t1, t2, kind, latin):
    a = alpha(t1, latin, 125, 0.142)
    b = alpha(t2, kind, 82, 0.0)
    canvas = np.zeros((288, 2304), np.uint8)
    if a.shape[0] > 150 or b.shape[0] > 172 or max(a.shape[1], b.shape[1] + 490) > 2304:
        raise ValueError(f"Title does not fit atlas: {t1}")
    over(canvas, a, 1152, 77)
    over(canvas, b, 1152, 200)
    for s in [-1, 1]:
        x = 1152 + s * (b.shape[1] // 2 + 46)
        for i in range(16):
            m = 1 + round((8 - abs(i - 8)) * 0.77)
            canvas[200 - m : 200 + m, x + i - 8] = 254
        for i in range(185):
            canvas[199:202, x + s * (14 + i)] = int(240 * (1 - i / 185) ** 0.68)
    return canvas


HI = ("Devanagari Sangam MN", 0)
labels = [
    ("LADAKH", "लद्दाख", HI),
    ("AGRA", "आगरा", HI),
    ("JAIPUR", "जयपुर", HI),
    ("WESTERN GHATS", "पश्चिम घाट", HI),
    ("MUMBAI", "मुंबई", HI),
    ("HAMPI", "ಹಂಪಿ", ("Kannada MN", 1)),
    ("ALAPPUZHA", "ആലപ്പുഴ", ("Malayalam MN", 1)),
    ("MADURAI", "மதுரை", ("Tamil MN", 1)),
    ("KONARK", "କୋଣାର୍କ", ("Oriya MN", 1)),
    ("KOLKATA", "কলকাতা", BN),
    ("ASSAM", "অসম", BN),
    ("THE HIMALAYAS", "हिमालय", HI),
]


class Outline(BasePen):
    def __init__(self, g, x, y):
        BasePen.__init__(self, g)
        self.x = x
        self.y = y
        self.path = []
        self.poly = MultiPolygon([])

    def _moveTo(self, p):
        self.path = [p]

    def _lineTo(self, p):
        self.path.append(p)

    def _curveToOne(self, p1, p2, p3):
        p0 = self.path[-1]
        for t in np.linspace(0, 1, 10)[1:]:
            u = 1 - t
            self.path.append(
                tuple(
                    u * u * u * p0[i]
                    + 3 * u * u * t * p1[i]
                    + 3 * u * t * t * p2[i]
                    + t * t * t * p3[i]
                    for i in range(2)
                )
            )

    def _qCurveToOne(self, p1, p2):
        p0 = self.path[-1]
        for t in np.linspace(0, 1, 8)[1:]:
            self.path.append(
                tuple(
                    (1 - t) ** 2 * p0[i] + 2 * (1 - t) * t * p1[i] + t * t * p2[i]
                    for i in range(2)
                )
            )

    def _closePath(self):
        if len(self.path) < 3:
            return
        p = Polygon([(x + self.x, y + self.y) for x, y in self.path]).buffer(0)
        self.poly = self.poly.symmetric_difference(p)


def word(text, kind, space):
    _, _, font = face(*kind)
    gs = font.getGlyphSet()
    pieces = []
    for gid, x, y in shape(text, kind, space):
        pen = Outline(gs, x, y)
        gs[font.getGlyphName(gid)].draw(pen)
        pieces.append(pen.poly)
    o = unary_union(pieces)
    x, y, X, Y = o.bounds
    f = 1 / (Y - y)
    return affine_transform(o, [f, 0, 0, f, -f * (x + X) * 0.5, -f * (y + Y) * 0.5]).simplify(
        0.00048
    )


def beveltext(text, kind, space, bev, width):
    """Extrude a shaped word. The last field distinguishes face, bevel and side."""
    o = word(text, kind, space)
    if not kind[-1]:
        o = affine_transform(o, [width / (o.bounds[2] - o.bounds[0]), 0, 0, 1, 0, 0])
    bound = o.boundary
    inside = o.buffer(-bev, join_style="mitre", mitre_limit=3.2)
    rims = o.difference(inside)
    triangles = []
    for section, mat in [(inside, 0), (rims, 1)]:
        for t in get_parts(constrained_delaunay_triangles(section)):
            xyz = []
            for x, y in list(t.exterior.coords)[:3]:
                depth = 1.0 if mat == 0 else min(1.0, bound.distance(Point(x, y)) / bev)
                xyz.extend([x, y, depth])
            triangles.append(xyz + [mat])
    for p in get_parts(o):
        for r in [p.exterior] + list(p.interiors):
            for (x, y), (u, v) in zip(r.coords, list(r.coords)[1:]):
                triangles.extend(
                    [[x, y, 0, u, v, 0, x, y, -1, 2], [x, y, -1, u, v, 0, u, v, -1, 2]]
                )
    return np.asarray(triangles, "<f")


# Widths in cap heights keep a change of typeface from overrunning the
# tram signs or moving the gemstones that flank the title plaque.
WIDTHS = [
    5.141,
    2.797,
    5.496,
    4.531,
    2.913,
    2.905,
    9.847,
    4.512,
    1.570,
    1.028,
    0.778,
    0.646,
    1.461,
    9.676,
    7.874,
    2.520,
    1.984,
    1.118,
    5.119,
    1.570,
    10.889,
    12.146,
    14.079,
    14.455,
]
# Indices here are the IDs in the scene calls to letters().
WORDS = [
    ("INDIA", TIT, 0.18, 0.016),
    ("भारत", HI, 0, 0.014),
    ("INDIA", EN, 0.20, 0.016),
    ("কলকাতা", BN, 0, 0.009),
    ("হাওড়া", BN, 0, 0.008),
    ("ধর্মতলা", BN, 0, 0.008),
    ("ESPLANADE", EN, 0.095, 0.01),
    ("কলেজ স্ট্রিট", BN, 0, 0.009),
    ("২৪", BN, 0, 0.008),
    ("N", TIT, 0, 0.012),
    ("E", TIT, 0, 0.012),
    ("S", TIT, 0, 0.012),
    ("W", TIT, 0, 0.012),
    ("HOOGHLY", EN, 0.22, 0.009),
    ("HOWRAH", EN, 0.12, 0.01),
    ("বইঘর", BN, 0, 0.01),
    ("মিষ্টি", BN, 0, 0.01),
    ("চা", BN, 0, 0.01),
    ("কলকাতা ট্রাম", BN, 0, 0.008),
    ("২৪", BN, 0, 0.02),
    ("B. B. D. BAGH", EN, 0.1, 0.01),
    ("ARABIAN SEA", EN, 0.16, 0.012),
    ("BAY OF BENGAL", EN, 0.14, 0.012),
    ("INDIAN OCEAN", EN, 0.21, 0.012),
]


def generate(output: Path, use_system: bool):
    atlas = [
        layout(en, local, (*kind, use_system), (*EN, use_system)) for en, local, kind in labels
    ]
    np.concatenate(atlas, axis=0).tofile(output / "labels.raw")
    with (output / "letters.bin").open("wb") as f:
        for (word, kind, space, bevel), width in zip(WORDS, WIDTHS, strict=True):
            m = beveltext(word, (*kind, use_system), space, bevel, width)
            if not len(m) or not np.isfinite(m).all():
                raise ValueError(f"Invalid mesh for {word}")
            f.write(struct.pack("<i", len(m)))
            f.write(m.tobytes())
    print(f"{len(labels)} bilingual labels, {len(WORDS)} meshes")
