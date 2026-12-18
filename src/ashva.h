#pragma once
#include "craft.h"
namespace ashva {
// Elliptical sections swept down the sculpture. The lean is measured from +X in the sagittal plane.
struct Rib {
    float x, z, halfWidth, halfDepth, lean;
};
struct Slice {
    V c, u, v;
};
Slice slice(Rib a) {
    return {V{a.x, 0, a.z}, Y * a.halfWidth, ry(-a.lean) * Z * a.halfDepth};
}
V spline(V a, V b, V c, V d, float s) {
    return b + .5f * s * ((c - a) + s * ((2 * a - 5 * b + 4 * c - d) + s * (3 * (b - c) + d - a)));
}
void cast(initializer_list<Rib> profiles, int m, int n = 18, int steps = 3) {
    vector<Slice> r;
    for (auto a : profiles)
        r.push_back(slice(a));
    vector<Slice> rows;
    for (int j = 0; j < (int)r.size() - 1; j++) {
        auto a = r[max(0, j - 1)], b = r[j], c = r[j + 1], d = r[min((int)r.size() - 1, j + 2)];
        for (int k = 0; k < steps; k++) {
            float t = k / float(steps);
            rows.push_back({spline(a.c, b.c, c.c, d.c, t), spline(a.u, b.u, c.u, d.u, t),
                            spline(a.v, b.v, c.v, d.v, t)});
        }
    }
    rows.push_back(r.back());
    V last[48], lw[48], cur[48], wn[48];
    for (int j = 0; j < (int)rows.size(); j++) {
        auto a = rows[max(0, j - 1)], b = rows[j], c = rows[min((int)rows.size() - 1, j + 1)];
        for (int i = 0; i < n; i++) {
            float co = cosf(tau * i / n), si = sinf(tau * i / n);
            cur[i] = b.c + b.u * co + b.v * si;
            V t = c.c - a.c + (c.u - a.u) * co + (c.v - a.v) * si;
            wn[i] = norm(cross(b.v * co - b.u * si, t));
        }
        if (j)
            for (int i = 0; i < n; i++) {
                int k = (i + 1) % n;
                g.quad(last[i], last[k], cur[k], cur[i], lw[i], lw[k], wn[k], wn[i], m);
            }
        for (int i = 0; i < n; i++) {
            lw[i] = wn[i];
            last[i] = cur[i];
        }
    }
}
V bezier(V a, V b, V c, V d, float s) {
    float t = 1 - s;
    return a * (t * t * t) + b * (3 * t * t * s) + c * (3 * t * s * s) + d * (s * s * s);
}
void reins(V a, V b, V c, V d, float r, int metal, int turns = 17) {
    vector<V> v;
    for (int i = 0; i <= turns; i++)
        v.push_back(bezier(a, b, c, d, i / float(turns)));
    tube(v, r, metal, 6);
}
void teardrop(V a, V b, float width, float depth, int m, int n = 14) {
    Hold muscle(ler(a, b, .5), basis(b - a));
    orb(O, V{width, depth, len(b - a) * .579f}, m, n, n / 2 + 1);
}
void pin(V p, float r, int side, bool ornate = false) {
    Hold stud1(p, rx(-side * PI / 2));
    bezel(-Z * r * .73, r, r * .731, BRONZE, .117 * r, GOLD, 18);
    ring(O, .81 * r, .132 * r, .063 * r, BRASS, 18);
    if (ornate) {
        star(Z * (r * .042), r * .751f, r * .436f, 12, GOLD, BRASS);
        orb(Z * (r * .091), V{r * .278f, r * .278f, r * .176f}, RUBY, 10, 5);
    } else {
        bezel(Z * .012 * r, .474 * r, .13 * r, GOLD, .056 * r, BRASS, 9);
    }
}
void flank(int brass, int accent, int res) {
    cast({{-1.063, 1.562, .006, .014, 0},
          {-1.028, 1.57, .126, .184, 0},
          {-.921, 1.523, .267, .314, 0},
          {-.737, 1.496, .354, .387, 0},
          {-.571, 1.469, .351, .382, 0},
          {-.334, 1.438, .318, .363, 0},
          {-.072, 1.429, .354, .402, 0},
          {.123, 1.446, .38, .432, 0},
          {.386, 1.493, .362, .43, .06},
          {.618, 1.552, .329, .367, .073},
          {.806, 1.581, .226, .29, .112},
          {.913, 1.61, .109, .187, .092},
          {.941, 1.648, .008, .013, 0}},
         brass, 24, res);
    cast({{.554, 1.536, .139, .11, 1.414},
          {.591, 1.701, .265, .307, 1.311},
          {.688, 1.918, .274, .312, 1.197},
          {.793, 2.136, .213, .302, 1.092},
          {.914, 2.319, .179, .237, .819},
          {1.061, 2.427, .137, .198, .51},
          {1.183, 2.492, .119, .125, .388},
          {1.253, 2.475, .087, .064, .164},
          {1.297, 2.438, .004, .008, 0}},
         brass, 18, res);
    // Scalloped cast mane. Each lock has a different bend and a chased edge.
    for (int i = 0; i < 20; i++) {
        float u = i / 19.f;
        V root = bezier(V{.375, 0, 1.896}, V{.452, 0, 2.354}, V{.913, 0, 2.699}, V{1.167, 0, 2.59}, u);
        V a = root - X * (.109f + .069f * sinf(u * PI)) + Z * (.079f + .012f * (i % 3));
        V b = root + V{-.332f - .085f * sinf(PI * u), -.024f, .032f - .066f * (i % 2)};
        V end = b + V{-.128f + .084f * u, .008f, -.207f - .059f * cosf(i * .517f)};
        V old;
        for (int j = 0; j <= 9; j++) {
            float s = j / 9.f;
            V q = bezier(root, a, b, end, s);
            float r = .098f * (1 - s) * (.746f + .243f * sinf(s * PI));
            if (j) {
                Hold h(old, basis(q - old));
                cone(O, .01 + r, .001 + r, len(q - old), i % 2 == 0 ? BRONZE : WALNUT, 7);
            }
            old = q;
        }
        for (int side : {-1, 1}) {
            V v = Y * side * .064;
            reins(root + v, a + v * .906, b + v * .434, end, .0075, BRASS, 9);
        }
    }
    // Collar and girth plate
    for (int s : {-1, 1}) {
        V p{.417f, s * .394f, 1.524};
        V end{.949f, .066f * s, 1.612f};
        reins(V{.263f, s * .033f, 1.927f}, V{.249f, s * .324f, 1.921f}, p + Z * .231, p, .034, BRONZE);
        reins(p, p + V{.379f, s * .017f, -.193f}, end + V{.031f, .222f * s, -.142f}, end, .048, accent);
        reins(p + Z * .038, p + V{.379f, s * .017f, -.151f}, end + V{.031f, .222f * s, -.104f},
              end + Z * .04, .014, GOLD);
        for (int i = 1; i < 6; i++) {
            V q = bezier(p, p + V{.379f, s * .017f, -.193f}, end + V{.031f, .222f * s, -.142f}, end,
                         i / 6.f);
            ball(q + Y * s * .04, .021, GOLD, 8);
        }
        pin(p + Y * .032 * s, .135, s, true);
        reins(V{-.752f, .318f * s, 1.631}, V{-.433f, .392f * s, 1.414}, V{.049f, .49f * s, 1.343}, p,
              .014, GOLD);
        for (float x : {-.139f, -.031f}) {
            vector<V> line;
            for (int k = 0; k <= 18; k++)
                line.push_back(V{x, s * .374f * sinf(PI * k / 18), 1.439f + .412f * cosf(PI * k / 18)});
            tube(line, .016, BRASS, 5);
        }
    }
    V old;
    for (int i = 0; i <= 56; i++) {
        float a = PI * i / 28;
        V x{-.086f, .378f * cosf(a * 2), 1.441f + .417f * sinf(a * 2)};
        if (i) {
            g.quad(old - X * .054, x - X * .054, x + X * .054, old + X * .054, accent);
            if (i % 2 == 0)
                rod(old - X * .054, old + X * .054, .007, BRASS, 5);
            if (i % 4 == 0)
                ball(x, .016, GOLD, 7);
        }
        old = x;
    }
    ball(V{.947, 0, 1.554}, .073, BRASS, 10);
}
void head(int metal, int accent, int res) {
    cast({{-.234, .009, .009, .021, 0},
          {-.168, -.004, .121, .137, 0},
          {-.058, -.014, .161, .202, 0},
          {.069, -.032, .163, .206, 0},
          {.187, .003, .113, .143, 0},
          {.317, .029, .093, .115, 0},
          {.428, .042, .116, .124, 0},
          {.51, .065, .104, .092, .04},
          {.565, .054, .024, .049, .0},
          {.573, .061, .001, .001, 0}},
         metal, 20, res);
    cast({{.107, -.152, .067, .023, 0},
          {.213, -.123, .098, .065, .23},
          {.39, -.064, .081, .052, .19},
          {.493, -.053, .068, .051, .07},
          {.521, -.039, .005, .003, 0}},
         metal, 12, 2);
    for (int s : {-1, 1}) {
        orb(V{-.041f, .101f * s, -.047f}, V{.135, .081, .145}, metal, 14, 8);
        // Ears, eyelids, nostrils and lips
        {
            Hold h(V{-.093f, .078f * s, .127f}, rx(-s * .331) * ry(-.673));
            cone(O, .068, .036, .148, metal, 11);
            cone(Z * .147, .036, .001, .092, metal, 11);
            orb(X * .042 + Z * .104, V{.016, .041, .081}, BRONZE, 9, 5);
        }
        V eye{.072f, .162f * s, .063f};
        orb(eye, V{.049, .021, .037}, BRONZE, 13, 7);
        orb(eye + Y * .019 * s, V{.041, .027, .029}, BLACK, 12, 6);
        ball(eye + Y * .044 * s + Z * .013 + X * .014, .011, IVORY, 7);
        teardrop(eye + V{-.052f, .01f * s, .066f}, eye + V{.065f, .005f * s, .023f}, .016, .024, BRASS);
        V nose{.446f, .117f * s, .089f};
        orb(nose, V{.048, .016, .035}, BRONZE, 10, 6);
        orb(nose + Y * .009 * s, V{.029, .013, .024}, INK, 9, 5);
        reins(V{.334f, .077f * s, -.049f}, V{.388f, .109f * s, -.031f}, V{.467f, .101f * s, -.018f},
              V{.533f, .072f * s, -.016f}, .007, EBON, 10);
        V bit{.362f, .123f * s, .013f};
        pin(bit, .047, s, false);
        V cheek{-.021f, .179f * s, -.023f};
        pin(cheek, .046, s, true);
        rod(cheek, bit, .013, BRASS, 6);
        reins(cheek, cheek - Z * .118, V{.036f, .094f * s, -.239f}, V{.029, 0, -.231}, .013, accent);
        reins(cheek, cheek + Z * .161, V{-.051f, .106f * s, .194f}, V{-.046, 0, .21}, .016, GOLD, 11);
    }
    for (float q : {.307f, .343f}) {
        vector<V> strap;
        for (int i = 0; i <= 20; i++)
            strap.push_back(V{q, .11f * cosf(PI * i / 10), .009f + .162f * sinf(PI * i / 10)});
        tube(strap, .013, BRASS, 6);
    }
    teardrop(V{-.089, 0, .199}, V{.314, 0, .157}, .026, .017, BRASS);
    pin(V{.03, 0, .193}, .038, 1);
    // Brow plume
    for (int j = -1; j <= 1; j++) {
        V top{-.273f, .078f * j, .411f - .057f * abs(j)};
        teardrop(V{-.14, 0, .167}, top, .046, .049, accent, 10);
        rod(V{-.111, 0, .183}, top, .007, BRASS, 5);
    }
}
void legSection(V a, V b, float r, float R, int m, int n = 11) {
    Hold axis(a, basis(b - a));
    cone(O, r, R, len(b - a), m, n, true);
}
void shoe(V p, int mat, float incline) {
    Hold q(p, ry(incline));
    orb(V{-.009, 0, .033}, V{.073, .063, .063}, BRONZE, 10, 6);
    {
        Hold edge(O, sca(1));
        cone(-Z * .062, .098, .073, .106, mat, 11);
    }
    ring(-Z * .066, .093, .018, .012, GOLD, 13);
}
void limb(V a, V b, V c, V end, int side, int metal, bool back, float bend = 0) {
    teardrop(a, b, back ? .134 : .111, back ? .142 : .132, metal);
    legSection(a, b, back ? .172 : .131, .063, metal);
    teardrop(ler(a, b, .347), b, .086, .09, metal);
    orb(b, V{.082, .073, .096}, metal, 12, 6);
    pin(b + Y * .062 * side, .043, side, false);
    legSection(b, c, .059, .041, BRONZE);
    teardrop(b, c, .05, .051, metal, 10);
    V d = norm(c - b);
    for (int k = 0; k < 3; k++) {
        V q = b + d * (.111 + k * .032);
        rod(q, q + d * .017, .064 - .003 * k, k == 1 ? BRONZE : GOLD, 9);
    }
    orb(c, V{.062, .062, .077}, metal, 10, 6);
    legSection(c, end, .047, .058, metal, 9);
    shoe(end, BRONZE, bend);
}
void horse(float rise, float phase, int id, int level = 1) {
    int metal = (id % 3) ? BRASS : DARKGOLD;
    int accent = id % 2 ? TEAL : WINE;
    float tilt = .179f + .493f * rise + .037f * cosf(phase);
    V axis{-.743, 0, 1.507};
    V pos{-.594f - .152f * rise, 0, 1.412f + .118f * rise + .028f * sinf(phase)};
    M body = ry(-tilt);
    auto local = [&](V p) { return pos + body * (p - axis); };
    {
        Hold torso(pos - body * axis, body);
        flank(metal, accent, level > 0 ? 3 : 2);
        M chin = rz(.083f * sinf(phase)) *
                 ry(.819f + tilt * .931f + .131f * sinf(1.727f * phase + .527f * rise));
        V poll{1.217, 0, 2.464};
        {
            Hold h(poll, chin);
            head(metal, accent, level > 0 ? 3 : 2);
        }
        for (int s : {-1, 1}) {
            V bit = poll + chin * V{.361f, .131f * s, .016};
            V q{.419, .414f * s, 1.53};
            reins(bit, bit + V{-.226f, .12f * s, -.391f}, q + V{.324f, .038f * s, .131f}, q, .012,
                  BRONZE);
            reins(bit, bit + V{-.196f, .141f * s, -.503f}, q + V{.302f, .049f * s, .008f}, q, .008,
                  GOLD);
        }
    }
    V tail = local(V{-1.029, 0, 1.663});
    for (int i = 0; i < 17; i++) {
        float v = i / 16.f;
        V a = tail + V{-.441f, .113f * cosf(PI * v), .013f + v * .238f};
        V b = tail + V{-.469f - .365f * v, .171f * sinf(PI * v), -1.026f + .23f * rise};
        V c = tail + V{-1.111f - .092f * v + .088f * cosf(phase), .095f * sinf(3.76f * v),
                       -.679f - .058f * v + .019f * sinf(2.67f * v + phase)};
        V last = tail;
        for (int n = 1; n <= 15; n++) {
            float t = n / 15.f;
            V pt = bezier(tail, a, b, c, t);
            legSection(last, pt, .051f * (1 - .80f * t), .049f * (1 - .966f * t),
                       i % 4 ? WALNUT : BRONZE, 6);
            last = pt;
        }
        if (i % 2 == 0)
            reins(tail + Z * .054, a + Z * .04, b - X * .057, c, .008, BRASS, 12);
    }
    for (int s : {-1, 1}) {
        // Hind limbs stay planted while the brass flank rocks up from the axle.
        V hip = local(V{-.732f, .191f * s, 1.508});
        V top = local(V{-.669f, .158f * s, 1.633});
        V foot{-.647f + .244f * s, .239f * s, .066f};
        V pastern = foot + V{-.093, 0, .156};
        V hock = ler(pastern, hip, .381f) + V{-.107, 0, .018};
        V stifle = ler(hock, hip, .544f) + V{.273, 0, .021};
        {
            Hold haunch(hip + Z * .018, body * ry(.367));
            orb(V{.037f, .008f * s, -.022f}, V{.348, .198, .397}, metal, 22, 13);
        }
        teardrop(top, stifle, .19, .257, metal, 18);
        teardrop(hip + X * .086, stifle + X * .091, .138, .126, metal, 14);
        legSection(hip, stifle, .207, .129, metal);
        orb(stifle, V{.158, .167, .153}, metal, 14, 8);
        limb(stifle, hock, pastern, foot, s, metal, true);
        pin(hip + Y * (.21f * s), .106, s, true);
        V shoulder = local(V{.627f, s * .211f, 1.617});
        V elbow = local(V{.542f, s * .241f, 1.283});
        V upper = local(V{.44f, s * .163f, 1.791});
        teardrop(upper, elbow, .17, .192, metal, 17);
        teardrop(shoulder, elbow, .159, .141, metal, 14);
        float forward = s > 0 ? .391f : -.191f;
        float beat = sinf(phase + s * 1.33f);
        float lift = .114f + rise * .864f + forward + beat * .143f;
        V knee = elbow + ry(-lift) * V{.307f, .047f * s, -.456f};
        float angle = (s < 0 ? .841f : -.19f) + .267f * beat + .278f * rise;
        V ankle = knee + ry(angle) * V{.101f, -.023f * s, -.379f};
        V hoof = ankle + ry(angle) * V{.061f, 0, -.199f};
        orb(elbow, V{.137, .139, .137}, metal, 13, 7);
        limb(elbow, knee, ankle, hoof, s, metal, false, angle + .361f);
    }
}
} // namespace ashva
