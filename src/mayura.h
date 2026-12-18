#pragma once
#include "globe.h"
namespace mayura {
// Domed cloisons with an asymmetric teardrop outer contour
void eye(V p, float a, float b, float depth, float dent, int mat, int trim, int detail) {
    Hold h(p);
    int n = detail ? 64 : 32, k = detail ? 7 : 4;
    auto at = [&](float theta, float radius) {
        float x = cosf(theta), y = sinf(theta);
        float hollow = powf(max(0.f, -x), 16);
        return V{a * x * radius * (1 - .087f * x - dent * hollow), b * y * radius * (1 + .185f * x),
                 depth * sqrtf(max(0.f, 1 - radius * radius))};
    };
    vector<V> line;
    for (int i = 0; i < n; i++) {
        float t = i * tau / n, q = (i + 1) * tau / n;
        line.push_back(at(t, 1));
        for (int j = 0; j < k; j++) {
            float u = sinf(.5f * PI * j / k), v = sinf(.5f * PI * (j + 1) / k);
            g.quad(at(t, u), at(t, v), at(q, v), at(q, u), mat);
        }
    }
    line.push_back(at(0, 1));
    if (trim)
        tube(line, .009, trim, detail ? 7 : 4);
}
void plumage(int seed, int detail = 1) {
    // Central rachis and a pair of ridged iridescent vanes
    float s = seed % 2 ? -.012f : .024f;
    auto point = [&](float f, float across) {
        float k = sinf(PI * clamp(f, 0.f, 1.f));
        float x = 1.171 + 2.241 * f;
        float spread = powf(max(0.f, k), .551f) * .133f * x;
        float z = .031 + .093 * k + .029 * f;
        return V{x, spread * across + s * k, z - .077f * sq(across) * k};
    };
    vector<V> center;
    for (int i = 0; i < 51; i++)
        center.push_back(point(i / 50.f, 0) + Z * .016);
    tube(center, .017, BRASS, 8);
    for (int side : {-1, 1}) {
        vector<V> trim;
        int lamellae = detail ? 50 : 32;
        auto vane = [&](float f, float t) {
            float v = f + .132f * t * (1.04f - f);
            return point(v, side * t);
        };
        for (int j = 0; j < lamellae; j++) {
            float u = j / float(lamellae), v = (j + 1) / float(lamellae);
            int mat = j % 9 == 2 ? JADE : j % 7 == 0 ? OXIDE : j % 5 == 0 ? BLUE : TEAL;
            if (seed % 3 == 1 && j % 2)
                mat = GREEN;
            trim.push_back(vane(u, 1));
            vector<V> ribbon;
            int segments = detail ? 8 : 4;
            for (int k = 0; k < segments; k++) {
                float x = k / float(segments), y = (k + 1) / float(segments);
                V a = vane(u, x), b = vane(u, y), c = vane(v, y), d = vane(v, x);
                V m = (a + d) * .5 + Z * .012, n = (b + c) * .5 + Z * .012;
                g.quad(a, b, n, m, mat);
                g.quad(m, n, c, d, j % 3 ? OXIDE : ENAMEL);
                ribbon.push_back(a + Z * .004);
                if (k == segments - 1)
                    ribbon.push_back(b + Z * .004);
            }
            if (j % 3 == 0 || detail)
                tube(ribbon, j % 3 == 0 ? .0041 : .0027, j % 3 == 0 ? GOLD : BRONZE, 4);
            if (detail && j % 3 == 2 && j > 6 && j < lamellae - 6)
                ball(vane(u, .928) + Z * .009, .012, seed % 2 ? BRASS : GOLD, 7);
        }
        trim.push_back(point(1., 0));
        tube(trim, .011, GOLD, 6);
        tube({point(0, 0), point(.09f, .66 * side), trim[0]}, .008, BRASS, 5);
    }
    // Gold, emerald, lapis and black enamel eyes
    Hold eyeSeat(V{2.697f, s * .869f, .153f}, ry(.091));
    eye(O, .439, .264, .033, 0, BRONZE, GOLD, detail);
    eye(X * .016 + Z * .026, .397, .241, .032, .0, GOLDLEAF, BRASS, detail);
    eye(-X * .011 + Z * .049, .341, .212, .039, .08, JADE, GOLD, detail);
    eye(X * .033 + Z * .077, .257, .173, .044, .213, BLUE, PLATINUM, detail);
    eye(X * .037 + Z * .119, .181, .138, .047, .389, BLUE, BRASS, detail);
    eye(X * .043 + Z * .149, .134, .096, .047, .441, ENAMEL, 0, detail);
    orb(X * .084 + Z * .205, V{.034, .034, .021}, JADE, 19, 10);
    if (detail) {
        for (int j = 0; j < 48; j++) {
            float a = tau * j / 48, x = cosf(a), y = sinf(a);
            ball(V{.413f * x * (1 - .087f * x), .253f * y * (1 + .185f * x), .018f}, .0061,
                 j % 4 ? BRASS : IVORY, 7);
        }
    }
}
void spoke(int i, bool halo) {
    float a = PI / 24;
    ring(O, .683, 1.345, .044, BLUE, 10, .006, BRASS, 2 * a, -a);
    ring(Z * .039, 1.229, .167, .112, BRONZE, 10, .018, GOLD, 2 * a, -a);
    for (float radius : {1.129f, 1.293f, .266f})
        ring(Z * .109, radius, .021, .051, GOLD, 10, .006, GOLDLEAF, 2 * a, -a);
    ring(Z * .039, .134, .223, .099, GOLD, 10, .017, BRONZE, 2 * a, -a);
    ring(Z * .041, .293, .039, .092, BRASS, 9, .008, GOLD, 2 * a, -a);
    V p{.618, 0, .079};
    rhomb(p, X * .479, Y * .071, .091, GOLD, IVORY);
    for (int k : {-1, 1})
        bar(p + Y * .06 * k, p + X * .491, .012, .016, BRASS);
    rhomb(X * .693 + Z * .153, X * .267, Y * .018, .031, BRONZE, GOLD);
    stud(X * 1.207 + Z * .157, .048, GOLD);
    ball(pol(a, 1.146, .157), .024, halo && i % 3 == 0 ? AMBER : IVORY, 8);
    ball(pol(a, .271, .142), .024, BRASS, 8);
}
void chakra(V p, float r, float turn, bool halo, int gem = RUBY) {
    Hold t(p, rz(turn) * sca(r));
    bezel(O, 1.341, .073, ENAMEL, .033, BRASS, 128);
    for (int i = 0; i < 24; i++) {
        Hold s(Z * .079, rz(tau * i / 24));
        spoke(i, halo);
    }
    bezel(Z * .212, .216, .077, TEAL, .021, GOLD, 56);
    orb(Z * .29, V{.151, .151, .083}, gem, 28, 13);
}
void iris(float opened, float turn, float unfold, int hero = 0) {
    bool detailed = hero >= 0;
    // Staggered leaves beneath the driving ring bridge the seams
    for (int i = 0; i < 24; i++) {
        float angle = turn + tau * i / 24.f;
        Hold pivot(O, rz(angle));
        float u = sat(opened * (1 + .027f * sinf(4.791f * i)));
        float dx = 9.897f * u;
        if (u > .968f)
            continue;
        {
            Hold inner(V{dx * .793f, 0, .0f}, rz(PI / 24));
            ring(O, 2.631f, 5.261f, .051, ENAMEL, 13, .018, DARKGOLD, PI / 12 + .022, -PI / 24 - .011);
            for (int k : {-1, 1}) {
                rod(X * .038 + Z * .053, pol(k * .12, 4.77, .053), .009, BRASS, 6);
                rod(X * .029 + Z * .052, pol(k * .043, 4.036, .052), .007, GOLD, 6);
            }
            for (int j = 0; j < 3; j++) {
                rhomb(X * (.526f + .838f * j) + Z * .053, X * (.331f + .119f * j),
                      Y * (.038f + .032f * j), .031, BRONZE, BRASS);
                stud(X * (.526f + .838f * j) + Z * .083, .032, AMBER);
            }
        }
        Hold slide(V{dx, .001f, .103f}, ry(.021f * u));
        float a = PI / 24;
        ring(O, 1.82f, 3.619, .111, WALNUT, 19, .018, GOLD, 2 * a, -a);
        ring(Z * .114, 2.477, 2.273, .049, ENAMEL, 14, .014, BRONZE, 2 * a, -a);
        for (float r : {1.387f, 3.464f, 3.607f})
            ring(Z * .139, r, .046, .081, BRASS, 10, .013, GOLD, 2 * a, -a);
        for (int s : {-1, 1}) {
            V a = pol(PI / 24 * s, 1.278, .169), b = pol(PI / 24 * s, 3.447, .169);
            rod(a, b, .013, s < 0 ? BRONZE : BRASS, 6);
            for (int j = 0; j < 8; j++)
                stud(ler(a, b, .037 + .126 * j) + Z * .007, j % 3 ? .015 : .023, BRASS);
        }
        V hub = X * 3.531 + Z * .201;
        stud(hub, .069, BRONZE);
        ball(hub + Z * .046, .046, i % 2 ? RUBY : AMBER, 9);
        {
            Hold leaf(X * 1.176 + Z * .179,
                      rx(.171f * (1 - unfold)) * ry(-(.117f + .042f * cosf(i * 1.176)) * (1 - unfold)));
            Hold d(-X * 1.176);
            plumage(i, detailed && (i < 5 || i > 19));
        }
        {
            Hold spokeFace(Z * .191);
            spoke(i, unfold > .46);
        }
    }
    if (opened < .037f) {
        float size = 1 - sm(0, .037, opened);
        if (size > .003) {
            Hold j(Z * .463, rz(-turn * 2) * sca(size));
            bezel(-Z * .131, .208, .118, TEAL, .033, BRASS, 64);
            orb(O, V{.133, .133, .106}, BEACON, 30, 14);
            torus(-Z * .024, .184, .023, GOLD, 54, 9);
        }
    }
}
void aperture(float opening, float turn, float wind, bool late) {
    if (opening >= 1)
        return;
    Hold t(Z * 2.771, sca(5.928));
    iris(opening, turn, wind, late ? -1 : 0);
}
void intro() {
    cut(0, 106);
    float p = frac, turn = -1.49 + .616 * sm(-.181, .866, p) + .29 * p;
    float f = sm(.058, .716, p), w = sm(.016, .544, p), pull = sm(.087, .938, p);
    float flight = sm(.549, 1.0, p);
    float theta = turn + .551 * flight;
    if (flight > .001)
        atlas::voyage(0);
    else {
        atlas::astrolabe();
    }
    cut(0, 106);
    float dist = ler(10.661, 38.84, f) + 47.76 * flight;
    V eye = rz(turn) * V{2.766, .017, .577f + .227f * (1 - w)};
    V spot = eye * 5.928f + Z * 2.771f;
    V aim = ler(ler(spot, V{0, 0, 5.941f}, sm(-.027, .683, p)), V{-.932, -.13, 0}, flight);
    orbit(aim, dist, ler(-34, -17, pull), ler(36.77, 81, sm(.002, .79, p)), ler(51, 38, pull),
          .054 + .261 * pull, -.111 * (1 - f), -13 + 18 * sm(0, .903, p));
    fr.other.x = dist * .916;
    fr.haze = F{.112, .191, .228, .012};
    fr.sky = F{.197, .445, .659, .859};
    fr.tint = F{1, .668, .293, 1};
    fr.mix = F{.438, .854f + .056f * (1 - p), .966, 1.08};
    fr.fx = F{.994, 1.217, 1, sm(.0, 8.5, filmFrame)};
    sun(ler(91, 192, sm(.0, .75, p)), ler(14, 25, p), ler(1.915, 1.47, p), .077 + .035 * p);
    V light = ler(spot + V{-3.778f, -.72f, 3.321f}, V{3.516f, -6.2f, 7.437f}, f);
    fr.point = F{light.x, light.y, light.z, 5.077f * (1 - sm(.31, .83, p))};
    aperture(sm(71, 113, filmFrame), theta, w, false);
    motes(6532, 1.331);
}
} // namespace mayura
