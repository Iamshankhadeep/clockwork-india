#pragma once
#include "craft.h"
#include "pink.h"
#include "railcar.h"
namespace atlas {
struct Series {
    float weight;
    vector<V> v;
};
struct Chart {
    vector<V> rock, lines, markers, normals;
    vector<Series> edge, rivers, tracks;
    Chart() {
        Input file("relief.bin");
        // The file stores packed XYZ triples. An in-memory simd_float3 has a fourth lane.
        auto arr = [&](auto &a) {
            a.resize(file.count(2000000));
            for (auto &x : a)
                file.read(&x, 12);
        };
        auto list = [&](auto &a) {
            a.resize(file.count(10000));
            for (auto &x : a) {
                file.read(&x.weight, 4);
                arr(x.v);
            }
        };
        arr(rock);
        arr(normals);
        list(edge);
        list(rivers);
        list(tracks);
        arr(lines);
        arr(markers);
        file.finish();
        if (rock.size() % 3 || rock.size() != normals.size() || lines.size() % 2 ||
            markers.size() != 11 || tracks.size() != 10)
            throw runtime_error("Invalid terrain topology. Run make assets.");
        for (auto &track : tracks)
            if (track.v.size() < 2)
                throw runtime_error("Missing route vertices. Run make assets.");
    }
};
Chart &map() {
    static Chart c;
    return c;
}
void compass(V p, float r, float a) {
    Hold t(p, rz(a) * sca(r));
    bezel(O, 1.083, .059, BRASS, .013, GOLD, 128);
    gear(Z * .04, 1.165, 92, .063, T * .095, BRONZE, GOLD, 16, .23, 1);
    bezel(Z * .114, 1.026, .058, ENAMEL, .021, GOLD, 144);
    ring(Z * .165, .957, .061, .042, BRASS, 116, .009, GOLD);
    ring(Z * .166, .719, .011, .015, GOLD, 96);
    marks(Z * .176, .923, 120, .009, .014, GOLD, .129);
    for (int j = 0; j < 4; j++) {
        float theta = -j * PI / 2;
        V u = rz(theta) * Y * .778;
        letters(9 + j, u + Z * .198, .135, IVORY, BRASS, GOLD);
    }
    {
        Hold q(Z * .178, rz(.4 + T * .14));
        star(O, .711, .214, 16, IVORY, DARKGOLD);
    }
    {
        Hold q(Z * .216, rz(.78f + .299f * sinf(T * .712f)));
        star(O, .724, .159, 8, GOLD, BRONZE);
    }
    bezel(Z * .198, .118, .167, BRASS, .018, GOLD);
    orb(Z * .356, V{.092, .092, .071}, RUBY, 20, 9);
    for (int i = 0; i < 24; i++) {
        V v = pol(tau * i / 24, 1.014, .173);
        stud(v, .016, GOLD);
    }
}
void corvette(V p, float s, float rot) {
    Hold t(p, rz(rot) * sca(s));
    for (int i = 0; i < 4; i++) {
        float u = i * .015 + .176;
        orb(Z * (.077 + .041 * i), V{.682f + i * .026f, u, .104f}, i % 2 ? BRASS : WALNUT, 21, 6);
    }
    slab(-.461, 0, .241, .346, .284, .167, WOOD, .021, GOLD);
    slab(-.476, 0, .385, .362, .349, .042, BRASS);
    for (int k : {-1, 1})
        for (int j = -4; j <= 4; j++)
            ball(V{.136f * j, .18f * k, .213}, .019, LAMP, 6);
    for (int i = 0; i < 2; i++) {
        V q{.244f - .49f * i, 0, .262};
        float a = 1 - .231 * i;
        Hold m(q, rz(.19) * sca(a));
        cyl(O, .021, 1.19, WALNUT, 8);
        rod(V{-.456, 0, .246}, V{.254, 0, 1.111}, .017, BRASS);
        rod(Z * 1.084, X * .54, .006, CREAM, 4);
        for (int j = 0; j < 9; j++) {
            auto A = [](float t) {
                return V{-.467f + .692f * t, .119f * sinf(PI * t), .246f + .834f * t};
            };
            auto B = [](float t) {
                return V{-.465f + .491f * t, .074f * sinf(PI * t), .247f - .169f * t};
            };
            g.quad(A(j / 9.f), A((j + 1) / 9.f), B((j + 1) / 9.f), B(j / 9.f), j == 3 ? ROOF : IVORY);
        }
        g.tri(Z * 1.19, Z * 1.082, Z * 1.135 - X * .264, RED);
    }
    for (int k : {-1, 1})
        for (int i = 0; i < 4; i++) {
            vector<V> curve;
            for (int j = 0; j < 18; j++) {
                float f = j / 17.f;
                curve.push_back(
                    V{.546f - (1.33f + .15f * i) * f,
                      k * (.154f + .243f * sqrtf(f) + .093f * i * f + .041f * sinf(9 * f + T * .8f)),
                      .006f});
            }
            tube(curve, .0095 - .0013 * i, i == 0 ? PLATINUM : TEAL, 4);
        }
}
void astrolabe() {
    slab(0, 0, -1.27, 174, 174, .482, NIGHT);
    bezel(-Z * .784, 46.87, .328, WALNUT, .083, BRASS, 360);
    ring(-Z * .431, 27.37, 2.475, .491, ENAMEL, 350, .098, GOLD);
    for (int k = 0; k < 6; k++)
        ring(.05 * Z, 26.51 + k * .291, .044, .077, k % 2 ? BRASS : BRONZE, 318);
    for (int i = 0; i < 72; i++) {
        Hold ang(O, rz(i * PI / 36 + .016 * T));
        V a = X * 27.151 + Z * .143;
        rhomb(a, X * .58, Y * 1.09, .18, i % 3 ? BRASS : TEAL, GOLD);
        rhomb(a + Z * .191, X * .222, Y * .471, .122, i % 6 ? BRONZE : RUBY);
        stud(X * 28.216 + Z * .108, .144, GOLD);
    }
    ring(-Z * .426, 28.69, .46, .653, BRONZE, 316, .076, GOLD);
    for (int k = 0; k < 24; k++) {
        float a = tau * k / 24;
        gear(pol(a, 33.02, -.369), 4.286, 72, .757, (k % 2 ? -T : T) * .073 + a,
             k % 2 ? DARKGOLD : BRONZE, BRASS, 9, .32, 1);
    }
    for (int k = 0; k < 16; k++)
        ring(-Z * .416, 37.67 + k * .283, .053, .276, BRASS, 288);
    for (int i = 0; i < 30; i++) {
        float a = i * PI / 15;
        gear(pol(a, 23.36, -.426), 2.428, 48, .471, (i % 2 ? T : -T) * .163 + a, i % 3 ? BRONZE : STEEL,
             BRASS, 10, .28, 1);
    }
    ring(-Z * .44, 25.99, .571, .616, BRASS, 256, .093, GOLD);
    ring(Z * .168, 25.92, .368, .106, TEAL, 256, .029, GOLD);
    marks(Z * .271, 26.12, 720, .027, .038, IVORY, .299, T * .048);
    ring(-Z * .442, 20.52, 1.08, .559, BRONZE, 270, .066, GOLD);
    for (int i = 0; i < 60; i++) {
        float a = tau * i / 60;
        stud(pol(a, 20.42, .132), .091, GOLD);
        if (i % 5 == 0)
            bezel(pol(a, 20.42, .191), .067, .083, AMBER, .014, GOLD, 8);
    }
    cyl(-Z * .391, 20.073, .392, SEA, 288);
    ring(-Z * .026, 19.856, .392, .161, BRASS, 228, .034, GOLD);
    ring(Z * .053, 19.442, .043, .026, IVORY, 228);
    marks(Z * .01, 19.572, 360, .034, .036, BRASS, .574, .001 * T);
    for (int j = -6; j <= 6; j++) {
        float a = j * 2.89, b = sqrtf(19.33 * 19.33 - a * a);
        for (int k : {0, 1}) {
            Hold h(O, rz(k * PI / 2));
            slab(a, 0, .004, .012, 2 * b, .007, DARKGOLD);
            for (float u = .225; u < b; u += .45)
                for (int s : {-1, 1})
                    slab(a, s * u, .006, .056, .013, .009, BRASS);
        }
    }
    for (int i = 0; i < 24; i++) {
        V h{12.62, -5.35, .012};
        V a = h + pol(i * PI / 12, 40, .001);
        float c = dot(h, norm(a - h));
        bar(h, h + norm(a - h) * (sqrtf(c * c + 19 * 19 - dot(h, h)) - c), .011, .005, DARKGOLD);
    }
    compass(V{12.62, -5.35, .012}, 2.65, -.087);
    compass(V{-15.73f, 4.16f, .012f}, 1.732, .196);
    // Sea names stamped into the varnished dial
    letters(21, V{-11.14, -7.916, .027}, .313, IVORY, BRONZE, GOLD, .12, .025);
    letters(22, V{5.517, -6.13, .027}, .303, IVORY, BRONZE, GOLD, .12, .025);
    letters(23, V{-.644, -15.48, .027}, .39, IVORY, BRONZE, GOLD, .121, .027);
    for (int i = 0; i < 5; i++) {
        corvette(V{-13.31f + i * 1.433f - .047f * fmodf(T, 20),
                   -3.142f - 1.126f * i - .438f * sinf(5 * i), .012},
                 i % 2 ? .446 : .646, 1.79f + .16f * i);
    }
    corvette(V{3.95f, -9.54f + .061f * fmodf(T, 20), .012}, .652, 1.984);
    corvette(V{5.52f, -10.44f + .061f * fmodf(T, 20), .012}, .93, 1.956);
    corvette(V{7.271f, -4.867f + .05f * fmodf(T, 20), .012}, .671, 2.234);
    corvette(V{-11.684f, .211f + .049f * fmodf(T, 20), .012}, .562, 1.52);
}
void mountains() {
    auto &m = map();
    for (size_t i = 0; i < m.rock.size(); i += 3)
        g.tri(m.rock[i], m.rock[i + 1], m.rock[i + 2], m.normals[i], m.normals[i + 1], m.normals[i + 2],
              RELIEF);
    for (auto &b : m.edge) {
        for (size_t j = 1; j < b.v.size(); j++) {
            V a = b.v[j - 1], p = b.v[j];
            if (len(p - a) < .0005)
                continue;
            if (b.weight == 0) {
                V c{a.x, a.y, -.009}, d{p.x, p.y, -.009};
                g.quad(a, p, d, c, BRONZE);
                bar(a, p, .052, .062, GOLD);
                bar(ler(a, c, .21), ler(p, d, .21), .028, .027, GOLDLEAF);
            } else {
                float w = .007f + .009f * (1 - b.weight);
                bar(a, p, w, .012, b.weight < .17 ? BRASS : OXIDE);
            }
        }
    }
    for (auto &b : m.rivers) {
        for (size_t j = 1; j < b.v.size(); j++) {
            V a = b.v[j - 1], d = b.v[j];
            bar(a, d, b.weight * 2.7, .025, TEAL);
            bar(a + Z * .011, d + Z * .011, b.weight * 1.29, .017, FROST);
        }
    }
    for (size_t i = 0; i < m.lines.size(); i += 2) {
        V a = m.lines[i], b = m.lines[i + 1];
        if (len(a - b) > .018)
            bar(a, b, .012, .013, DARKGOLD);
    }
}
V path(int i, float x) {
    auto &r = map().tracks[i].v;
    float u = sat(x) * (r.size() - 1);
    int n = min(int(u), int(r.size() - 2));
    return ler(r[n], r[n + 1], u - n);
}
void trackTrain(float u) {
    for (int i = 0; i < 6; i++) {
        float q = u - .06026f * i;
        if (q < .022f)
            continue;
        V a = path(2, max(.0001f, q - .027f)), b = path(2, max(.001f, q + .027f));
        if (len(b - a) < .002)
            continue;
        V x = norm(b - a), y = norm(cross(Z, x));
        V p = ler(a, b, .5) + Z * .0174f;
        if (q < .027)
            p = path(2, 0) + x * (q * 8.518f) + Z * .043f;
        Hold train(p, M{x, y, cross(x, y)} * sca(.119));
        if (i == 0) {
            rail::loco(u * 68.79, 1);
            V q = g.pos(V{1.256, 0, 2.271});
            fr.ctl.y = 1.5f + .5f * sm(.1096f, .1774f, u);
            fr.ctl.z = atan2f(-x.y, -x.x);
            fr.other.y = q.x;
            fr.other.z = q.y;
            fr.other.w = q.z;
            if (filmFrame < 863) {
                float u = sm(863, 849, filmFrame);
                if (u > .02)
                    ball(V{1.953, 0, 1.836}, .136 * u, LAMP, 14);
            }
        } else
            rail::wagon(u * 68.79, i < 4, i);
    }
}
} // namespace atlas
#include "illuminate.h"
namespace atlas {
#include "souvenirs.h"
void liftToken(V p, int j) {
    if (j > 9 || j == 3)
        return;
    const float starts[] = {2212, 2204, 2199, 2193, 2184, 2179, 2172, 2168, 2152, 2133};
    const float ratio[] = {.811f, .956f, .732f, 0, .872f, .861f, .622f, .771f, .837f, .716f};
    const float turn[] = {-.054f, .074f, -.081f, 0, .181f, -.338f, .091f, -.213f, .198f, -.313f};
    float u = windup(starts[j], starts[j] + 23, filmFrame);
    if (u <= .016f)
        return;
    V move = O;
    if (j == 6)
        move = V{-.574, -.017, .0};
    if (j == 4)
        move = V{-.573f, -.294f, .0};
    if (j == 5)
        move = V{.149f, 0, .0};
    if (j == 2)
        move = V{-.392f, 0, .0};
    if (j == 9)
        move = V{.058f, .026f, .0};
    if (j == 0)
        move = Z * .194f;
    if (j == 1)
        move = V{.159f, -.043f, 0};
    if (j == 8)
        move = X * .136;
    float s = ratio[j];
    V base = p + move * u + Z * (.102f + .161f * u);
    float size = (j == 9   ? .826f
                  : j == 1 ? .87f
                  : j == 0 ? .767f
                           : .672f) *
                 (.061 + .939 * sm(.016, .363, u));
    {
        Hold slide(base - Z * .199, sca(size));
        gear(-Z * .131, .992, 31, .174, .693 * u, BRONZE, GOLD, 11, .437, 1);
        bezel(Z * .029, .899, .114, ENAMEL, .024, BRASS, 32);
        cyl(Z * .142, .846, .012, j == 9 ? RIVER : TEAL, 31);
        if (j == 9) {
            for (int sign : {-1, 1}) {
                V p{sign * .561f, -.401, .151};
                orb(p + Z * .057, V{.101, .068, .038}, BRONZE, 9, 4);
                ball(p + Z * .109, .028, LAMP, 6);
                V anchor{sign * .836f, 0, .107};
                slab(anchor.x, anchor.y, anchor.z, .369, .55, .163, STONE, .029, BRASS);
                bezel(anchor + Z * .151, .163, .104, BRONZE, .018, GOLD, 14);
            }
            for (int i = 0; i < 6; i++) {
                float y = i * .133 - .306;
                Hold moor(V{-.263f, y, .163}, rz(.17 + i * .061));
                slab(0, 0, 0, .367, .028, .011, OXIDE);
            }
        }

        ring(Z * .152, .793, .037, .021, BRASS, 37);
        for (int i = 0; i < 12; i++) {
            if (i % 2 == 1)
                ball(pol(i * PI / 6, .921, .139), .041, (i % 3 == 1 && u > .83) ? AMBER : GOLD, 6);
        }
    }
    float closeup = sm(2132, 2244, filmFrame);
    float angle = -.134f - .796f * closeup;
    float rise = sm(.04, .956, u);
    M orientation = rz(turn[j] + (1 - rise) * .741f) * rx(angle);
    float above = j == 9 ? -.076f : .099f;
    Hold monument(base + Z * (above - (1 - rise) * 1.911f * s), orientation * sca(s));
    colour(j == 9 ? 178 : j == 1 ? 223 : j == 2 ? 241 : 232);
    switch (j) {
    case 0:
        miniature::monastery();
        break;
    case 1:
        miniature::taj();
        break;
    case 2:
        miniature::palace();
        break;
    case 4:
        miniature::gateway();
        break;
    case 5:
        miniature::cart();
        break;
    case 6:
        miniature::vallam();
        break;
    case 7:
        miniature::mandir();
        break;
    case 8:
        miniature::chariot();
        break;
    case 9:
        miniature::bridge();
        break;
    }
}
void secondRun() {
    if (filmFrame < 2160)
        return;
    float u = ler(.081, .897, sm(2160, 2299, filmFrame));
    for (int i = 0; i < 5; i++) {
        float a = u - .066f * i;
        if (a < .044f)
            continue;
        V p = path(2, a);
        V right = norm(path(2, a + .031f) - path(2, a - .031f));
        V across = norm(cross(Z, right));
        V up = norm(cross(right, across));
        Hold t(p + up * .069, M{right, across, up} * sca(.143));
        colour(193);
        if (i == 0) {
            rail::loco(u * 61.1, 0);
            V q = g.pos(V{1.256, 0, 2.271});
            fr.ctl.y = 2;
            fr.ctl.z = atan2f(-right.y, -right.x);
            fr.other.y = q.x;
            fr.other.z = q.y;
            fr.other.w = q.z;
            ball(V{1.967, 0, 1.779}, .316, GLOW, 9);
        } else {
            rail::wagon(u * 61.1, 0, i);
            for (int side : {-1, 1})
                rod(V{-1.688f, .551f * side, 1.944f}, V{1.634f, .551f * side, 1.944f}, .066, LAMP, 6);
        }
    }
}

void filigree() {
    float wave = sm(2211, 2299, filmFrame);
    if (!wave)
        return;
    auto &m = map();
    Hold outline;
    float maximum = sm(2216, 2289, filmFrame);
    for (auto &b : m.edge) {
        if (b.weight != 0)
            continue;
        for (size_t k = 1; k < b.v.size(); k++) {
            V c = b.v[k - 1], d = b.v[k];
            if (len(c - d) < .004f)
                continue;
            float lead = .449f - .0289f * c.y + .0171f * c.x;
            float w = sm(lead - .056f, lead + .092f, wave);
            float spark = pulse(lead - .111f, lead - .007f, lead + .013f, lead + .188f, wave);
            float alpha = (.617f + .272f * maximum) * w + 1.718f * spark;
            if (alpha <= .014f)
                continue;
            colour(int(5 + 12 * alpha));
            bar(c + Z * .042, d + Z * .042, .021f + .021f * w, .018, LAMP);
        }
    }
}

void railThread(float stop, int camera) {
    auto &m = map();
    for (size_t i = 0; i < m.tracks.size(); i++) {
        float u = sat(stop - i);
        auto &p = m.tracks[i].v;
        for (size_t k = 1; k < p.size(); k++) {
            V a = p[k - 1], b = p[k];
            if (len(a - b) < .0001)
                continue;
            V right = norm(cross(b - a, Z));
            float q = k / float(p.size() - 1);
            int metal = q < u ? GOLD : DARKGOLD;
            if (k % 2 == 0)
                bar(a - right * .089 - Z * .027, a + right * .089 - Z * .027, .039, .043, BRONZE);
            for (int j : {-1, 1})
                bar(a + j * right * .049, b + j * right * .049, .018, .034, metal);
            if (q < u) {
                const auto raise = Z * (makingCover ? .031f : .009f);
                bar(a + raise, b + raise, makingCover ? .079 : .034, makingCover ? .052 : .021,
                    camera == 1 && i == 2 ? BRASS : LAMP);
            }
        }
    }
    for (size_t i = 0; i < m.markers.size(); i++) {
        float u = sm(i - .24, i + .022, stop), s = i == 0 ? 1.26f : i == 3 ? .51f : .96f;
        V a = m.markers[i];
        a.z += .047f;
        if (camera == 2 && i == 10) {
            float k = sm(2112, 2188, filmFrame);
            Hold fixed(a, rz(-1.381 * k) * sca(1 + .473 * k));
            assamToken(O, sec);
            continue;
        }
        if (camera == 2)
            liftToken(a, i);
        if ((camera == 3 && i == 7) || (camera == 1 && i == 2))
            continue;
        Hold v(a, sca(s));
        gear(O, .397, 24, .087, -T * .18, BRONZE, GOLD, 8, .27, 1);
        bezel(Z * .036, .296, .107, ENAMEL, .026, GOLD, 48);
        star(Z * .144, .276, .095, 12, GOLD, BRASS);
        bezel(Z * .149, .114, .129 + u * .086, BRASS, .022, GOLD, 20);
        float head = (camera == 2 && i == 9) ? .053f : (makingCover ? .128f : .104f);
        if ((camera == 3 && i == 7) || (camera == 1 && i == 2))
            continue;
        orb(Z * (.272 + u * .084), V{head, head, head * .824f}, u > .4 ? LAMP : RUBY, 16, 7);
    }
    if (camera == 2)
        secondRun();
    if (camera == 1) {
        V q = m.markers[2];
        float s = .0821;
        {
            Hold set(q + Z * .279, rz(PI) * sca(s));
            gear(-Z * 1.134, 7.721, 71, .467, -.129 * T, BRONZE, GOLD, 17, .287, 1);
            bezel(-Z * .696, 7.252, .761, BRICK, .098, IVORY, 80);
            ring(Z * .029, 7.034, .152, .098, BRASS, 92);
            ring(Z * .029, 6.883, .063, .078, IVORY, 92);
            pinkPalace(7.f);
            for (int k : {-1, 1}) {
                V u{9.936f * k, .49, -1.251f};
                gear(u, 4.884, 48, .571, T * .1934, BRONZE, GOLD, 9, .194, 1);
                bezel(u + Z * .54, 4.639, .743, BRICK, .057, IVORY, 44);
                ring(u + Z * 1.28, 4.468, .067, .041, GOLD, 42);
                for (int j = -4; j <= 4; j++)
                    ball(u + V{.701f * j, -2.53f, 1.374f}, .097, AMBER, 7);
            }
            for (int k = -6; k <= 6; k++) {
                float x = .81 * k;
                slab(x, -2.323, .056, .744, 1.751, .044, ROSE, .016, GOLD);
                if (abs(k) >= 2 && abs(k) % 2 == 0)
                    vegetation(V{x, -3.382, .116}, .884, LEAF, 0);
            }
            for (int k = -3; k <= 3; k++) {
                float x = k * 3.841 + .045;
                V a{x, -3.979f + .008f * x * x, .086};
                cyl(a, .063, 1.846, BRONZE, 8);
                bezel(a, .116, .213, BRASS, .026, GOLD, 8);
                for (int j : {-1, 1}) {
                    V c = a + V{j * .226f, 0, 1.791};
                    rod(a + Z * 1.611, c, .034, GOLD, 6);
                    bezel(c, .094, .137, LAMP, .027, IVORY, 8);
                    cone(c + Z * .141, .166, .02, .088, BRICK, 9, false);
                }
                if (k < 3)
                    festoon(a + Z * 1.713, a + Z * 1.713 + V{3.84, 0, 0}, .41, k + 5);
                if (abs(k) < 2)
                    continue;
                slab(x, -1.709, .047, 2.523, 1.446, .119, ROSE, .031, GOLD);
                for (int i = -2; i <= 2; i++)
                    slab(x + i * .451, -1.798, .149, .077, .424, .111, i % 2 ? TAN : BRASS);
            }
            for (int i = 0; i < 8; i++) {
                float k = i < 4 ? -1 : 1;
                V q{k * (3.87f + (i % 4) * 1.58f), 3.31f, 4.301f + .957f * sinf(21.23f * i)};
                q += V{.433f * sinf(2.19f * sec + i), .159f * cosf(sec + i),
                       .317f * sinf(3.41f * sec + i)};
                patang(q, rx(1.137) * rz(.26f * sinf(sec * .19 + i)), .261f + .116f * cosf(.426f * i),
                       2 * sec + i, i % 3 ? ORANGE : TEAL, IVORY);
                rod(q, V{q.x * .847f, 2.329f, 1.296f}, .005, BRASS, 4);
            }
            // Canopied train shed on the far side of the palace.
            {
                Hold shed(V{1.307, 3.419, .027}, rz(-.364f));
                slab(0, .611f, 1.554f, 2.247f, 5.361f, .152f, RED, .043, GOLD);
                for (int i = -1; i <= 3; i++)
                    for (int k : {-1, 1}) {
                        V a{k * .894f, i * 1.046f, .087};
                        cyl(a, .098, 1.544, BRONZE, 8);
                        bezel(a + Z * 1.481, .148, .098, BRASS, .021, GOLD, 8);
                    }
                for (int k = -5; k <= 5; k++) {
                    float z = 1.754 + .331 * (1 - sq(k / 5.f));
                    slab(k * .206, .604, z, .26, 5.48, .141, k % 2 ? TEAL : ENAMEL, .022, GOLD);
                }
            }
            for (int i = -19; i <= 19; i++) {
                float a = -PI * .5f + i * .073f;
                V u = pol(a, 6.58, .082);
                cyl(u, .081, .361, BRONZE, 8);
                ball(u + Z * .419, .085, AMBER, 8);
            }
            for (int i = 0; i < 12; i++) {
                V p = pol((i + .5f) * PI / 12, 5.331, .073);
                if (p.y < 1.66f || abs(p.x) < 1.41f)
                    continue;
                slab(p.x, p.y, p.z, 1.78, 1.792, .942, ROOF, .036, GOLD);
                kiosk(p + Z * .932, .387, BRICK, BRICK, 8, 0);
            }
        }
        float u = stop - 2;
        trackTrain(u);
        V p = path(2, u + .027f) + Z * .204;
        fr.point = F{p.x, p.y, p.z + .063f, .091f * sm(.114, .191, u)};
    } else if (camera != 3 && stop > 0 && stop < 10) {
        int i = floorf(stop);
        V p = path(i, stop - i) + Z * .164;
        fr.point = F{p.x, p.y, p.z, .461};
        ball(p, .081, GLOW, 12);
    }
}
// Level the wheel road, carry the rails across the relief on brass trestles.
void trestle(vector<V> &pts) {
    for (size_t i = 0; i < pts.size(); i++) {
        float f = i / float(pts.size() - 1);
        float deck =
            .577f - .049f * sm(.02, .457, f) + .061f * sm(.603, .889, f) - .004f * sm(.974, 1.011, f);
        pts[i].z = deck;
    }
    for (size_t i = 1; i < pts.size(); i++) {
        V p = pts[i - 1], q = pts[i];
        V tangent = norm(q - p), v = norm(cross(Z, tangent));
        bar(p - Z * .062f, q - Z * .062f, .227, .029, RAIL);
        for (int s : {-1, 1}) {
            V a = p + s * v * .104, b = q + s * v * .104;
            bar(a - Z * .042, b - Z * .042, .019, .044, WALNUT);
            bar(a - Z * .029, b - Z * .029, .021, .009, BRASS);
            bar(a - Z * .079, b - Z * .079, .024, .009, BRASS);
            if (i % 4 == 0) {
                V c = a - Z * .02;
                ball(c, .011, i % 12 == 0 ? LAMP : GOLD, 6);
                bar(c - Z * .036, c - Z * .231, .019, .019, BRONZE);
                bar(c - Z * .173, c + tangent * .132 - Z * .046, .014, .015, BRASS);
                bar(c - Z * .173, c - tangent * .132 - Z * .046, .014, .015, BRASS);
                bar(c - Z * .176, c + tangent * .153 - Z * .176, .019, .018, RAIL);
            }
        }
        if (i % 8 == 0) {
            V b = p - Z * .368;
            cyl(b, .098, .274, BRONZE, 10);
            bezel(b + Z * .211, .116, .067, RAIL, .012, BRASS, 12);
            bar(p - Z * .087 - v * .136, p - Z * .087 + v * .136, .104, .038, BRONZE, .006);
        }
    }
}

void voyage(int part) {
    auto &m = map();
    fr.haze = F{.112, .191, .228, .012};
    fr.sky = F{.197, .445, .659, .859};
    fr.tint = F{1, .668, .293, 1};
    fr.mix = F{.438, .854, .966, 1.08};
    fr.fx = F{.994, 1.217, 1, 1};
    vector<V> oldRails;
    if (part == 1) {
        oldRails = m.tracks[2].v;
        trestle(m.tracks[2].v);
    }
    float stop = -.382;
    if (part == 0) {
        cut(106, 207);
        float p = soft(frac);
        float u = ease((frac - .09) / 1.025);
        float d = ler(86.6f, 4.612f, u);
        V goal = ler(V{-.932, -.13, 0}, m.markers[0], u) + V{.181, .116, .181} * p;
        orbit(goal, d, ler(-17, 31, p), ler(81, 16, u), 38, .129f + .186f * (1 - u), 0, 5 - 17 * p);
        fr.other.x = d * .916;
        sun(192 + 18 * p, 25 + 7 * p, 1.47, .112);
        stop = ler(-.5, .01, sm(.44, .956, p));
    } else if (part == 1) {
        cut(766, 868);
        float p = soft(frac);
        float n = filmFrame - 766;
        float release = sm(.414, 32.007, n);
        float turn = sm(.59, 31.582, n);
        float light = sm(4.81, 29.41, n);
        stop = 2.031 + .531 * frac + .381 * sm(.013, .741, frac);
        V goal = path(2, stop - 2 - ler(.085, .019, sm(0, .71, p))) + Z * .132;
        float d = 8.124 + 2.943 * sm(-.071, .456, p) - 9.724 * sm(.429, 1.076, p);
        const float s = .0821;
        V crest = m.markers[2] + Z * .279 + rz(PI) * V{-.18, -.414, 3.128} * s;
        goal = ler(crest, goal, sm(1.6, 31.21, n));
        d = ler(27.668 * s, d, release);
        float e = ler(37, 69, sm(.0, .49, p)) - 48 * sm(.6, 1, p);
        orbit(goal, d, ler(167, ler(177, 52, p), turn), ler(8.5, e, turn), ler(44.51, 46, turn),
              ler(.226 * s, .027 + .099 * pulse(.004, .482, .61, .941, p), turn), -.032,
              ler(3, ler(12, -4, p), turn));
        fr.other.x = d * .84;
        sun(ler(147, 292 - 28 * p, light), ler(26, 32, turn), ler(1.574, 1.36, light),
            ler(.074, .136, turn));
        fr.haze = F{.209, .266, .329, .151} * (1 - light) + fr.haze * light;
        fr.mix.y = .739;
        fr.fx.y = 1.083;
        fr.fx.x = ler(.763, .994, light);
        fr.mix.w = ler(.185, 1.08, release);
        float match = sm(841.7, 867.5, filmFrame);
        if (match > 0) {
            float q = stop - 2;
            V a = path(2, q - .027), b = path(2, q + .027);
            V x = norm(b - a), y = norm(cross(Z, x));
            auto R = ::M{x, y, cross(x, y)};
            V ctr = ler(a, b, .5) + Z * .0174f;
            Frame saved = fr;
            orbit(V{-.204f, 0, 1.031f}, 9.237, 132.5, 21, 43, .047, -.269, -4);
            V to = R * fr.eye.xyz * .119f + ctr;
            V ff = norm(ler(saved.forward.xyz, R * fr.forward.xyz, match));
            V rr = norm(ler(saved.right.xyz, R * fr.right.xyz, match));
            V uu = norm(cross(rr, ff));
            fr.eye.xyz = ler(saved.eye.xyz, to, match);
            fr.eye.w = ler(saved.eye.w, fr.eye.w * .119f, match);
            fr.forward.xyz = ff;
            fr.forward.w = ler(saved.forward.w, fr.forward.w, match);
            fr.right.xyz = cross(ff, uu);
            fr.up.xyz = uu;
            fr.right.w = ler(saved.right.w, fr.right.w * .119f, match);
            fr.other.x = ler(saved.other.x, 9.237 * .119 * .974, match);
            fr.mix.w = ler(fr.mix.w, .192, match);
            fr.fx.x = ler(fr.fx.x, .864, match);
            fr.mix.y = ler(fr.mix.y, .867, match);
        }
    } else {
        cut(2088, 2342);
        float p = soft(frac);
        float u = sm(.018, .716, p);
        V target = ler(m.markers.back() + V{.011f, -.002f, .407f}, V{-.546f, .036f, 0}, u);
        float d = ler(2.756, 85.921, u) + 5.193 * p + 5.047 * sm(.632, 1.18, p);
        struct Flight {
            float f;
            V at;
            float distance, a, e, r;
        };
        // Retrace the eastern shore and sweep over the Deccan before the dial levels.
        Flight keys[] = {
            {23, V{9.986, 4.187, .74}, 3.586, -36, 23, 3},
            {42, V{9.516, 3.877, .662}, 7.67, -48, 27, 9},
            {61, V{7.136, 1.941, .603}, 13.682, -44, 29, 12},
            {78, V{4.827f, -.676, .594}, 17.632, -31, 38, 11},
            {94, V{2.658f, -4.11f, .457}, 24.72, -17, 48, 5},
            {109, V{-1.173f, -8.449f, .451}, 31.844, 1, 54, -3},
            {120, V{-4.164f, -7.144f, .447}, 39.28, 13, 56, -8},
            {132, V{-4.76f, -2.337f, .443}, 48.57, 11, 58, -7},
            {145, V{-3.383f, -.379f, .379}, 70.796, -2, 68, 1},
            {156, V{-1.18f, .136f, .247}, 87.219, -13, 81, 12},
            {172, V{-.643f, .091f, .05}, 89.461, -21, 88, 21},
            {193, V{-.546f, .036f, 0}, 90.613, -22, 89.65, 24},
            {212, V{-.546f, .036f, 0}, 91.314, -20, 89.65, 21},
        };
        float f = filmFrame - 2088;
        float a0 = ler(-31, -11, sm(0, .72, p)) - 17 * sinf(PI * p),
              e0 = ler(23, 89.65, sm(-.014, .753, p)),
              r0 = ler(1, 11, sm(0, .751, p)) + 19.6 * sinf(PI * p);
        if (f > 23 && f < 193) {
            int j = 0;
            while (f > keys[j + 1].f)
                j++;
            auto e = keys[max(j - 1, 0)], a = keys[j], b = keys[j + 1], c = keys[j + 2];
            float step = b.f - a.f, v = (f - a.f) / step;
            auto spline = [&](auto x, auto y, auto z, auto w) {
                auto m0 = (z - x) * (step / (b.f - e.f)), m1 = (w - y) * (step / (c.f - a.f));
                return y + (m0 + ((z - y) * 3 - 2 * m0 - m1 + (2 * (y - z) + m0 + m1) * v) * v) * v;
            };
            float alpha = sm(23, 47, f) * sm(192, 165, f);
            target = ler(target, spline(e.at, a.at, b.at, c.at), alpha);
            d = ler(d, spline(e.distance, a.distance, b.distance, c.distance), alpha);
            a0 = ler(a0, spline(e.a, a.a, b.a, c.a), alpha);
            e0 = ler(e0, spline(e.e, a.e, b.e, c.e), alpha);
            r0 = ler(r0, spline(e.r, a.r, b.r, c.r), alpha);
        }
        orbit(target, d, a0, e0, 42.5,
              .017f + (.393f - .192f * pulse(2135, 2151, 2196, 2228, filmFrame)) * u, -.164 * u, r0);
        if (filmFrame > 2133 && filmFrame < 2194) {
            V focus = ler(m.markers[9] + Z * .787, m.markers[8] + Z * .759, sm(2159, 2171, filmFrame));
            float z = dot(focus - V{fr.eye.x, fr.eye.y, fr.eye.z},
                          V{fr.forward.x, fr.forward.y, fr.forward.z});
            fr.eye.w = ler(fr.eye.w, z, .963f * pulse(2133, 2152, 2177, 2194, filmFrame));
        }
        fr.other.x = .962 * d;
        stop = 9.548 + 1.021f * sm(.04, .33, p);
        sun(101 + 77 * sm(0, .49, p) - 42 * sm(.64, 1, p), 19 + 14 * p,
            1.527 - .594f * sm(.681, .943, p), .096);
        fr.sky = F{.231, .463, .678, 1.133f - .322f * p};
        fr.haze.w = .013f + .125f * sm(.183f, -.01f, p);
        fr.mix.y = .82f + .143f * sm(.11, 0, p) - .215f * sm(.647, 1, p);
        lights(filmFrame);
        filigree();
    }
    astrolabe();
    mountains();
    railThread(stop, part);
    if (part == 1)
        m.tracks[2].v.swap(oldRails);
    motes(4718, 1.72);
}
} // namespace atlas
