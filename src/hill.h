#pragma once
#include "craft.h"
float noise2(float x, float y, float seed = 0) {
    int i = int(floorf(x)), j = int(floorf(y));
    x = sm(0, 1, x - i);
    y = sm(0, 1, y - j);
    auto h = [seed](int x, int y) {
        return (hash32(x * 56719 + y * 104729 + int(4141 * seed)) >> 8) * 5.96046448e-8f;
    };
    return ler(ler(h(i, j), h(i + 1, j), x), ler(h(i, j + 1), h(i + 1, j + 1), x), y);
}
float fb(float x, float y, int seed = 1, int oct = 5) {
    float n = 0;
    for (int i = 0; i < oct; i++) {
        n += ldexpf(noise2(x, y, seed + i), -1 - i);
        float e = x;
        x = 1.778 * x - .972 * y;
        y = 1.778 * y + .972 * e;
    }
    return n;
}
template <class H, class C>
void terrain(int nx, int ny, float xmin, float xmax, float ymin, float ymax, H height, C paint,
             bool smooth = false) {
    vector<V> previous(nx + 1), normal(nx + 1);
    for (int j = 0; j <= ny; j++) {
        V left = O, corner = O, na = Z, nb = Z;
        for (int i = 0; i <= nx; i++) {
            float x = ler(xmin, xmax, float(i) / nx), y = ler(ymin, ymax, float(j) / ny);
            V px{x, y, height(x, y)}, nn = Z, last = previous[i], nl = normal[i];
            if (smooth) {
                float step = .38 * (xmax - xmin) / nx;
                nn = norm(V{height(x - step, y) - height(x + step, y),
                            height(x, y - step) - height(x, y + step), 2 * step});
            }
            if (i && j) {
                int m = paint(x, y, px.z);
                if (smooth)
                    g.quad(corner, last, px, left, nb, nl, nn, na, m);
                else
                    g.quad(corner, last, px, left, m);
            }
            corner = last;
            left = px;
            previous[i] = px;
            nb = nl;
            na = nn;
            normal[i] = nn;
        }
    }
}
void aravalli() {
    auto ground = [](float x, float y) {
        return (.761f + 6.47f * fb(x * .164f, y * .16f, 88) + 1.63f * sq(sinf(.311f * x))) *
                   sm(11.5, 19, y) +
               sm(17, 38, y) * (3 + 4.7 * fb(x * .24, y * .26, 79));
    };
    terrain(302, 92, -52, 52, 11.5, 51, ground,
            [](float x, float y, float) { return noise2(x * .56, y * .56) < .57 ? MOSS : STONE; });
    Rnd r{1788};
    for (int i = 0; i < 1257; i++) {
        float x = r(-30, 30), y = r(12, 29);
        vegetation(V{x, y, ground(x, y) - .18f}, r(.44, 1.38), i % 3 ? LEAF : GREEN);
    }
    V a;
    for (int i = -40; i <= 40; i++) {
        float x = i * .737, y = 16.71 + 1.38 * sinf(.33 * x) + 1.25 * sinf(.57 * x);
        V v{x, y, ground(x, y) + 1.037f};
        if (i > -40) {
            V m = a - Z * 2.26, n = v - Z * 2.26;
            g.quad(m, n, v, a, TAN);
            bar(a, v, .41, .146, CREAM);
            for (int j = 0; j < 3; j++)
                box(ler(a, v, j / 3.f) + Z * .146, V{.164, .273, .229}, ROSE);
        }
        if (i % 4 == 0) {
            cyl(v - Z * 2.63, .57, 3.11, TAN, 12, false);
            bezel(v + Z * .434, .632, .19, BRICK, .028, IVORY, 12);
            if (i % 8 == 0)
                kiosk(v + Z * .619, .351, CREAM, BRICK, 8, 0);
        }
        a = v;
    }
    for (int j = 0; j < 19; j++) {
        float x = 7 + j * .58, y = 22.27 + sin(j * .31), h = ground(x, y);
        slab(x, y, h - 1.931, 1.014, 1.081, 3.81, TAN);
        slab(x, y, h + 1.864, 1.105, 1.14, .168, CREAM);
        if (j % 3 == 0)
            kiosk(V{x, y, h + 1.983f}, .513, ROSE, BRICK, 8, 0);
        for (int k : {-1, 1})
            slab(x + .192 * k, y - .545, h + 1.229, .186, .062, .389, DIM);
    }
}
