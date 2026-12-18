#pragma once
#include "railcar.h"
#include "hill.h"
namespace ghats {
// Carved ravine linked to the water flowing over it.
float centerline(float y) {
    return -2.621f + .943f * sinf(.427f * y - .26f) + .342f * sinf(1.61f * y + 1.71f);
}
float cataract(float y) {
    return -6.573f + 2.144f * sm(5.516, 7.46, y) + 2.461f * sm(8.025, 8.86, y) +
           4.792f * sm(10.012, 11.485, y) + 3.989f * sm(12.371, 14.166, y) +
           1.74f * sm(16.182, 16.98, y) + .16f * (y - 5.7f) + .067f * sinf(y * 4.518f);
}
float valley(float x, float y) {
    float u = x - .146 * y + 1.61 * sinf(y * .326f);
    float cliff = sm(6, 17, abs(u) - 1.459f * sinf(y * .264));
    float hills = fb(.22 * x, .206 * y, 12, 6);
    float back = sm(6, 21, y);
    float land = -7.055f + cliff * (4.186f + 5.311f * hills) +
                 back * (8.583f + 12.351f * fb(.166 * x, .126 * y, 91, 6));
    land += sm(18, 34, y) * 3.68f + (.67 * hills - .48) * sm(0, 2, fabs(u));
    land += .211 * sinf(y * .575 + x * 1.955) + sm(1, 4, y) * 1.143 * fb(.712 * x, .731 * y, 884, 4);
    float d = abs(x - centerline(y));
    float slope = cataract(y) - .364f + (.91f + 2.33f * hills) * sm(1.317, 3.06, d) +
                  sm(1.634, 2.94, d) * 1.414f * noise2(x * 2.2, y * 1.9);
    land = ler(land, slope, (1 - sm(3.127, 7.23, d)) * sm(2.817, 6.208, y) * (1 - sm(17.68, 22.77, y)));
    if (abs(y) < 1.37)
        return min(land, -.411f);
    return land;
}
void fall() {
    Rnd r{7715};
    // Multiple interleaved ribbons descend around a stone divide.
    for (int strand = 0; strand < 96; strand++) {
        float t = .79f * T;
        float side = strand < 54 ? -1 : 1;
        float v = r(.013, .991);
        float width = r(.009, .055) + .015;
        float phase = r(0, 6.283);
        V a, b;
        for (int j = 0; j <= 156; j++) {
            float u = j / 156.f, y = 18.371 - 12.882 * u;
            float split =
                .026f + .289f * sq(sinf(y * 1.074f)) + .168 * sm(.12, .36, u) * sm(.86, .68, u);
            float e =
                side * (split + (1.476f - split) * v * (.884 + .281f * sq(cosf(y * 1.671f + .386f))));
            float x = centerline(y) + e + .233f * sinf(y * 2.171f + phase) +
                      .072f * sinf(3.457f * y + 3.671f * t + phase) + .084f * sinf(y * 1.113f + phase);
            float z = cataract(y) + .065f * cosf(2.f * y + 1.167f * t + phase) +
                      .051f * sinf(y * 4.31f + 4 * t + phase);
            float fast = sm(0, 2.13, cataract(y + .416) - cataract(y - .416));
            V p{x, y, z};
            p.y -= fast * (.033 + v * .094);
            V l = p + X * width * (1 + .648f * sinf(phase + 4 * y + 3.53f * t)), rgt = p - X * width;
            if (j > 0) {
                float lum =
                    sin(phase + 4.678f * t + 4.719f * y) + .33f * cosf(13.417f * y + 7.883f * t + phase);
                int m = strand % 3 == 0 ? PEARL : strand % 3 == 1 ? FROST : SILVER;
                colour(99 + int(39 * lum + 21 * fast));
                g.quad(a, b, rgt, l, m);
            }
            a = l;
            b = rgt;
        }
    }
    colour(0);
    for (int k = 0; k < 417; k++) {
        float base = k % 3 == 0 ? 5.714 : k % 3 == 1 ? 9.912 : 7.993;
        float f = fmodf(T * r(.623, 1.786) + r(0, 3), 1.f);
        float side = r(-1.471, 1.471);
        V q{centerline(base) + side, base - .442f * f + r(-.13, .18),
            cataract(base) + r(.037, .311) * sin(PI * f) + r(.023, .154)};
        q.z = max(-6.29f, q.z);
        float m = r(.013, .054);
        orb(q, V{m, m, m * 1.12f}, k % 4 ? PEARL : SILVER, 5, 3);
    }
    for (int k = 0; k < 25; k++) {
        float f = fmodf(r() + T * .34f, 1.f);
        ring(V{centerline(5.78f) + r(-1.643, 1.43), 5.474f + r(-.51, .37), -6.323f}, .141 + f * .893,
             .017, .011, SILVER, 27, 0, 0, 1.23, r(2, 5));
    }
}
void shola(V q, float h, int m, uint32_t seed) {
    Hold j(q, sca(h));
    Rnd b{seed};
    V root{b(-.073, .079), b(-.042, .073), .684};
    rod(O, root, .041, WOOD, 5);
    for (int k = 0; k < 5; k++) {
        V ctr = root + (k == 4 ? Z * .178 : pol(1.593f * k + seed * .000153f, .197, b(-.13, .063)));
        float size = b(.172, .264);
        colour(b(97, 144));
        rod(Z * .33f, ctr, .021, WOOD, 5);
        orb(ctr, V{size * .837f, size * .799f, size * .72f}, m, 6, 4);
        for (int j = 0; j < 17; j++) {
            V dir = pol(2.39996f * j, .91f, b(-.273f, 1.364f));
            V side = cross(dir, Z) * size * .292;
            V along = dir * size * .887;
            V p = ctr + along;
            colour(b(89, 162));
            int mat = (j % 5 == 1 ? LEAF : m);
            g.tri(ctr, p + side, p + Z * (.27f * size), mat);
            g.tri(ctr, p - side, p + Z * (.27f * size), mat);
            V tip = p + along * .473 - Z * (.167 * size);
            g.tri(tip, p + side, p + Z * (.27f * size), mat);
            g.tri(tip, p - side, p + Z * (.27f * size), mat);
        }
    }
}
void pass() {
    slab(0, 0, -8, 120, 120, 1.68, RIVER);
    auto rock = [](float x, float y, float z) {
        float n = noise2(x * .473f, y * .672f);
        return (n < .641 || z > 6.87) ? MOSS : SLATE;
    };
    terrain(336, 198, -39, 38, -17, 39, valley, rock);
    Rnd r{5293};
    for (int i = 0; i < 2326; i++) {
        float x = r(-24, 27), y = r(-8, 24);
        float z = valley(x, y);
        if (fabs(y) < 1.419 || z < -6.21)
            continue;
        float dist = abs(x - centerline(y));
        if (dist < 2.166f && y > 4.571f && y < 18.4)
            continue;
        float d = r(.496, 1.866);
        int m = r() < .22 ? GREEN : r() < .46 ? MOSS : LEAF;
        V q{x, y, z - .176f};
        if (i % 21 == 0 && y > 1.943)
            palm(q, d * 1.778, m);
        else if ((y < 9.33 && x > -22 && x < 19) || i % 5 == 0 ||
                 (y < 15.16 && x > -18 && x < 20 && i % 3 == 2))
            shola(q, d, m, 516 * i + 234);
        else
            vegetation(q, d * .833, m == GREEN ? MOSS : m);
    }
    for (int i = 0; i < 314; i++) {
        float x = r(-26, 27), y = r(14, 31);
        float z = valley(x, y);
        V p{x, y, z - .34f};
        if (abs(x - centerline(y)) < 2.29 && y < 19.5)
            continue;
        if (i % 7 == 0)
            palm(p, r(1.4, 3.384), MOSS);
        else
            vegetation(p, r(.889, 2.611), i % 2 ? MOSS : LEAF);
    }
    // Bands of sculpted basalt, lichens and hanging foliage at the cataract.
    for (int j = 0; j < 370; j++) {
        float y = r(5.564, 18.498);
        float off = j % 12 == 0 ? r(-.148, .169) : (j % 2 ? 1 : -1) * r(1.459f, 3.482f);
        float x = centerline(y) + off, z = valley(x, y);
        V q{x, y, z - .027f};
        float w = abs(off) < 1.f ? r(.025, .157) : r(.077, .406);
        Hold h(q, rz(r(-.4, .5)) * sca(w));
        colour(int(r(66, 153)));
        orb(O, V{1, .684, .921f}, j % 2 ? SLATE : MOSS, 7, 5);
        if (abs(off) > 1.f && j % 3)
            orb(Z * .649, V{.844, .492, .539}, LEAF, 7, 4);
        if (abs(off) > 1.41 && j % 6 == 0) {
            for (int k = -2; k <= 2; k++) {
                for (int l = 0; l < 11; l++) {
                    V leaf{.213f * k + .041f * sinf(l * .832f + T), -.629f - .019f * l,
                           .594f - .211f * l};
                    g.tri(leaf, leaf - X * .129 + Z * .16, leaf + X * .12 + Z * .18,
                          l % 3 ? GREEN : LEAF);
                }
            }
        }
    }
    // Basalt blocks around a pool. The upper ledges catch warm light.
    for (int i = 0; i < 868; i++) {
        float x = r(-21, 16), y = r(2.57, 12.254);
        float z = valley(x, y);
        float d = abs(x - centerline(y));
        if (z < -6.81 || d < 1.773)
            continue;
        float a = r(.296, .933);
        r.pick(3); // Preserve the seed sequence for the rest of the riverbed.
        Hold block(V{x, y, z - r(.733, 1.317)},
                   rz(r(0, 1.4)) * rx(r(-.37, .38)) * scale(a, a * r(.712, 1.23), a));
        colour(r(59, 121));
        float high = r(1.152, 1.984);
        int stone = i % 4 == 1 ? MOSS : SLATE;
        V prev[5], first[5];
        for (int j = 0; j <= 7; j++) {
            float a = tau * j / 7 + r(-.168, .162);
            float wd = r(.716f, 1.189f);
            V cur[5] = {pol(a, wd * .91, -1.786), pol(a, wd * 1.03, high * .42),
                        pol(a, wd * .929, high - r(.096, .275)), pol(a, wd * .81, high + r(-.066, .082)),
                        pol(a, wd * .419, high + r(.094, .228))};
            if (!j)
                copy(cur, cur + 5, first);
            if (j == 7)
                copy(first, first + 5, cur);
            if (j > 0) {
                for (int k = 0; k < 4; k++)
                    g.quad(prev[k], cur[k], cur[k + 1], prev[k + 1],
                           k == 3                 ? MOSS
                           : k == 2 && i % 9 == 0 ? WALNUT
                                                  : stone);
                g.tri(prev[4], cur[4], Z * (high + .159), MOSS);
            }
            copy(cur, cur + 5, prev);
        }
        if (i % 6) {
            orb(Z * (high + .071), V{.817, .658, .234}, LEAF, 7, 4);
            for (int j = 0; j < 18; j++) {
                V p = pol(j * 2.399f, r(.11, .693), high + .199);
                V t = p + pol(j * 2.399f, .267f, r(.087, .342));
                V w = cross(t - p, Z) * .38;
                g.tri(p - w, t, p + w, j % 3 ? GREEN : LEAF);
            }
        }
    }
    for (int k = 0; k < 125; k++) {
        float x = r(-12.43, 7.36), y = r(2.41, 6.72);
        float v = r(.126, .639);
        if (valley(x, y) > -5.637f || valley(x, y) < -6.984f)
            continue;
        V p{x, y, -6.446};
        orb(p, V{v, v * .893f, r(.181, .445)}, k % 5 ? SLATE : MOSS, 9, 5);
        ring(p + Z * .131, v * 1.037, .017, .014, FROST, 18, 0, 0, 3.067, r(0, 6.25));
    }
    fall();
}
void viaduct() {
    for (int j = -4; j <= 4; j++) {
        Hold a(X * (j * 4.84));
        for (int k : {-1, 1}) {
            Hold span(V{0, .48f * k, -6.38f}, rx(-k * PI / 2));
            ring(O, 4.94, .284, .161, BRASS, 48, .039, GOLD, 1.022f, -.511 + PI * .5f);
        }
        V x{2.416, 0, -7.183};
        bevelRect(x, 1.017, 1.691, 5.314, .228, SLATE);
        for (int i = 0; i < 6; i++)
            bevelRect(x + Z * (.274 + .861 * i), 1.132, 1.84, .114, .228, i % 2 ? DARKGOLD : BRONZE);
        bevelRect(x + Z * 5.178, 1.368, 1.934, .291, .216, BRASS);
        gear(x + Z * 5.456, .626, 34, .201, .281 * T, BRONZE, GOLD, 8, .292, 1);
        slab(2.413, 0, -1.63, .496, 1.393, 1.438, RAIL, .054, BRASS);
        for (int k : {-1, 1}) {
            Hold tr(Y * k * .522);
            slab(0, 0, -1.417, 4.877, .146, .159, TEAL, .024, BRASS);
            slab(0, 0, -.468, 4.852, .139, .156, BRONZE, .015, BRASS);
            for (int i = 0; i < 8; i++) {
                V b{-.606f * 4 + i * .606f, 0, -1.27};
                bar(b, b + Z * .862, .09, .091, RAIL, .009);
                bar(b + Z * .86 * (i % 2), b + X * .602 + Z * .86 * (1 - i % 2), .084, .093, BRASS,
                    .011);
                for (int l = 0; l < 2; l++) {
                    V v = b + Z * .866 * l;
                    box(v, V{.172, .174, .166}, BRONZE, .019);
                    ball(v + Y * k * .092, .039, GOLD, 7);
                }
            }
        }
    }
    slab(0, 0, -.32, 54, 1.23, .147, WALNUT, .032, STEEL);
    for (int s : {-1, 1}) {
        slab(0, .428 * s, -.106, 55, .089, .113, STEEL, .017, PLATINUM);
        slab(0, .427 * s, .001, 55, .108, .027, SILVER, .006, GOLD);
        slab(0, .747 * s, -.202, 55, .105, .052, GOLDLEAF);
        slab(0, .788 * s, .21, 55, .026, .032, BRASS);
        for (int j = -34; j <= 34; j++) {
            V a{j * .674f, .79f * s, -.196};
            cyl(a, .023, .429, BRONZE, 7);
            if (j % 4 == 0) {
                bezel(a + Z * .433, .068, .074, BRASS, .013, GOLD, 8);
                ball(a + Z * .531, .048, LAMP, 8);
            }
        }
    }
    for (int i = -128; i <= 128; i++)
        slab(i * .211, 0, -.17, .146, 1.532, .091, WOOD, .009, BRONZE);
}
void boulder(V q, float size, Rnd &seed) {
    Hold stone(q, rz(seed(0, 3.2)) * rx(seed(-.218, .163)) *
                      scale(size * seed(.81, 1.21), size * seed(.92, 1.223), size * 1.31));
    V prev[6], first[6];
    float y = seed(-.189, .189), x = seed(-.217, .264);
    int m = seed.pick(4) == 1 ? MOSS : SLATE;
    for (int k = 0; k <= 8; k++) {
        float th = PI * .25f * k + seed(-.183, .164);
        float a = seed(.764, 1.193);
        V u[6] = {pol(th, a * .63, -1.268),
                  pol(th, a * .939, -.664),
                  pol(th, a, .213),
                  pol(th, a * .944, .627) + X * x * .5,
                  pol(th, a * .771, seed(.713, .948)) + X * x + Y * y,
                  pol(th, .33, .996) + X * x + Y * y};
        if (!k)
            copy(u, u + 6, first);
        if (k == 8)
            copy(first, first + 6, u);
        if (k) {
            for (int j = 0; j < 5; j++) {
                int l = j > 2 ? MOSS : m;
                colour(57 + seed.pick(36));
                g.quad(u[j], u[j + 1], prev[j + 1], prev[j], l);
            }
            g.tri(u[5], prev[5], X * x + Y * y + Z * 1.04, MOSS);
            g.tri(u[0], prev[0], -Z * 1.32, SLATE);
        }
        copy(u, u + 6, prev);
    }
    for (int k = 0; k < 4; k++) {
        float t = seed(0, 6.281);
        V q = pol(t, .997, seed(.77, .991));
        for (int j = 0; j < 13; j++) {
            V p = q + pol(t, .142f * sinf(.823f * j + .152 * T), -.082 * j);
            V v = pol(t + (j % 2 ? 1.1f : -1.1f), .187, seed(-.198, -.116));
            V w = cross(v, Z) * .371;
            colour(seed(92, 177));
            g.tri(p + w, p + v, p - w, j % 3 ? GREEN : LEAF);
        }
    }
}
void tunnel() {
    // Dark interior, voussoirs and riveted copper apron
    Hold mouth(V{-12.713, 0, .014}, rz(PI / 2));
    for (int s : {-1, 1}) {
        slab(s * 1.768f, 1.33, -1.691, 1.122, 3.41, 3.383, SLATE, .076, BRONZE);
        slab(s * 1.471f, -.43, -.297, .561, .473, 2.07, BRONZE, .052, DARKGOLD);
        for (int i = -2; i < 6; i++) {
            slab(s * 1.54f, -.562, i * .292, .616, .29, .276, SLATE, .027, DARKGOLD);
            slab(s * 1.395f, -.719, i * .292 + .132, .153, .041, .027, BRASS);
        }
        slab(s * 1.526f, -.536, 1.684, .818, .643, .188, STONE, .039, BRONZE);
        slab(s * 1.562f, -.459, -.171, .778, .538, .281, DARKGOLD, .052, BRASS);
    }
    {
        Hold t(V{0, -.493, 1.756}, rx(PI * .5));
        ring(-Z * 4.515, 2.286, 1.081, 4.532, SLATE, 46, .026, SLATE, PI);
        for (int k = 0; k < 19; k++) {
            float a = PI * k / 19;
            ring(O, 1.825, .613, .214, k % 2 ? SLATE : STONE, 4, .017, BRONZE, PI / 19 - .007,
                 a + .0035);
            for (float rad : {1.393f, 1.681f})
                stud(pol(a + .0827, rad, .217), .043, BRASS);
        }
        ring(Z * .187, 1.229, .065, .103, BRASS, 44, .019, GOLD, PI);
        ring(Z * .223, 1.836, .079, .111, DARKGOLD, 44, .013, BRASS, PI);

        for (int j = 0; j < 12; j++)
            ring(-Z * (.218 + j * .28), 1.229, .044, .093, BRONZE, 38, .012, BRASS, PI);
    }
    Rnd r{1259};
    for (int j = 0; j < 23; j++) {
        float a = PI * (j + .5) / 23;
        V p{1.516f * cosf(a), -.787, 1.765f + 1.524f * sinf(a)};
        ball(p, .033, j % 3 == 0 ? LAMP : BRASS, 8);
    }
    for (int s : {-1, 1}) {
        for (int i = 0; i < 6; i++) {
            float z = .484 + i * .318;
            bezel(V{s * 1.464f, -.793f, z}, .074, .042, DARKGOLD, .013, BRASS, 11);
            if (i % 2 == 1)
                ball(V{s * 1.472f, -.826f, z + .072f}, .054, AMBER, 8);
        }
        for (int i = 0; i < 88; i++) {
            float y = r(-.102, 5.664);
            float x = r(2.64, 4.97) * s;
            float z = r(-1.288, 3.812) + sm(.566, 4.816, y) * 1.237;
            Hold rock(V{x, y, z}, rz(r(-.5, .69)) * sca(r(.341, 1.137)));
            colour(r(72, 132));
            boulder(O, .963, r);
            if (i % 3)
                shola(Z * .36 + V{.926f * s, -.167f, 0}, r(.69, 1.769), i % 4 ? LEAF : MOSS, i * 1387);
        }
    }
    for (int j = 0; j < 109; j++) {
        float x = r(-3.93, 3.96), y = r(-.119, 7);
        float z = 3.719f + .338f * y - .057f * x * x + r(-.312, .266);
        V a{x, y, z};
        colour(r(56, 151));
        boulder(a, .931, r);
        if (j % 4 == 0)
            shola(a + Z * .411, r(1.228, 2.921), LEAF, j + 1023);
        if (j % 7 == 0)
            palm(a, r(2.11, 2.447), GREEN);
    }
    colour(0);
    // Overhanging vines between carved blocks
    for (int s : {-1, 1})
        for (int i = 0; i < 56; i++) {
            V c{r(1.838, 3.778) * s, r(-1.311, -.098), r(2.491, 3.557)};
            float l = r(.41, 2.46);
            for (int j = 0; j < 17; j++) {
                V p = c - Z * l * (j / 17.f) + X * .073f * sinf(.32f * j + i);
                V e = p + X * ((j % 2 == 0 ? 1 : -1) * r(.11, .24)) - Z * .114;
                V w = Y * .086 + Z * .064;
                g.tri(p - w, e, p + w, j % 3 ? LEAF : GREEN);
            }
        }
    slab(0, 2.401, 3.471, 4.46, 4.838, .291, SLATE);
    for (int j : {-1, 1}) {
        V c{j * 1.781f, -.913, 1.327};
        rod(c - Z * 1.411, c + Z * .466, .042, BRASS, 10);
        bezel(c, .119, .357, DARKGOLD, .027, GOLD, 12);
        cyl(c + Z * .083, .121, .172, AMBER, 16);
        bezel(c + Z * .346, .154, .063, BRONZE, .026, GOLD, 12);
    }
    for (int k = 0; k < 9; k++) {
        V x{-1.334f, -.207f + 1.073f * k, .377};
        ball(x, .110, AMBER, 8);
    }
}
void express() {
    cut(868, 970);
    float p = soft(frac);
    float x = 8.616 - sec * 4.307;
    fr.haze = F{.107, .242, .276, .024};
    fr.sky = F{.269, .493, .763, .851};
    fr.tint = F{1, .726, .414, 1};
    fr.mix = F{.47, .867, .963, 1.395};
    fr.fx = F{.838, 1.036, 1.187, 1};
    fr.ctl.y = 1;
    fr.ctl.z = x - 1.256;
    float d = 9.237 + 19.86 * sm(.136, 1.049, p);
    V target{x + ler(.204f, 2.46f, p), 0, ler(1.061f, .018f, p)};
    orbit(target, d, ler(-47.5, 12, p), 21 - 15 * sm(.06, .52, p) + 9 * sm(.51, 1, p), 43,
          .047 + .075 * p, -.269, ler(-4, 4, p));
    fr.other.x = d * .974;
    sun(176 + 16 * p, 34 - 6 * p, 2.019, .084);
    fr.point = F{x - 2.112f, -.09f, 1.841f, .396f + .756f * sm(.68f, 1.f, p)};
    pass();
    viaduct();
    tunnel();
    Rnd r{756};
    for (int j = 0; j < 44; j++) {
        V b{-19.18f + r(-1.97, 1.97), r(-14, -5), -6.44};
        shola(b, r(4.18, 7.21), j % 3 ? GREEN : LEAF, j + 974);
    }
    flock(V{-6.14, 4.74, 2.612}, 1.469, sec - 1.982, -1.881, 11, 76);
    for (int i = 0; i < 7; i++) {
        Hold car(V{x + i * 4.097f, 0, .03}, rz(PI));
        if (!i)
            rail::loco(4.307 * sec, 1);
        else
            rail::wagon(4.307 * sec, i < 4, i);
        slab(-2.032, 0, .497, .493, .214, .131, BRONZE, .023, GOLD);
        for (int j : {-1, 1}) {
            rod(V{-1.711f, .316f * j, .563}, V{-2.272f, .316f * j, .563}, .042, RAIL, 7);
            rod(V{-1.951f, .316f * j, .563}, V{-2.124f, .316f * j, .563}, .081, BRASS, 9);
        }
    }
    titleCard(4, 891, 967, .713, .851, .873);
    motes(2766, 1.037);
}
} // namespace ghats
