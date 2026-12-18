#pragma once
#include "machine.h"
void skiff(V p, float size, float a, int kind = 0) {
    {
        Hold w(p, rz(a) * sca(size));
        float t = T * 1.19f + p.x;
        for (int j = 0; j < 4; j++) {
            for (int k : {-1, 1}) {
                float reach = .54f + .24f * j + .029f * sinf(t * 1.4f);
                float m = kind == 1 ? .226f : .168f;
                vector<V> curve;
                for (int s = 0; s < 12; s++) {
                    float v = float(s) / 11.f;
                    float r = (.08f + m * .66f + .038f * j) * sinf(1.201f * v + .31f) +
                              .019f * sinf(t * 2.037f + v * 11) + v * .061f * j;
                    curve.push_back(V{.349f - v * reach - .151f * j, r * k, .001f});
                }
                tube(curve, .0042f - .00063f * j, j == 0 ? PLATINUM : j == 1 ? FROST : TEAL, 4);
            }
        }
    }
    Hold t(p + Z * (.009f * size * sinf(T * 3.15f + p.x)),
           rz(a) * rx(.025f * sinf(T * 2.f + p.y)) * sca(size));
    // high swept ends on a Bengali wooden riverboat
    float wid = kind == 1 ? .218f : .166f;
    for (int s : {-1, 1}) {
        vector<V> rail;
        V old{}, bot{};
        for (int i = 0; i <= 18; i++) {
            float u = (i - 9) / 9.f;
            float y = s * wid * (1.f - u * u);
            float z = .089f + .105f * powf(fabs(u), 3);
            V P = V{u * .63f, y, z};
            V Q = V{u * .49f, y * .55f, -.05f};
            if (i) {
                g.quad(old, P, Q, bot, kind == 1 ? TEAL : WALNUT);
                g.quad(old, P, P - Y * y, old * V{1, 0, 1}, WOOD);
            }
            old = P;
            bot = Q;
            rail.push_back(P);
        }
        tube(rail, .012, BRASS, 5);
    }
    for (int i = -5; i <= 5; i++)
        box(X * (i * .09f) + Z * (.093f + .105f * powf(fabs(i * .139f), 3)),
            V{.019f, 2 * wid * (1 - i * i * .019f), .012f}, TAN);
    if (kind == 1) {
        slab(0, 0, .10, .81, .32, .085, CREAM, .034);
        slab(-.02, 0, .18, .81, .32, .157, GLASS, .018);
        slab(-.02, 0, .33, .88, .35, .035, BRASS, .007, GOLD);
        for (int j = 0; j < 10; j++)
            for (int s : {-1, 1}) {
                box(V{-.403f + .086f * j, s * .161f, .254f}, V{.011f, .023f, .16f}, IVORY);
                if (j % 3)
                    box(V{-.363f + .086f * j, s * .16f, .255f}, V{.063f, .007f, .1f}, AMBER);
            }
        slab(0, 0, .364, .27, .23, .099, RED, .02);
        slab(0, 0, .463, .29, .257, .025, CREAM);
        cyl(X * (-.22f) + Z * .344f, .034, .193, BLACK, 12);
        ball(X * .406f + Z * .36f, .031f, LAMP);
    } else if (kind == 2) {
        rod(X * .07 + Z * .07, X * .07 + Z * .982, .012, BRONZE);
        for (int s : {-1, 1}) {
            float width = s == 1 ? .371f : .564f;
            V m = X * .07f + Z * .874f, e = m - Z * .69f + X * (width * s);
            V last = m, q = m;
            for (int j = 1; j <= 18; j++) {
                float f = j / 18.f;
                V v = ler(m, e, f);
                V u = ler(m, m - Z * .672f, f) + Y * (.07f * sinf(f * PI));
                g.quad(last, v, u, q, s > 0 ? IVORY : PAPER);
                last = v;
                q = u;
            }
            rod(m, e, .006, BRASS, 5);
        }
        g.tri(X * .07f + Z * .97f, X * .07f + Z * .88f,
              X * (-.26f) + Z * (.91f + .03f * sinf(T * 7 + p.x)) + Y * .061f * cosf(T * 4.39f), RED);
    } else {
        for (int j = 0; j < 9; j++) {
            float x = -.243f + j * .054f;
            V c = V{x, 0, .096};
            for (int i = 0; i < 11; i++) {
                float a = PI * i / 11, b = PI * (i + 1) / 11;
                V u = c + (Y * cosf(a) + Z * sinf(a)) * .142f,
                  v = c + (Y * cosf(b) + Z * sinf(b)) * .142f;
                g.quad(u, v, v + X * .055f, u + X * .055f, j % 4 ? PAPER : ROOF);
            }
        }
        rod(V{.34f, -.06f, .145f}, V{.04f, .468f, .012f}, .009, BRONZE);
    }
    ball(V{-.34f, 0, .158f}, .019f, LAMP, 8);
}
void urbanBlock(V p, float w, float d, float h, int style, Rnd &rng, int lod) {
    Hold t(p);
    int walls[] = {WALNUT, WOOD, STONE, BRICK, TAN, CHALK, DARKGOLD, SLATE, OXIDE, BRONZE};
    int tops[] = {BRONZE, TEAL, EBON, BRASS, ROOF, STONE, OXIDE, WALNUT};
    int wall = walls[style % 10], top = tops[rng.pick(8)];
    colour(rng(71, 158));
    slab(0, 0, 0, w, d, h, wall, lod >= 2 ? .013f : 0.f);
    if (lod > 0) {
        slab(0, 0, h, w + .028, d + .028, .034, top);
        slab(0, 0, h + .034, .86 * w, .87 * d, .011, style % 4 == 0 ? STEEL : WALNUT);
        if (style % 3 == 0) {
            slab(-w * .21, d * .211, h + .04, .43 * w, .461 * d, .079, wall);
            slab(-w * .21, d * .211, h + .117, .45 * w, .48 * d, .012, top);
        }
        if (style % 5 == 0)
            cyl(V{.18f * w, -.24f * d, h + .034f}, w * .14f, .127, CHAIN, 8, false);
        if (lod >= 2) {
            for (int i = 1; i < 3; i++)
                slab(0, 0, h * i / 3, w + .027, d + .026, .011, style % 3 ? DARKGOLD : BRASS);
            int n = int(w / .141f) + 1;
            for (int s = 0; s < 2; s++) {
                Hold side(s == 0 ? -Y * d * .501f : -X * w * .501f, s == 0 ? I : rz(-PI * .5f));
                for (int j = 0; j < n; j++)
                    for (int k = 0; k < 3; k++) {
                        float x = ((j + .5f) / n - .5f) * (s ? d : w);
                        int glass = rng() < .15f ? AMBER : rng() < .34f ? DIM : INK;
                        box(V{x, 0, h * (k + .53f) / 3}, V{.057, .008, h * .152f}, glass);
                    }
            }
        } else if (rng() < .54f) {
            slab(0, -d * .502f, h * .7f, w * .58f, .007, .026, rng() < .3f ? AMBER : BLACK);
        }
    } else if (style % 2 == 0)
        slab(0, 0, h, w, d, .017, top);
}
void vegetation(V p, float h, int c = LEAF, int lod = 0) {
    Hold t(p, sca(h));
    rod(O, Z * .66f, .049, WOOD, 6);
    if (!lod) {
        orb(Z * .66f, V{.331, .331, .39}, c, 7, 5);
        return;
    }
    Rnd r{hash32((int)(p.x * 9614.f + p.y * 101.f))};
    for (int i = 0; i < 7; i++) {
        V a = pol(tau * i / 6, i == 6 ? 0 : .174f, i == 6 ? .812f : r(.49f, .709f));
        float v = r(.14f, .26f);
        colour(int(r(65, 164)));
        rod(Z * .26f, a, .024, WOOD, 6);
        orb(a, V{v, v, v * 1.117f}, c, 8, 5);
        if ((c == MOSS || c == LEAF) && h > .56f) {
            for (int j = 0; j < 12; j++) {
                float ang = j * 2.39996f;
                float z = r(-.87f, 1.f);
                V pt = pol(ang, .901f * sqrtf(1 - z * z), z) * v;
                float w = r(.216f, .416f) * v;
                colour(int(r(67, 165)));
                V b = a + pt;
                V u = X * w, y = Y * w, l = Z * w * 1.21f;
                for (int k : {-1, 1}) {
                    g.tri(b + u, b + y, b + l * k, c);
                    g.tri(b + y, b - u, b + l * k, c);
                    g.tri(b - u, b - y, b + l * k, c);
                    g.tri(b - y, b + u, b + l * k, c);
                }
            }
        }
    }
}
void palm(V p, float h, int c = LEAF) {
    Hold t(p, sca(h));
    V a = V{.047, 0, .837};
    cone(O, .029, .016, .85f, WOOD, 7, false);
    rod(Z * .802, a, .023, WALNUT);
    Rnd r{6757};
    for (int i = 0; i < 14; i++) {
        float f = tau * i / 14 + r(-.115, .115);
        V v = pol(f), u = cross(v, Z);
        float l = r(.246, .414);
        float rise = r(.109, .41);
        V old = a;
        for (int j = 0; j < 8; j++) {
            float s = (j + 1) * .125f;
            V b = a + v * l * s + Z * (rise * s - .306 * s * s);
            V w = u * (.011f + .052f * sinf(PI * s));
            g.tri(old, b - w - Z * .018f, b, i % 3 == 0 ? TEAL : c);
            g.tri(old, b + w - Z * .018f, b, i % 3 == 0 ? TEAL : c);
            old = b;
        }
    }
}
void waterside(int side) {
    Rnd r{uint32_t(625 + side)};
    Hold region(X * (8.65f * side), side > 0 ? I : rz(PI));
    slab(15, 0, -1, 30, 88, 1.49, WALNUT, .12, BRASS);
    for (int i = 0; i < 7; i++) {
        float x = -(7 - i) * .12f;
        slab(x, 0, -.1, .139, 88, .173 + .062 * i, i == 6 ? BRASS : STONE, .012);
    }
    for (int i = -24; i < 24; i++) {
        if (i % 5 == 0) {
            slab(-.578, i * 1.33, .04, 1.95, .46, .11, WOOD, .035, BRASS);
            for (int j = 0; j < 4; j++) {
                cyl(V{-1.43f + (j % 2) * .39f, i * 1.33f + (j > 1 ? .185f : -.185f), 0}, .033, .261,
                    BRONZE, 7);
            }
        }
        float y = i * 1.33f;
        if (i != 0) {
            cyl(V{.047f, y, .48}, .031, .394, CHAIN, 7);
            ball(V{.05f, y, .905f}, .041, LAMP, 7);
            vegetation(V{.341f, y + r(.19, .52), .49}, r(.24, .61), i % 3 ? MOSS : TEAL, 0);
        }
    }
    for (int i = 0; i < 17; i++) {
        float x = .86f + i * 1.146f;
        if (i % 2 == 0)
            slab(x - .52f, 0, .488, .032, 68, .009, BRASS);
        for (int j = -19; j < 32; j++) {
            float y = j * 1.073f + .17f * sinf(i * .78f);
            if (fabsf(y) < .96f)
                continue;
            float h = r(.23f, 1.18f) * (i == 0 ? .73f : 1.f);
            int style = r.pick(10);
            if (i > 3 && r() < .16)
                h *= r(1.5f, 2.8f);
            if (i == 0 && j % 3 == 0) {
                palm(V{x, y, .49}, .84);
                continue;
            }
            if (i % 3 == 2 && j % 5 == 1) {
                gear(V{x, y, .483}, .495, 19, .076, T * .56f, BRONZE, GOLD, 5, .25, 0);
                continue;
            }
            int lod = fabs(y) < 13 && i < 4 ? 2 : i < 9 ? 1 : 0;
            for (int k = 0; k < (style % 3 ? 1 : 2); k++) {
                float d = style % 3 ? r(.62, .965) : r(.364, .458);
                urbanBlock(V{x, style % 3 ? y : y + .247f * (k ? 1 : -1), .49}, r(.61, .874), d,
                           h * (1.f + .1f * k), style, r, lod);
            }
        }
    }
}
void citySkyline(float y = 32.f) {
    Rnd r{872};
    for (int j = 0; j < 5; j++)
        for (int i = -24; i < 25; i++) {
            float x = i * 1.49f + sin(j * .954f);
            int style = r.pick(10);
            float z = r(.92f, 3.12f) + .34f * j;
            urbanBlock(V{x, y + j * 1.55f, 0}, r(.95f, 1.45f), 1.34, z, style, r, 1);
            if (i % 3 == 0 && j < 3) {
                V p = V{x, y + j * 1.55f, z};
                bezel(p, .438, .264, STONE, .023, BRASS, 14);
                orb(p + Z * .26, V{.408, .408, .377}, i % 2 ? TEAL : DARKGOLD, 12, 6);
                cyl(p + Z * .651, .024, .339, BRASS, 7);
                if (i % 2)
                    ball(p + Z * .994, .047, AMBER, 8);
            }
            if (j < 2)
                for (int k = 0; k < 4; k++) {
                    slab(x, y + j * 1.55f - .673f, (k + .5f) * z / 4, .86, .021, .067,
                         (i - k) % 3 == 0 ? DIM : ENAMEL);
                }
        }
}
