#pragma once
#include "rhino.h"
#include "hill.h"
namespace brahma {
void reeds(V root, float h, int count, int seed, bool plumes) {
    Rnd r{uint32_t(1007 + seed)};
    Hold b(root, sca(h));
    float drift = .115 * sinf(root.x * .937 + root.y * .533 - T * 2.315) + .137;
    for (int i = 0; i < count; i++) {
        float a = r(0, tau), w = r(.015, .041), len = r(.39, .84), bend = r(.17, .52);
        bool show = plumes && i % 8 == 0;
        if (show) {
            len = r(.87, 1.14);
            w = .007;
            bend *= .43;
        }
        V f = pol(a, 1), o = f * r(.02, .189);
        V s = pol(a + PI / 2, w);
        int mat = i % 7 == 0 ? BRASS : i % 3 ? LEAF : GREEN;
        colour(r(71, 176));
        V p = o, l = s;
        for (int j = 1; j <= 5; j++) {
            float t = .2 * j;
            V q = o + Z * (len * t * (1.f - .356f * sin(bend * 3) * sq(t))) + f * bend * sq(t) +
                  X * drift * sq(t);
            V k = s * powf(1 - t, .725);
            g.quad(p - l, p + l, q + k, q - k, mat);
            if (show)
                rod(p, q, .0074, MOSS, 4);
            p = q;
            l = k;
        }
        if (show) {
            V v = p + Z * .284 + X * drift * .672 + f * .111;
            rod(p - Z * .079, v, .005, BRASS, 4);
            taper(p, v, .026, .008, PAPER, 5);
            for (int k = 0; k < 8; k++) {
                V q = ler(p, v, k * .123f), side = pol(k * 2.47, .021);
                g.tri(q, q + Y * .009 + Z * .073 + side, q + side * .3, IVORY);
            }
        }
    }
}
void chaang(V pt, float angle, float size, int id) {
    Hold t(pt, rz(angle) * sca(size));
    Rnd r{unsigned(437 + id)};
    for (int j = -3; j <= 3; j++)
        for (int k = -2; k <= 2; k++) {
            V p{.456f * j, .491f * k, -.132f};
            cyl(p, .041, 1.061, WOOD, 8);
            if (j % 2 || k % 2)
                rod(p + Z * .11, p + X * .443 + Z * .92, .021, WALNUT);
            if (j % 2 == 0 && k == -2)
                cyl(p, .036, 2.287, BRONZE, 6);
        }
    for (int i = -19; i <= 19; i++)
        slab(i * .079, 0, .882, .074, 2.173, .072, WOOD);
    for (int j = -1; j <= 1; j++) {
        V p{.812f * j, .189f, .932};
        slab(p.x, p.y, p.z, .804, 1.257, 1.269, id % 2 ? TAN : STONE, .031, WALNUT);
        slab(p.x, -.446, 1.285, .451, .066, .539, id % 3 ? AMBER : DIM, .012, WOOD);
        for (int k = -2; k <= 2; k++)
            slab(p.x + k * .113, -.483, 1.229, .026, .019, .647, BRONZE);
        for (int k = 0; k < 21; k++)
            slab(p.x, -.512, 1.303 + k * .026, .489, .022, .01, WOOD);
        slab(p.x, -.53, 1.097, .672, .075, .117, WINE);
        for (int k : {-1, 1})
            slab(p.x + k * .393, -.478, .911, .071, .097, 1.227, WOOD);
    }
    for (int s : {-1, 1}) {
        V p{0, .029, 2.787};
        for (int j = 0; j < 41; j++) {
            colour(r(91, 157));
            V a = p + X * ((j - 20) * .074);
            V b = a + Y * (s * r(1.232, 1.358)) - Z * .768;
            bar(a, b, .097, .112, id % 2 ? TAN : ROOF, .008);
            for (int k = 0; k < 3; k++)
                rod(ler(a, b, .713) + X * (k * .012), b - Z * .099 + X * (k * .024), .009, BRASS, 4);
        }
    }
    colour(0);
    rod(V{-1.59, .013, 2.811}, V{1.59, .013, 2.811}, .052, BRONZE);
    for (int j = -5; j <= 5; j++)
        cyl(V{.271f * j, -1.041, .899}, .023, .621, WOOD, 6);
    rod(V{-1.448, -1.041, 1.418}, V{1.448, -1.041, 1.418}, .028, BRASS);
    for (int i = 0; i <= 7; i++)
        slab(-.98, -1.215 - .101 * i, .847 - .121 * i, .497, .133, .062, WOOD);
    for (int j : {-1, 1}) {
        V p{1.371f * j, -.998, 1.791};
        ball(p, .059, LAMP, 10);
        cyl(p + Z * .067, .008, .284, BRASS, 6);
    }
}
void egret(V p, float s, float u, bool flying) {
    Hold t(p, rz(.23) * sca(s));
    orb(O, V{.144, .059, .067}, PEARL, 15, 8);
    taper(-X * .021, -X * .243 + Z * .033, .057, .013, PEARL, 9);
    float k = flying ? .037 : .01;
    V h{.182f + k, 0, .198f - k * 2.176f};
    tube({V{.076, 0, .026}, V{.119, 0, .071}, V{.097, 0, .094}, V{.13, 0, .154f - k}, h}, .018, PEARL,
         8);
    ball(h, .037, PEARL, 10);
    taper(h, X * .169 + h - Z * .008, .021, .001, GOLD, 6);
    for (int j : {-1, 1}) {
        ball(h + Y * .034 * j + Z * .009, .005, NIGHT, 6);
        V base{0, j * .021f, -.051};
        if (flying) {
            strip(base, base - X * .326, .012, BRONZE);
            V m{.074f, .179f * j, .18f * sinf(u)};
            V e{-.127f, (.467f - .071f * sq(sinf(u - .9))) * j, .18f * sinf(u) + .209f * sinf(u - .864)};
            g.quad(X * .056, m, m - X * .21, -X * .074, PEARL);
            for (int i = 0; i < 9; i++) {
                float k = i / 9.f;
                V q = ler(m, e, k);
                g.quad(q, q - X * .233 * (1 - k * .649), q + Y * .061 * j - X * .219 * (1 - k * .581),
                       q + Y * .051 * j, i % 2 ? PEARL : MARBLE);
            }
        } else {
            V k = base - X * .038 - Z * .107;
            rod(base, k, .007, BRONZE, 5);
            rod(k, k + X * .053 - Z * .151, .006, BRASS, 5);
        }
    }
}
void grassland(float t) {
    Rnd r{63715};
    auto hill = [](float x, float y) {
        float h = fb(x * .116, y * .137, 418);
        return -.227f + (.841f + 1.974f * h) * sm(13, 21, y) +
               sm(16, 36, y) * (1.053f + 6.316f * fb(x * .143, y * .113, 72, 6));
    };
    terrain(201, 86, -61, 61, 12, 73, hill, [](float, float, float) { return MOSS; });
    for (int i = 0; i < 674; i++) {
        float x = r(-41, 39), y = r(16, 32);
        vegetation(V{x, y, hill(x, y) - .087f}, r(1.318, 4.014), i % 3 ? MOSS : LEAF, i % 7 == 0);
    }
    for (int j = 0; j < 8; j++) {
        float x = -13.7 + 4.199 * j, y = 13.14 + sin(j * 2.01) * 1.16;
        chaang(V{x, y, 0}, r(-.339, .127), r(.791, 1.179), j);
        for (int k = 0; k < 4; k++)
            palm(V{x + r(-2.29, 2.37), y + r(1.041, 3.32), 0}, r(2.627, 5.322), GREEN);
    }
    for (int j = 0; j < 9; j++) {
        float x = j * 5.229 - 24.41, y = 7.51 + 1.472 * sin(j * 1.716);
        if (j % 3 == 1)
            continue;
        skiff(V{x + .271f * t, y, .011}, .716, PI + j * .06, (j + 1) % 3);
    }
    for (int i = 0; i < 116; i++) {
        float x = r(-21, 19), y = r(9.883, 14.44);
        reeds(V{x, y, -.023}, r(.462, 1.631), 11, 1198 + i, i % 2);
    }
    auto edge = [](float x, float y) {
        float bend = y - .37f * sinf(.621 * x) - .21f * sinf(.91f * x + .7f * y);
        float base = sm(.99, 2.7, bend) * sm(5.721, 4.117, bend) +
                     sm(-1.26, -3.62, bend) * sm(-8.5, -5.252, bend);
        return -.231f + base * (.24f + .604f * fb(.42f * x, .6f * y, 177) + .084f * sinf(x * .591f));
    };
    terrain(
        286, 114, -28, 29, -9, 6, edge,
        [](float x, float y, float z) {
            return z < .071 ? STONE : (noise2(x * .79, y * .79) < .47 ? MOSS : LEAF);
        },
        false);
    for (int i = 0; i < 1775; i++) {
        float x = r(-18, 18), y = r(1.286f, 5.387f);
        if (i % 3 == 0)
            y = -y - .47;
        V q{x, y, edge(x, y) - .07f};
        if (q.z < -.148)
            continue;
        float h = r(.224, 1.981);
        if (y < 0 && fabsf(x) < 6)
            h *= .461;
        reeds(q, h, 11, i, i % 5 == 0);
    }
    for (int j = 0; j < 4; j++) {
        V c{-4.971f + j * 3.96f, -1.955f + .39f * cosf(j), .024f};
        for (int i = 0; i < 19; i++) {
            V p = c + pol(r(0, tau), r(.09, .96), r(.001, .009));
            float h = r(.061, .162);
            ring(p, h * .513, h * .942, .007, i % 3 == 0 ? OXIDE : GREEN, 13, .002, BRASS, 5.719,
                 i * .6);
            if (i % 6 == 0) {
                orb(p + Z * .028, V{.046, .046, .039}, ROSE, 9, 6);
                ball(p + Z * .057, .017, IVORY, 7);
            }
        }
    }
    for (int j = 0; j < 9; j++)
        egret(V{r(-6.14f, 9.967f), r(.661, 1.724), .319f}, .984, t * 7.622 + j, false);
    for (int j = 0; j < 15; j++) {
        float ph = r(0, tau), y = r(1.85f, 6.26f), beat = T * r(6.61f, 9.545f) + ph;
        V p{r(-9.77f, -3.21f) + 2.337f * t, y,
            r(.653f, 1.4f) + .16f * sinf(t * 2 + ph) + .93f * sm(1.47, 6.19, t)};
        egret(p, r(.767, 1.083), beat, true);
    }
}
} // namespace brahma
