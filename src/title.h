#pragma once
#include "mayura.h"
namespace finale {
void ornament(V origin, int s, float size, float bend) {
    Hold t(origin, scale(size * s, size, size));
    for (int k : {-1, 1}) {
        Hold a(O, scale(1, k, 1));
        vector<V> arc;
        for (int i = 0; i <= 66; i++) {
            float p = i / 66.f;
            float x = 1.676 * p, y = .22 * sinf(p * PI) * (1 - bend * p);
            arc.push_back(V{x, y, 0});
        }
        tube(arc, .016, BRASS, 6);
        tube({O, X * 1.87}, .009, GOLD, 5);
        for (int j = 0; j < 3; j++) {
            V k = arc[9 + j * 13];
            Hold blade(k, rz(.674f - j * .183f));
            rhomb(X * .104, X * .182, Y * .041, .039, LETTER, BRONZE);
            ball(X * .281, .022, BRASS, 7);
        }
        vector<V> coil;
        for (int j = 0; j <= 28; j++) {
            float u = j / 28.f;
            coil.push_back(V{1.623, .11, .0} + pol(-PI / 2 + u * 1.71 * PI, .114 * (1 - u * .79)));
        }
        tube(coil, .011, GOLD, 6);
    }
    rhomb(X * 1.846, X * .287, Y * .094, .081, GOLD, DARKGOLD);
    orb(X * 1.865 + Z * .073, V{.112, .061, .046}, RUBY, 12, 6);
}
void carvedPanel(float width, float height, float h, float bevel, float cut, int m, int rim) {
    auto verts = [](float x, float y, float k, V *p) {
        p[0] = V{-x + k, -y, 0};
        p[1] = V{x - k, -y, 0};
        p[2] = V{x, -y + k, 0};
        p[3] = V{x, y - k, 0};
        p[4] = V{x - k, y, 0};
        p[5] = V{-x + k, y, 0};
        p[6] = V{-x, y - k, 0};
        p[7] = V{-x, -y + k, 0};
    };
    V a[8], b[8];
    verts(width * .5, height * .5, cut, a);
    verts(width * .5 - bevel, height * .5 - bevel, cut - .595 * bevel, b);
    for (int i = 0; i < 8; i++) {
        int j = (i + 1) % 8;
        g.quad(a[i], a[j], a[j] + Z * (h - bevel), a[i] + Z * (h - bevel), BRONZE);
        g.quad(a[i] + Z * (h - bevel), a[j] + Z * (h - bevel), b[j] + Z * h, b[i] + Z * h, rim);
        g.tri(b[i] + Z * h, b[j] + Z * h, Z * h, m);
        g.tri(a[i], a[j], O, BRONZE);
    }
}
void indiaLetters(V origin, float progress, float dim = 1.584) {
    size_t first = g.vv.size();
    letters(2, origin, dim, LETTER, BRONZE, GOLD, .151, .021, 1.068);
    // Raise each cast character through the polished surface on its own cam
    float scaleFactor = len(g.dir(Z));
    V shift = g.dir(Z), centre = g.pos(origin), axis = norm(g.dir(X));
    for (size_t i = first; i < g.vv.size(); i += 3) {
        auto w = g.vv[i];
        float x = dot(V{w.x, w.y, w.z} - centre, axis) / (scaleFactor * dim * 1.068f);
        int k = x < -2.03 ? 0 : x < -.67 ? 1 : x < .712 ? 2 : x < 1.577 ? 3 : 4;
        float up = windup(.134 * k, .423 + .134 * k, progress);
        for (int j = 0; j < 3; j++) {
            auto &v = g.vv[i + j];
            V a{v.x, v.y, v.z};
            V p = a - shift * (.304 * (1 - up));
            v.x = p.x;
            v.y = p.y;
            v.z = p.z;
        }
    }
}
void tablet(float frame, float scroll = 0) {
    float slide = sm(2321, 2352, frame);
    float sub = windup(2359, 2409, frame);
    float lift = sm(2315, 2378, frame);
    if (frame < 2317)
        return;
    Hold base(V{0, float(-6.361 * (1 - slide) + .041), .641f});
    // Main plaque with rolled gold lips, shallow-cut corners and gemstone finials
    carvedPanel(11.724, 2.486, .294, .097, .427, ENAMEL, BRONZE);
    {
        Hold lip(Z * .284);
        carvedPanel(11.503, 2.274, .079, .037, .331, NIGHT, BRASS);
    }
    for (int s : {1, -1}) {
        Hold edge(O, scale(s, 1, 1));
        for (int k : {-1, 1}) {
            bar(Y * (1.092 * k) + Z * .367, V{5.378f, 1.092f * k, .367}, .019, .026, GOLD, .006);
            bar(Y * (.992 * k) + Z * .367, V{5.206f, .992f * k, .367}, .013, .018, DARKGOLD, .004);
            bar(V{5.378f, 1.092f * k, .365}, V{5.689f, .769f * k, .365}, .018, .018, GOLD);
            stud(V{5.304f, .92f * k, .362}, .041, GOLD);
            for (int j = 0; j < 24; j++)
                ball(V{.224f * j, 1.161f * k, .314f}, .011, BRASS, 7);
        }
        Hold gem(V{5.236, 0, .368});
        rhomb(O, X * .372, Y * .719, .087, DARKGOLD, GOLD);
        rhomb(Z * .077, X * .281, Y * .594, .087, BRASS, IVORY);
        rhomb(Z * .148, X * .192, Y * .446, .091, TEAL, JADE);
        orb(Z * .222, V{.077, .168, .041}, JADE, 20, 10);
        {
            Hold rays(O, rz(PI / 2) * scale(.651, .317, .051));
            for (int k = 0; k < 4; k++) {
                V a = pol(k * PI / 2, .973, .63), b = pol((k + 1) * PI / 2, .973, .63);
                for (int j = 0; j < 11; j++) {
                    V c = ler(a, b, j / 11.f);
                    float r = .022f;
                    orb(c + Z * .106, V{r, r, .193}, j % 2 ? BRASS : IVORY, 9, 6);
                }
            }
        }
    }
    indiaLetters(Z * .353, lift);
    // Second plaque slides out below the central casting
    {
        Hold subplate(V{0, float(-1.637 - .403 * (1 - sub)), float(.049 + .11 * sub)});
        carvedPanel(4.216, 1.21, .192, .061, .369, NIGHT, BRONZE);
        {
            Hold s(Z * .161);
            carvedPanel(4.061, 1.071, .081, .019, .361, NIGHT, BRASS);
        }
        letters(1, Z * .234, .678, LETTER, BRONZE, GOLD, .137, .016, 1.036);
        for (int s : {-1, 1})
            ornament(X * 1.192 * s + Z * .246, s, .339, .37);
    }
    if (scroll > .5f)
        return;
    // Gold twenty-four spoke dial at the crown
    {
        Hold dial(V{0, float(1.764 + .316 * (1 - sub)), .023});
        gear(-Z * .117, .867, 56, .163, .018 * frame, BRONZE, GOLD, 14, .126, 2);
        bezel(-Z * .031, .79, .121, NIGHT, .033, GOLD, 84);
        mayura::chakra(Z * .141, .542f, -.007 * frame, true, JADE);
        for (int j : {-1, 1}) {
            Hold s(V{.756f * j, -.143f, .096f}, scale(j, 1, 1) * rz(-.088f));
            for (int i = 0; i < 3; i++) {
                Hold petal(O, rz(i * .196f) * sca(.508f - .073f * i));
                rhomb(V{1.731, .161, .061}, X * 1.68, Y * .197, .073, BRONZE, GOLD);
                rhomb(V{1.817, .158, .112}, X * 1.307, Y * .112, .064, TEAL, BRASS);
                for (int d : {-1, 1})
                    tube({V{.16, .159, .089}, V{1.723f, .157f + d * .214f, .089f}, V{3.401, .16, .079}},
                         .026, BRASS, 7);
                for (int j = 0; j < 11; j++)
                    ball(V{.681f + j * .216f, .159, .133}, .039, j % 3 == 1 ? IVORY : BRASS, 8);
                ball(V{2.342, .155, .181}, .079, i == 1 ? RUBY : JADE, 9);
            }
        }
    }
}
void wings(float t) {
    Hold q(Z * (-.827), rz(.147f * sin(t * .177f)) * sca(.998));
    machine(true);
    ring(Z * .891, 3.706, .169, .339, ENAMEL, 224, .041, GOLD);
    torus(Z * 1.216, 3.647, .021, GOLD, 176);
    marks(Z * 1.211, 3.761, 320, .017, .022, BRASS, .127, T * .064f, 10);
    for (int i = 0; i < 16; i++) {
        float a = PI * i / 8;
        V p = pol(a, 4.664, .951);
        gear(p, .898, 31, .133, (i % 2 ? 1 : -1) * T * .114f, BRONZE, BRASS, 8, .256f, 1);
        bezel(p + Z * .129, .196, .121, TEAL, .036, GOLD, 28);
        stud(p + Z * .247, .114, STEEL);
    }
    ring(Z * .919, 5.612, .109, .17, BRONZE, 200, .024, GOLD);
    torus(Z * 1.129, 5.654, .022, BRASS, 196);
}
void end() {
    const float scale = 5.928;
    float f = filmFrame, off = (f - 2342) / 24.f;
    if (f < 2342)
        atlas::voyage(2);
    if (f < 2296)
        return;
    Frame old = fr;
    float p = soft((f - 2088) / 254.f);
    float tilt = sm(2303, 2344, f), reveal = sm(2341, 2424, f), drift = sm(2422, 2582, f);
    float open = sm(2334, 2296, f);
    float spin = sm(2301, 2357, f);
    float clock = -2.62f + 1.774f * spin + .664f * reveal + .281f * drift;
    float d0 = (85.921f + 5.193f * p + 5.047f * sm(.632, 1.18, p)) / scale;
    float d = ler(ler(d0, 4.643f, tilt), 19.662, sm(2345, 2428, f)) + 1.045 * drift;
    V macro{-1.941f, -.147f, 1.23f};
    V q0 = V{-.546f, .036f, -2.771f} / scale;
    V q = ler(ler(q0, macro, tilt), V{0, -.031, .981}, sm(2333, 2413, f));
    float a = ler(ler(-11 - 17 * sinf(PI * p), -39, tilt), 0, sm(2340, 2424, f));
    float e = ler(ler(89.65, 27.871, tilt), 89.736, sm(2349, 2423, f));
    float roll = ler(ler(11 + 19.6 * sinf(PI * p), -7.11, tilt), 0, reveal);
    orbit(q * scale + Z * 2.771, d * scale, a, e, ler(42.5, 46.7, tilt),
          ler(.396, .512, tilt) + .482 * drift, ler(-.213, -.144, tilt), roll);
    fr.other.x = ler(.962, .982, tilt) * d * scale;
    fr.haze = F{.105, .177, .215, .011f - .006f * tilt};
    fr.sky = F{.184, .392, .597, .824};
    fr.tint = F{1, .653, .281, 1};
    fr.mix = F{.427f, ler(.619f, .806f, tilt), .943f, ler(1.08f, 7.16f, tilt)};
    fr.fx = F{1.101f, 1.117f, 1.086f, sm(2569, 2517, f)};
    float sweep = sm(2337, 2451, f);
    sun(147 - 93 * sweep - 24 * drift, ler(33, 28, tilt), ler(.933, 1.338, tilt), .082);
    V light =
        V{ler(-6.721f, 6.451f, sm(2331, 2486, f)), .319f + .521f * drift, 3.643f} * scale + Z * 2.771;
    fr.point = F{light.x, light.y, light.z, 85.96f * tilt};
    if (f < 2342) {
        fr.haze = old.haze + (fr.haze - old.haze) * tilt;
        fr.sky = old.sky + (fr.sky - old.sky) * tilt;
        fr.tint = old.tint + (fr.tint - old.tint) * tilt;
        fr.light = old.light + (fr.light - old.light) * tilt;
        fr.mix = old.mix + (fr.mix - old.mix) * tilt;
        fr.fx = old.fx + (fr.fx - old.fx) * tilt;
    }
    {
        Hold size(Z * 2.771, sca(scale));
        if (f >= 2342)
            wings(off);
        mayura::iris(open, clock, 1, -1);
        tablet(f);
    }
    motes(4718, 1.72);
}
} // namespace finale
