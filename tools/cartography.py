# India in relief. Survey of India outline via DataMeet, India Geodata.
# Elevation from Mapzen Terrain Tiles (SRTM/GMTED); Natural Earth rivers.
import json
import struct
from functools import lru_cache
from pathlib import Path

import numpy as np
import shapely as sp
from PIL import Image
from shapely.affinity import affine_transform
from shapely.geometry import shape

TILE_RANGES = {
    5: (range(21, 25), range(12, 16)),
    10: (range(732, 734), range(408, 410)),
}
DATA = Path(__file__).resolve().parents[1] / "build" / "inputs"


@lru_cache(None)
def dem(z):
    """Decode Terrarium elevations into one grid, in metres, for a given zoom level."""
    columns, rows = TILE_RANGES[z]
    files = [(x, y, DATA / "tiles" / f"{z}_{x}_{y}.png") for x in columns for y in rows]
    i = min(a for a, b, p in files)
    j = min(b for a, b, p in files)
    r = np.zeros(
        (
            (max(b for a, b, p in files) - j + 1) * 256,
            (max(a for a, b, p in files) - i + 1) * 256,
        )
    )
    for a, b, p in files:
        with Image.open(p) as tile:
            if tile.size != (256, 256):
                raise ValueError(f"Wrong tile size for {p}")
            m = np.asarray(tile.convert("RGB"), float) @ np.array([256, 1, 1 / 256]) - 32768
        r[(b - j) * 256 : (b - j + 1) * 256, (a - i) * 256 : (a - i + 1) * 256] = m
    return i, j, r


def elevation(lon, lat, z):
    i, j, r = dem(z)
    u = np.clip(((lon + 180) / 360 * 2**z - i) * 256 - 0.5, 0, r.shape[1] - 1.01)
    v = np.clip(
        ((1 - np.arcsinh(np.tan(np.radians(lat))) / np.pi) * 0.5 * 2**z - j) * 256 - 0.5,
        0,
        r.shape[0] - 1.01,
    )
    x = u.astype(int)
    y = v.astype(int)
    return (r[y, x] * (x + 1 - u) + r[y, x + 1] * (u - x)) * (y + 1 - v) + (
        r[y + 1, x] * (x + 1 - u) + r[y + 1, x + 1] * (u - x)
    ) * (v - y)


def level(x, y):
    h = np.maximum(elevation(x / 0.93 + 82.6, y + 22.35, 5), 0)
    return 0.294 + np.power(h / 2900, 0.785) * 0.651


def xyz(q):
    x, y = q.T
    return np.stack([x, y, level(x, y)], axis=-1)


def project(poly):
    return affine_transform(poly, [0.93, 0, 0, 1, -0.93 * 82.6, -22.35])


