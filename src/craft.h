#pragma once
#include "city.h"
#include "dust.h"
float sq(float x) {
    return x * x;
}
float pulse(float a, float b, float c, float d, float t) {
    return sm(a, b, t) * sm(d, c, t);
}
float stepper(float x) {
    x = sat(x);
    return ease(x) * .88f + .12f * (x - .043f * sinf(4 * PI * x));
}
float windup(float a, float b, float x) {
    float f = sat((x - a) / (b - a));
    return stepper(f) + .037f * pulse(.61, .85, .86, 1, f);
}
float sec, frac, filmFrame;
void cut(float a, float b) {
    const float startTimeShot = a / 24.f;
    sec = T - startTimeShot;
    const float lengthShot = (b - a) / 24.f;
    frac = sat(sec / lengthShot);
    lt = sec;
}
void titleCard(int id, float t1, float t2, float x = .5, float y = .854, float size = .98) {
    placeName(id, t1 / 24, t2 / 24, x, y, size);
}
void xzpanel(float x, float y, float z, float w, float h, float b, int m, float deep = .018) {
    for (int k : {-1, 1}) {
        slab(x + k * (w - b) / 2, y, z, b, deep, h, m);
        slab(x, y, z + (k + 1) * .5f * (h - b), w - b * 1.94f, deep, b, m);
    }
}
void goldRosette(V base, float r, int count, int c, int m) {
    Hold q(base, rx(PI / 2) * sca(r));
    cyl(O, .97, .063, c, count * 2);
    for (int i = 0; i < count; i++) {
        Hold t(Z * .064, rz(tau * i / count));
        rhomb(Y * .51, X * .194, Y * .47, .162, m, IVORY);
    }
    stud(Z * .125, .235, c);
}
void onion(V base, float radius, float height, int mat, int sides = 48, int bands = 14, float spread = 0,
           float turn = 0, int rib = 0) {
    Hold q(base, rz(turn));
    auto curve = [](float t) {
        float k = 1 - t;
        return V{.847f * k * k * k + 3 * 1.435f * k * k * t + 3 * .90f * k * t * t + .008f * t * t * t,
                 0, 1.53f * k * k * t + 2.42f * k * t * t + t * t * t};
    };
    auto pos = [&](float u, float t) {
        V c = curve(t);
        return pol(u, radius * c.x, c.z * height);
    };
    auto normal = [&](float u, float t) {
        V d = curve(t + .0002) - curve(t - .0002);
        return norm(pol(u, d.z * height, -d.x * radius));
    };
    for (int j = 0; j < sides; j++) {
        float a = tau * j / sides, b = tau * (j + 1) / sides;
        V p = pol((a + b) * .5f, radius * spread);
        float offset = spread * radius * .28f * cosf((j / 4) * 2.4);
        p.z += offset;
        V A = pos(a, 0) + p, B = pos(b, 0) + p, nA = normal(a, 0), nB = normal(b, 0);
        vector<V> line{A};
        for (int i = 1; i <= bands; i++) {
            float t = float(i) / bands;
            V C = pos(b, t) + p, D = pos(a, t) + p, nC = normal(b, t), nD = normal(a, t);
            g.quad(A, B, C, D, nA, nB, nC, nD, mat);
            if (spread > .001) {
                V u = pol(a, -.014 * radius);
                g.quad(A, D, D + u, A + u, BRASS);
            }
            A = D;
            B = C;
            nA = nD;
            nB = nC;
            line.push_back(A);
        }
        if (rib && j % rib == 0)
            tube(line, radius * .0046f, BRASS, 5);
    }
}
void finial(V p, float r, int mat = GOLD, int lod = 1) {
    Hold q(p, sca(r));
    lathe(O, {{1, 0}, {.78, .51}, {.358, .78}, {.19, .86}, {.09, 3.03}, {.0, 3.38}}, mat, lod ? 16 : 9);
    for (int j = 0; j < 3; j++)
        ball(Z * (1.02 + .62 * j), .34 - .065 * j, mat, lod ? 12 : 7);
}
void kiosk(V p, float r, int wall, int dome, int n = 8, int lod = 1) {
    Hold t(p, rz(PI / n) * sca(r));
    cyl(O, 1.13, .13, wall, n, false);
    cone(Z * .12, 1.18, 1, .173, GOLD, n, false);
    for (int k = 0; k < n; k++) {
        V v = pol(tau * k / n, .878, .28);
        cyl(v, .098, 1.184, wall, 8);
        if (lod) {
            cone(v + Z * .87, .09, .225, .266, wall, 8);
            cyl(v + Z * .12, .13, .09, BRASS, 8);
        }
    }
    cyl(Z * 1.397, 1.07, .18, wall, n, false);
    cone(Z * 1.55, 1.31, 1, .173, BRASS, n, false);
    cyl(Z * 1.712, .956, .17, wall, n, false);
    onion(Z * 1.86, .94, 1.19, dome, lod ? 32 : 16, lod ? 10 : 5);
    finial(Z * 2.93, .18, GOLD, 0);
}
void bevelRect(V org, float w, float d, float h, float cut, int m) {
    V shape[8] = {{-w / 2 + cut, -d / 2, 0}, {w / 2 - cut, -d / 2, 0}, {w / 2, -d / 2 + cut, 0},
                  {w / 2, d / 2 - cut, 0},   {w / 2 - cut, d / 2, 0},  {-w / 2 + cut, d / 2, 0},
                  {-w / 2, d / 2 - cut, 0},  {-w / 2, -d / 2 + cut, 0}};
    for (int k = 0; k < 8; k++) {
        V a = org + shape[k], b = org + shape[(k + 1) % 8];
        g.quad(a, b, b + Z * h, a + Z * h, m);
        g.tri(a + Z * h, b + Z * h, org + Z * h, m);
        g.tri(a, b, org, m);
    }
}
void flock(V p, float span, float t, float speed, int count, int seed = 891) {
    Rnd r{unsigned(seed)};
    for (int i = 0; i < count; i++) {
        float w = r(.054, .111) * span, ph = r(0, 6), up = sin(t * 1.64f + ph);
        V b =
            p + V{speed * t + r(-2.5, 2.5), r(-1.38, 1.38) + .19f * t, r(-.52, .67) + up * .23f} * span;
        float beat = t * r(7.31, 11.84) + ph;
        Hold z(b, rz(speed > 0 ? .18 : PI - .18) * rx(.31 * up) * sca(w));
        orb(O, V{.41, .088, .128}, BRONZE, 7, 4);
        ball(X * .29 + Z * .09, .108, GOLD, 6);
        g.tri(-X * .29, -X * .614 + Y * .18, -X * .614 - Y * .18, BRASS);
        for (int s : {-1, 1}) {
            V m = V{.162f, s * (.51f - .121f * sq(cosf(beat))), .441f * cosf(beat)};
            V e = m + V{-.263f, s * (.43f - .091f * sq(cosf(beat - 1))), .47f * cosf(beat - 1)};
            g.quad(X * .17, m, m - X * .43f, -X * .17, BRASS);
            g.tri(m, m - X * .43, e, GOLDLEAF);
            for (int j = 0; j < 4; j++)
                g.tri(m - X * (.42 - .06 * j), m - X * (.16 - .04 * j),
                      e - Y * .036 * s * j - X * .088 * j, BRONZE);
        }
    }
}
