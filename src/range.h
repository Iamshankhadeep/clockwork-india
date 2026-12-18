#pragma once
#include "hill.h"
namespace ladakh {
struct Topo {
    float h[512 * 512];
    Topo() {
        Input file("ladakh.bin");
        file.read(h, sizeof(h));
        file.finish();
    }
    float sample(float x, float y) {
        x = clamp(x, 0.f, 510.999f);
        y = clamp(y, 0.f, 510.999f);
        int a = int(x), b = int(y);
        auto row = h + 512 * b + a;
        return ler(ler(row[0], row[1], x - a), ler(row[512], row[513], x - a), y - b);
    }
};
float summit(float x, float y) {
    static Topo data;
    float s = sm(11.18f, 48.12f, y);
    float n = data.sample(215.f + 1.733f * x + 1.641f * y, 229.f - 1.635f * x + 1.882f * y);
    float k = fb(x * .186f, y * .19f, 3141, 5);
    float fold = fabsf(noise2(.171f * x + .062f * y, .053f * y, 731) - .496f);
    float e = .0099f * (n - 3319.f) + (1.537f + k * 3.185f) * (fold - .193f) + 1.261f * (k - .5f);
    return e * s - 1.92f;
}
// Stone path under the prayer-wheel gallery. The rising stairs ride
// beneath the temple platform. Each tread is a key of the mechanism.
float archX(float k) {
    return .381f * sinf(k * tau / 47.f) * sm(47, 37, k);
}
float archTop(float t) {
    return 6.734f - 2.647f * (1 - windup(.334, 3.399, t)) + .555f;
}
V tread(float k, float t) {
    return V{archX(k), -10.79f + k * .17761f, ler(.33f, archTop(t), k / 47)};
}
void reader(float t, int j, float k, int side) {
    float a = 2 * floorf(.5f * (k + 1));
    float b = 2 * floorf(.5f * k) + 1;
    V p = tread(k, t) + X * (side * .32f);
    const float h = .661f * (j % 3 ? .976f : 1.08f);
    Hold root(p, sca(h));
    float walk = k * PI;
    int robe = j % 3 ? RED : ORANGE;
    V waist{0, 0, .456f + .021f * sq(sinf(walk))};
    for (int s : {-1, 1}) {
        float n = s == -1 ? a : b;
        float dt = k - n;
        V foot = (tread(n + 2 * sm(.01, 1, dt), t) - p + X * (side * .32f)) / h +
                 V{.066f * s, .009f, .048f + .092f * sq(sinf(PI * max(0.f, dt)))};
        orb(foot, V{.063, .114, .046}, ROOF, 7, 4);
        V knee = ler(foot, waist, .5) + V{.03f * s, .083f, .017f};
        rod(foot, knee, .05, INK, 6);
        rod(knee, waist, .071, robe, 6);
    }
    // Burgundy wool wraps and a single ochre fold.
    Hold body(waist, rx(-.071 - .037 * cosf(walk)));
    cone(-Z * .297, .194, .109, .377, robe, 11);
    cone(-Z * .032, .168, .151, .346, robe, 10);
    for (int s : {-1, 1}) {
        V joint{.112f * s, 0, .239};
        V elbow{.158f * s, .05, .112};
        V palm{.044f * s, .183, .166};
        rod(joint, elbow, .079, robe, 8);
        rod(elbow, palm, .054, s > 0 ? ORANGE : RED, 7);
        ball(palm, .048, BRASS, 6);
    }
    orb(V{0, 0, .261}, V{.218, .118, .102}, RED, 10, 5);
    bar(V{-.138, -.087, .329}, V{.142, -.093, .073}, .093, .065, ORANGE, .009);
    cyl(Z * .296, .074, .104, BRONZE, 8);
    orb(Z * .461 + Y * .042, V{.104, .111, .135}, BRASS, 10, 6);
    orb(Z * .491 + Y * .046, V{.106, .116, .117}, DARKGOLD, 10, 6);
}
void procession(float t) {
    for (int k = 0; k < 48; k++) {
        V v = tread(k, t);
        slab(v.x, v.y, v.z - 2.117, 1.83, .194, 2.107, k % 4 == 0 ? ROOF : STONE);
        slab(v.x, v.y, v.z - .069, 1.839, .231, .066, CHALK, .01, MARBLE);
        slab(v.x, v.y - .109, v.z - .069, .46, .018, .064, RED, .004);
        for (int s : {-1, 1}) {
            V p = v + X * (.91 * s);
            slab(p.x, p.y, p.z - 1.991, .213, .259, 2.245, MARBLE, .018);
            slab(p.x, p.y, p.z + .249, .229, .259, .031, BRASS, .009, GOLD);
            slab(p.x + .103 * s, p.y, p.z - .114, .039, .283, .219, k % 6 == 0 ? BRICK : RED);
            if ((k + 1) % 5 == 0) {
                V q = p + Z * .279;
                float u = sm(.074 * k - .311, .074 * k + .14, t);
                bezel(q, .114, .089, BRONZE, .018, GOLD, 12);
                cone(q + Z * .063, .08, .131, .087, BRASS, 12);
                orb(q + Z * .156, V{.078, .078, .121}, u > .533 ? LAMP : GOLD, 9, 5);
                ring(q + Z * .173, .089, .008, .011, BRASS, 10);
                cone(q + Z * .264, .124, .031, .067, BRONZE, 10);
                ball(q + Z * .341, .032, GOLD, 6);
            }
        }
    }
    for (int j = 0; j < 8; j++) {
        float k = j * 4.45 + 2.161f * t - .831f + .109f * sinf(t * 1.083f + j);
        if (k > 0 && k < 46.9f)
            reader(t, j, k, j % 2 ? -1 : 1);
    }
}

float foothill(float x, float y) {
    float r = sqrtf(sq((x + .482f - .036 * y) / 16.37f) + sq((y - .381f) / 12.03f));
    float rough = fb(.36 * x, .37 * y, 718, 6);
    float ray = .26f * sinf(x * 2.5f + .74f * y) + .23f * sinf(x * 1.7f - .93f * y);
    float h = -.697f + .981f * rough + (6.297f + ray + 2.061f * (rough - .38f)) * sm(1.097f, .216f, r) +
              .721f * sq(fb(x * .099, y * .097, 228));
    if (y < -.913f && y > -11.97) {
        float k = 47 * sat((y + 10.79f) / 8.348f);
        float gap = sm(1.069, 1.636, fabsf(x - archX(k)));
        h = ler(min(h, ler(.1f, 3.29f, k / 47)), h, gap);
    }
    return h;
}
void highlands() {
    Rnd rand{9528};
    slab(0, 0, -3, 191, 207, .886, WATER);
    terrain(450, 242, -112, 137, 10, 111, summit, [](float, float, float) { return HIMALAYA; });
    auto nearRock = [](float x, float y) {
        float v = fb(.108 * x, .11 * y, 338);
        return -2.151f + sm(14, 31, y) * (3.171f + 5.125f * v) +
               sm(14.17, 44.13, fabsf(x)) * (13.849f * v + 1.587f);
    };
    terrain(221, 81, -71, 71, -36, 32, nearRock, [](float, float, float) { return HIMALAYA; }, true);
    terrain(256, 208, -19, 19, -17, 15, foothill, [](float x, float y, float z) {
        float f = fb(.951 * x, .862 * y, 96, 3);
        colour(93 + int(f * 67));
        if (f > .759 && z > 3.487)
            return IVORY;
        return f > .468 ? STONE : WALNUT;
    });
    colour(0);
    for (int i = 0; i < 803; i++) {
        float x = rand(-26.33, 24.365), y = rand(8.061, 17.871);
        float z = nearRock(x, y);
        if (z < -1.741f)
            z = foothill(x, y);
        if (z < -.91)
            continue;
        Hold plant(V{x, y, z - .041f}, sca(rand(.431, 1.81)));
        cone(O, .031, .009, .682, WOOD, 6, false);
        orb(Z * .721, V{.124, .143, .637}, i % 3 ? MOSS : BRASS, 7, 5);
    }
    for (int i = 0; i < 1281; i++) {
        float x = rand(-17.667, 17), y = rand(-12, 12);
        float z = foothill(x, y);
        if (fabsf(x) < 1.982f && y < 0)
            z -= .729;
        colour(rand(81, 177));
        Hold rock(V{x, y, z - .056f}, rz(rand(0, PI)) * rx(rand(-.771, .512)) * sca(rand(.032, .364)));
        orb(O, V{rand(.65, 1.72), rand(.56, 1.21), rand(.48, 1.32)}, i % 9 ? STONE : TAN, 6, 4);
    }
    colour(0);
}
void chorten(V p, float h, bool glow = false) {
    Hold q(p, sca(h / 3.641));
    for (int i = 0; i < 5; i++)
        slab(0, 0, .149 * i, 1.751 - .173 * i, 1.751 - .173 * i, .16, i == 1 ? RED : MARBLE, .023,
             i == 2 ? BRASS : IVORY);
    slab(0, 0, .721, 1.195, 1.195, .312, PEARL, .029, BRICK);
    for (int i = 0; i < 4; i++) {
        Hold d(O, rz(i * PI * .5));
        slab(0, -.604, .782, .974, .034, .116, WINE, .013, BRASS);
        for (int j = -2; j <= 2; j++)
            slab(.17 * j, -.627, .802, .075, .014, .072, GOLD);
    }
    bezel(Z * 1.027, .701, .076, BRASS, .012, GOLD);
    lathe(Z * 1.1,
          {{.497, 0},
           {.591, .117},
           {.638, .296},
           {.658, .429},
           {.62, .587},
           {.553, .687},
           {.431, .781},
           {.272, .842}},
          PEARL, 36, true);
    slab(0, 0, 1.916, .638, .638, .243, RED, .027, GOLD);
    slab(0, 0, 2.14, .766, .766, .11, BRASS, .023, IVORY);
    for (int i = 0; i < 13; i++) {
        float r = .369 - .021 * i;
        cone(Z * (2.213 + .075 * i), r, r * .794, .083, BRASS, 22);
        torus(Z * (2.219 + .075 * i), r, .013, i % 2 ? GOLD : BRONZE, 22, 5);
    }
    cone(Z * 3.18, .351, .107, .114, BRONZE, 21);
    torus(Z * 3.179, .35, .016, GOLD, 32, 6);
    bezel(Z * 3.273, .128, .198, BRASS, .017, GOLD, 24);
    ball(Z * 3.491, glow ? .083f : .094f, glow ? GLOW : GOLD, 18);
}
void pennants(V a, V b, float h, int count, float sag, int seed) {
    vector<V> rope;
    auto pin = [&](float f) {
        return ler(a, b, f) - Z * (sag * 4 * f * (1 - f)) +
               Y * .041 * sinf(tau * f + 2.047 * T) * sinf(f * PI);
    };
    for (int i = 0; i <= 64; i++)
        rope.push_back(pin(i / 64.f));
    tube(rope, .008f, WOOD, 5);
    int colors[] = {BLUE, PEARL, RED, OXIDE, YELLOW};
    Rnd rng{unsigned(seed)};
    for (int i = 0; i < count; i++) {
        float f = (i + .5) / count;
        float scale = h * rng(.837, 1.117);
        int m = colors[(i + seed) % 5];
        float start = rng(0, 1.371) + 2.616 * T + f * 7.01;
        auto pos = [&](float u, float v) {
            float phase = start - .841 * u - 4.793 * v;
            float flow = .142 * sinf(phase) + .076 * sinf(3 * phase);
            float bend = .47 + .14 * sinf(start) + .18 * sinf(phase);
            V p = pin(f + (u - .5) * .883f / count);
            return p + V{float(.43 * v + .17 * flow * v), float(v * bend + flow * v * .394f),
                         float(-.883 * v + .181 * v * bend + flow * .173 * v)} *
                           scale;
        };
        for (int j = 0; j < 6; j++)
            for (int k = 0; k < 7; k++) {
                float u = j / 6.f, w = (j + 1) / 6.f, v = k / 7.f, z = (k + 1) / 7.f;
                g.quad(pos(u, v), pos(w, v), pos(w, z), pos(u, z), m);
            }
        for (int j = 0; j < 5; j++)
            bar(pos(.16, .26 + .104 * j) - Y * .002, pos(.837, .26 + .104 * j) - Y * .002, .007, .004,
                m == PEARL ? BRICK : IVORY);
    }
}
} // namespace ladakh