def india(output: Path):
    """Triangulate the relief, then trace contour lines, rivers, stops and rail paths."""
    geo = project(
        sp.from_geojson((DATA / "India.geojson").read_text(encoding="utf-8")).geoms[0]
    )
    land = sp.union_all(
        [sp.Polygon(p.exterior) for p in geo.geoms if p.area > 0.0004]
    ).simplify(0.018)
    print("Projected bounds", land.bounds)
    step = 0.068
    x, y = np.meshgrid(np.arange(-15, 15 + step, step), np.arange(-16, 15 + step, step))
    near = sp.intersects_xy(land.buffer(0.15), x, y)
    cells = near[:-1, :-1] & near[1:, 1:] & near[:-1, 1:] & near[1:, 1:]
    xx = x[:-1, :-1][cells]
    yy = y[:-1, :-1][cells]
    boxes = sp.box(xx, yy, xx + step, yy + step)
    sp.prepare(land)
    outside = ~sp.contains(land, boxes)
    a, b = xx[~outside], yy[~outside]
    tri = np.column_stack(
        [a, b, a + step, b, a + step, b + step, a, b, a + step, b + step, a, b + step]
    ).reshape(-1, 2)
    edge = sp.get_parts(sp.intersection(boxes[outside], land))
    ext = sp.get_parts(sp.constrained_delaunay_triangles(edge))
    co = sp.get_coordinates(ext).reshape(-1, 4, 2)[:, :3].reshape(-1, 2)
    points = xyz(np.concatenate([tri, co])).astype("f")
    print(len(points), "vertices")
    voids = []
    for d in [0.0, 0.099, 0.176, 0.312, 0.63]:
        buffered = land if d == 0 else land.buffer(d, quad_segs=3).simplify(0.021)
        for polygon in buffered.geoms:
            if polygon.area < 0.045 and d > 0:
                continue
            v = xyz(sp.get_coordinates(polygon.exterior))
            if d > 0:
                v[:, 2] = 0.023
            voids.append([d, v])
    streams = []
    data = json.loads((DATA / "rivers.json").read_text(encoding="utf-8"))
    for feature in data["features"]:
        f = feature["properties"]
        a = project(shape(feature["geometry"]))
        if not a.intersects(land):
            continue
        for b in sp.get_parts(a.intersection(land)):
            if b.length < 0.37:
                continue
            path = xyz(sp.get_coordinates(sp.segmentize(b, 0.033)))
            path[:, 2] += 0.019
            streams.append((0.031 if f["scalerank"] <= 3 else 0.018, path))
    top = []
    for h in (0.35, 0.415, 0.485, 0.586, 0.715, 0.888, 1.108, 1.279):
        elements = points.reshape(-1, 3, 3).astype(float)
        vs = elements[(elements[:, :, 2].min(1) < h) & (elements[:, :, 2].max(1) >= h)]
        segments = []
        for a, b in zip(vs.transpose(1, 0, 2), vs[:, [1, 2, 0]].transpose(1, 0, 2)):
            hit = (a[:, 2] < h) != (b[:, 2] < h)
            segments.append(
                np.where(
                    hit[:, None],
                    a + (b - a) * ((h - a[:, 2]) / (b[:, 2] - a[:, 2] + 1e-12))[:, None],
                    np.nan,
                )
            )
        seg = np.stack(segments, axis=1).reshape(-1, 3)
        top.append(seg[np.isfinite(seg[:, 0])])
    # Coordinates are ordered as in the timeline. Interpolate each bend to follow
    # the terrain, then raise short dips to keep the train above the brass deck.
    nodes = [
        (77.58, 34.16),
        (78.04, 27.175),
        (75.826, 26.927),
        (73.41, 19.24),
        (72.83, 18.92),
        (76.46, 15.34),
        (76.34, 9.50),
        (78.12, 9.92),
        (86.09, 19.89),
        (88.35, 22.58),
        (93.35, 26.59),
    ]
    bends = [
        [(76.38, 31.12), (77.32, 28.69)],
        [],
        [(75, 24.97), (73.9, 23.01), (73.36, 21.18), (73.17, 20.27)],
        [],
        [(73.88, 17.34), (75.47, 15.91)],
        [(76.41, 13.11), (76.8, 11.36)],
        [],
        [(79.13, 11.44), (80.13, 13.28), (80.5, 15.53), (82.02, 16.87), (83.66, 18.32)],
        [(86.43, 20.84), (87.18, 21.86)],
        [
            (87.72, 23.66),
            (87.96, 25.41),
            (88.44, 26.64),
            (89.75, 26.45),
            (91.72, 26.25),
        ],
    ]

    def proj(x):
        return (np.array(x) - [82.6, 22.35]) * [0.93, 1.0]

    routes = []
    for i, bb in enumerate(bends):
        c = proj([nodes[i]] + [list(t) for t in bb] + [nodes[i + 1]])
        for _ in range(3):
            lo = c[:-1] * 0.76 + c[1:] * 0.24
            hi = c[:-1] * 0.24 + c[1:] * 0.76
            c = np.vstack([c[0], np.stack([lo, hi], axis=1).reshape(-1, 2), c[-1]])
        ln = sp.LineString(c)
        c = xyz(
            sp.get_coordinates(
                sp.line_interpolate_point(
                    ln, np.linspace(0, ln.length, 1 + int(ln.length / 0.0375))
                )
            )
        )
        for _ in range(5):
            c[1:-1, 2] = np.maximum(c[1:-1, 2], (c[:-2, 2] + c[2:, 2]) * 0.5)
        c[:, 2] += 0.092
        routes.append((i, c))
    with (output / "relief.bin").open("wb") as f:

        def num(a):
            f.write(struct.pack("<i", a))

        def vector(x):
            num(len(x))
            f.write(np.asarray(x, "<f").tobytes())

        vector(points)
        a, b = points[:, :2].astype(float).T
        z = 0.052
        nx = level(a - z, b) - level(a + z, b)
        ny = level(a, b - z) - level(a, b + z)
        n = np.stack([nx, ny, np.full_like(nx, 2 * z)], axis=-1)
        vector(n / np.linalg.norm(n, axis=1)[:, None])
        for group in [voids, streams, routes]:
            num(len(group))
            for w, p in group:
                f.write(struct.pack("<f", w))
                vector(p)
        vector(np.concatenate(top))
        vector(xyz(proj(nodes)))
    print(f"{len(voids)} contour bands, {len(streams)} streams, {len(routes)} route segments")


def passmesh(output: Path):
    """Sample the close-up height field used behind the Ladakh monastery."""
    x, y = np.meshgrid(np.linspace(77.47, 77.86, 512), np.linspace(33.939, 34.28, 512))
    z = elevation(x, y, 10)
    print("Ladakh elevation (metres)", z.min(), z.max())
    z.astype("<f").tofile(output / "ladakh.bin")
