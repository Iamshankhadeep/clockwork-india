#pragma once
#include "city.h"
void rivet(V p, float size, int side, int mat = GOLD) {
    Hold t(p, rx(-side * PI * .5f));
    cyl(O, size, .011f, mat, 7, false);
}
void truss(V a, V b, float w, int mat, int edge, int s, int lod) {
    V q = b - a;
    float l = len(q);
    if (l < .001f)
        return;
    V u = q / l;
    Hold t((a + b) * .5f, M{u, Y, cross(u, Y)});
    box(O, V{l, .82f * w, w}, mat, lod > .5 ? .094f * w : 0, edge);
    if (lod) {
        for (int j : {-1, 1})
            box(Z * (.465f * w * j), V{l, w * 1.18f, w * .161f}, edge);
        if (lod > 1) {
            int n = max(2, int(l / .103f));
            for (int j = 0; j < n; j++)
                rivet(X * ((j / float(n) - .5f) * l) + Y * w * .402f * s, .009f, s, BRASS);
        }
    }
}
void howrah(float time, int lod = 2) {
    // Deck and two cantilevers of Rabindra Setu
    float bend = sm(-1.4f, 1.f, time);
    float base = 1.075f - .54f * (1 - bend);
    float up = sm(.034f, 2.32f, time);
    float advance = sm(1.27f, 5.05f, time);
    float sideReach = .53f + advance * 7.47f;
    float traffic = sm(5.3, 5.9, time);
    float width = .533f;
    for (int s : {-1, 1}) {
        V foot = X * (8 * s);
        if (lod) {
            gear(foot + Z * .052f, 1.043, 36, .235, s * (T * .54f + up * 1.68f), BRONZE, GOLD, 8, .38f,
                 lod);
            ring(foot + Z * .29f, .748, .102, .113, BRASS, 72, .016, GOLD);
            marks(foot + Z * .403, .785, 72, .01, .018, CHAIN, .064, -s * T * .4f, 6);
            for (int j : {-1, 1}) {
                V p = foot + Y * j * 1.52;
                gear(p + Z * .06f, .538, 18, .12, -s * (2 * T * .54f + up * 3.36f), STEEL, BRASS, 6, .35,
                     1);
            }
        }
        slab(foot.x, 0, -.085f, .682, 1.51, .569, STONE, .07, BRONZE);
        slab(foot.x, 0, .46, .73, 1.595, .073, BRASS, .017, GOLD);
        slab(s * 11.565f, 0, .39, .578, 1.287, base - .46, STONE, .03, BRASS);
        slab(s * 14, 0, base - .15, 4.83, 1.23, .148, SLATE, .01, BRASS);
        float height = base + .091f + 2.82f * up;
        for (int j : {-1, 1}) {
            V co = foot + Y * (width * j);
            for (int d : {-1, 1}) {
                V lo = co + X * (d * .18f) + Z * .494f, hi = co + X * (d * .101f) + Z * height;
                truss(lo, hi, .127, STEEL, PLATINUM, j, lod);
                if (lod) {
                    truss(lo + Y * .063 * j, hi + Y * .063 * j, .026, BRONZE, GOLD, j, 1);
                }
                for (int i = 0; i < 10; i++) {
                    float t = i / 10.f, k = t + .10f;
                    V a = ler(lo, hi, t), b = ler(lo, hi, k);
                    if (d == 1)
                        strip(a, a - X * 2 * ler(.18f, .101f, t), .034f, BRASS);
                    strip(a, b - X * (2 * d * ler(.18f, .101f, k)), .021f, PLATINUM);
                }
            }
            box(co + Z * .61f, V{.617, .309, .216}, BRONZE, .034, GOLD);
            box(co + Z * height, V{.355, .241, .111}, STEEL, .022, BRASS);
            if (lod) {
                ball(co + Z * (height + .091f), .035f, up > .88 ? LAMP : BRASS, 10);
            }
            if (lod) {
                Hold r(co + Z * (base + .18f + up * .71f) + Y * .082f * j, rx(-j * PI / 2));
                gear(O, .27, 16, .076, 1.59f * T * j, BRONZE, GOLD, 6, .34f, 1);
            }
        }
        for (int k = 0; k < 4; k++) {
            float z = ler(base + .06f, height, .23f + k * .255f);
            V v = foot + Z * z;
            strip(v - Y * width, v + Y * width, .065f, k == 3 ? BRASS : STEEL);
            if (k < 3) {
                strip(v - Y * width, v + Y * width + Z * .255f * (height - base - .06f), .032, PLATINUM);
                strip(v + Y * width, v - Y * width + Z * .255f * (height - base - .06f), .032, PLATINUM);
            }
        }
        for (int inward : {-1, 1}) {
            int N = inward == 1 ? 16 : 7;
            float arm = inward == 1 ? 8.f : 3.5f, reach = inward == 1 ? sideReach : arm;
            float begin = 8.f * s;
            V dp = V{begin - s * inward * reach * .5f, 0, base};
            box(dp - Z * .098f, V{reach, 1.34, .157}, SLATE, .02, STEEL);
            if (lod) {
                box(dp - Z * .018f, V{reach, .012, .009}, IVORY);
                for (int j : {-1, 1}) {
                    box(dp + Y * .635 * j - Z * .006, V{reach, .118, .061}, BRONZE, .012, GOLD);
                    box(dp + Y * .668 * j + Z * .063, V{reach, .009, .012}, GOLD);
                    box(dp + Y * .651 * j - Z * .127, V{reach, .048, .053}, BRASS, .012, GOLD);
                    for (int i = 0; i < reach / .117; i++) {
                        V st = V{begin - i * .117f * s * inward, .669f * j, base};
                        bar(st, st + Z * .066, .011, .011, BRASS);
                    }
                }
            }
            auto node = [&](int i, int j, int k) {
                float x = i * .5f;
                float u = inward == 1 ? sat(x / 5.f) : x / 3.5f;
                float raise = inward == 1 ? sm(.3f + i * .194f, 2.34f + i * .192f, time)
                                          : sm(.04 + i * .126f, 2.31f + i * .125f, time);
                if (i == 0)
                    raise = up;
                float hi = inward == 1 ? ler(2.82f, .98f, u) - .47f * sinf(u * PI)
                                       : ler(2.82f, .53f, u) - .135f * sinf(u * PI);
                float lo = inward == 1 ? ler(.1f, .33f, u) + .142f * sinf(u * PI) : .1f;
                if (inward == 1 && x > 5.f) {
                    hi += .039f * sinf((x - 5.f) / 6.f * PI);
                    lo += .031f * sinf((x - 5.f) / 6.f * PI);
                }
                float z = base + ler(k ? .091f : .032f, k ? hi : lo, raise);
                return V{begin - s * inward * min(x, reach), j * width, z};
            };
            for (int i = 0; i < N && i * .5f < reach - .0001f; i++) {
                for (int j : {-1, 1}) {
                    V a = node(i, j, 0), b = node(i, j, 1), c = node(i + 1, j, 0), d = node(i + 1, j, 1);
                    int L = lod > 0 && j == -1 ? lod : min(lod, 1);
                    truss(a, c, .067, STEEL, PLATINUM, j, L);
                    truss(b, d, inward == 1 && i >= 10 ? .063 : .084, STEEL, PLATINUM, j, L);
                    if (i > 0) {
                        truss(a, b, .041, STEEL, BRASS, j, L);
                        if (a.z > base + .08f)
                            strip(V{a.x, a.y, base}, a, .021f, BRASS);
                    }
                    if (i % 2 == 0)
                        truss(b, c, .049, PLATINUM, STEEL, j, L);
                    else
                        truss(a, d, .049, PLATINUM, STEEL, j, L);
                    if (i < 7) {
                        V e = ler(b, c, .5f);
                        if (i % 2)
                            e = ler(a, d, .5f);
                        strip(e, i % 2 ? ler(c, d, .5f) : ler(a, b, .5f), .022, BRASS);
                        strip(e, i % 2 ? b : d, .018f, STEEL);
                    }
                    if (lod)
                        for (V q : {a, b}) {
                            box(q, V{.121, .112, .082}, PLATINUM, .009, STEEL);
                            rivet(q + Y * j * .055, .024, j);
                        }
                    if (lod && T > 16.f + .11f * i) {
                        ball(b + Z * .051, .019, LAMP, 8);
                        ball(V{a.x, .664f * j, base + .077f}, .016, GLOW, 6);
                    }
                    strip(b, node(i + 1, -j, 1), .022f, PLATINUM);
                    if (j < 0) {
                        strip(d, node(i + 1, -j, 1), .044f, STEEL);
                        strip(V{c.x, -.717f, base - .12f}, V{c.x, .717f, base - .12f}, .055, PLATINUM);
                    }
                }
            }
        }
    }
    if (lod && traffic > 0) {
        for (int side : {-1, 1})
            for (int i = 0; i < 23; i++) {
                float x = fmodf(100 + i * 1.33f + T * (.98f + .127f * (i % 2)), 30.f) - 15.f;
                Hold t(V{x * side, side * (i % 2 ? .148f : .332f), base - .09f * (1 - traffic)},
                       side > 0 ? I : rz(PI));
                int paint = i % 6 == 0 ? CREAM : i % 4 == 0 ? RED : i % 3 == 0 ? TEAL : YELLOW;
                slab(0, 0, .007, .205, .083, .04, paint, .008);
                slab(0, 0, .047, .122, .076, .028, GLASS, .007);
                slab(0, 0, .075, .098, .07, .006, paint);
                if (lod > 1)
                    for (int j : {-1, 1})
                        box(V{.102f, .029f * j, .031f}, V{.008, .016, .012}, LAMP);
            }
    }
}
