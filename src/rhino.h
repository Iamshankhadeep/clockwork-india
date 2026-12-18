#pragma once
#include "craft.h"
namespace brahma {
struct Form {
    vector<F> hull;
    F at(float t) {
        auto P = [&](int i) { return hull[clamp(i, 0, int(hull.size() - 1))]; };
        float k = sat(t) * (hull.size() - 1);
        int i = int(k);
        float u = k - i;
        F a = P(i - 1), b = P(i), c = P(i + 1), d = P(i + 2);
        return b + .5f * u * ((c - a) + u * ((2 * a - 5 * b + 4 * c - d) + u * (3 * (b - c) + d - a)));
    }
    V pos(float t, float theta, float plus = 0) {
        F f = at(t);
        float sn = sinf(theta);
        return V{f.x, (f.w + plus) * cosf(theta) * (1 - .077f * sn),
                 .5f * (f.y + f.z) + (.5f * (f.z - f.y) + plus) * sn};
    }
    V normal(float t, float u) {
        return norm(cross(pos(t, u + .002) - pos(t, u - .002), pos(t + .001, u) - pos(t - .001, u)));
    }
    void build(int surface, int m = 42, int n = 58) {
        vector<V> row(m + 1), normals(m + 1);
        for (int j = 0; j <= n; j++) {
            float v = j / float(n);
            V old = O, left = O, n0 = Z, n1 = Z;
            for (int i = 0; i <= m; i++) {
                float u = tau * i / m;
                V p = pos(v, u), a = normal(v, u);
                if (j && i)
                    g.quad(old, row[i], p, left, n0, normals[i], a, n1, surface);
                old = row[i];
                left = p;
                n0 = normals[i];
                n1 = a;
                row[i] = p;
                normals[i] = a;
            }
        }
    }
    void seam(float start, float dip, float w, int mat, bool studs) {
        vector<V> line;
        for (int j = 0; j <= 80; j++) {
            float u = tau * j / 80;
            V p = pos(start + dip * (.748 - .753 * sinf(u) - .332 * cosf(2 * u)), u, .003);
            line.push_back(p);
            if (studs && j % 2 == 0)
                ball(p + X * (w * 1.23), .009, GOLD, 7);
        }
        tube(line, w, mat, 9);
    }
};
void taper(V a, V b, float r, float s, int mat, int sides = 14) {
    Hold z(a, basis(b - a));
    cone(O, r, s, len(b - a), mat, sides);
}
void limb(int side, int front, float time, int m, float bob) {
    float period = 1.68;
    float u = fmodf(time / period + (side > 0 ? .5 : 0) + (front > 0 ? .222 : 0) + 10, 1);
    float stance = .611, stride = .67 * period * stance;
    float f = sat((u - stance) / (1 - stance));
    float swing = stride * (.5 - u / stance);
    if (u > stance)
        swing = stride * (-.5 + sm(.0, 1, f)) - .089f * sinf(tau * f);
    float lift = .177 * sq(sinf(PI * f));
    float x = front > 0 ? .689 : -.746;
    V foot{x + swing + .077f * front, side * .324f, .124f + lift};
    float waterline = (.019f - g.p.z) / g.m.columns[2].z;
    float dx = min(0.f, stride * (1.f - u / stance)) + .089f * sinf(tau * f);
    V pool = foot + Z * (waterline - foot.z);
    if (u > stance)
        pool.x = x - stride * .5 + .077f * front + dx - .089f * sinf(tau * f);
    for (int i = 0; i < 3; i++) {
        float age = u * period - i * .16f;
        if (age <= .006)
            continue;
        float w = .027f * sm(0, .174, age) * sm(1.668, .588, age);
        V a = pool - Z * .003;
        ring(a, .144 + age * .319, w, .007, MIRROR, 52, .003, RIVER, 5.726, time * .262 + i * 2.21);
        ring(a, .127 + age * .319, w * .44, .006, RIVER, 34, .002, BRASS, 1.14, i * 1.7 - time * .065);
    }
    V hip{x, .259f * side, .992f + bob};
    V knee = ler(hip, foot, .619) + X * (front * (.067 - .174 * sin(PI * f)) - .08);
    orb(hip, V{front > 0 ? .318f : .371f, .248, .412}, m, 26, 17);
    taper(hip, knee, .293, .126, m, 19);
    orb(knee, V{.149, .143, .167}, m, 22, 12);
    taper(knee, foot, .124, .145, m, 16);
    {
        Hold cuff(ler(foot, knee, .49), basis(knee - foot));
        bezel(O, .138, .044, BRASS, .009, GOLD, 23);
        torus(Z * .038, .138, .007, BRONZE, 22, 5);
    }
    orb(foot, V{.183, .155, .119}, m, 24, 14);
    for (int j = -1; j <= 1; j++) {
        V q = foot + V{.136f - .042f * abs(j), .082f * j, -.043f};
        orb(q, V{.057, .054, .052}, BRASS, 14, 8);
    }
    V p = hip + Y * (.295f * side) + Z * .066f;
    {
        Hold joint(p, rx(-side * PI / 2) * sca(front > 0 ? .186 : .152));
        bezel(-Z * .371, .991, .412, BRONZE, .024, GOLD);
        gear(Z * .037, .809, 19, .074, side * time * 1.14, BRASS, GOLD, 8, .24, 1);
        torus(Z * .127, .913, .038, GOLDLEAF, 32, 7);
        bezel(Z * .126, .299, .127, DARKGOLD, .04, BRASS, 20);
        stud(Z * .245, .168, STEEL);
    }
}
void skull(float t, int m, bool calf) {
    Form head{{F{-.28, -.175, .361, .053}, F{-.192, -.226, .4, .202}, F{-.025, -.25, .383, .321},
               F{.163, -.281, .32, .306}, F{.327, -.347, .268, .252}, F{.508, -.412, .169, .179},
               F{.708, -.447, .181, .179}, F{.842, -.443, .092, .196}, F{.911, -.331, -.062, .17},
               F{.916, -.249, -.142, .086}, F{.889, -.19, -.171, .018}}};
    head.build(m, 42, 44);
    head.seam(.252, -.028, .021, BRONZE, true);
    head.seam(.269, -.028, .009, BRASS, false);
    for (int k : {-1, 1}) {
        Hold s(O, scale(1, k, 1));
        // A fluted leaf ear with a folded metal rim
        {
            Hold e(V{-.026, .191, .303},
                   rz(.123 + .088 * sin(t * 4.7)) * rx(-.487 + .094 * sinf(1.945 * t)) * ry(-.34));
            vector<V> mid;
            auto pt = [](float f, float a) {
                float w = .016 + .069 * powf(max(0.f, sinf(PI * f)), .739);
                return V{-.045f * sinf(PI * f) + .067f * sq(a), w * a, f * .248f};
            };
            for (int i = 0; i < 15; i++)
                for (int j = -6; j < 6; j++) {
                    float a = i / 15.f, b = (i + 1) / 15.f, c = j / 6.f, d = (j + 1) / 6.f;
                    g.quad(pt(a, c), pt(b, c), pt(b, d), pt(a, d), abs(j) > 4 ? BRASS : ENAMEL);
                }
            for (int l : {-1, 1}) {
                vector<V> p;
                for (int i = 0; i <= 15; i++)
                    p.push_back(pt(i / 15.f, l));
                tube(p, .012, GOLDLEAF, 6);
            }
            rod(O, .067 * X + Z * .244, .018, BRONZE);
        }
        V eye{.29, .253, .104};
        orb(eye, V{.097, .035, .065}, DARKGOLD, 24, 12);
        orb(eye + Y * .025, V{.048, .039, .035}, NIGHT, 18, 11);
        ball(eye + X * .013 + Y * .06, .0135, AMBER, 10);
        tube({eye - X * .099 + Z * .04, eye - X * .038 + Z * .059 + Y * .029,
              eye + X * .058 + Z * .042 + Y * .019, eye + X * .107 + Z * .006},
             .015, BRASS);
        tube({V{.39, .199, .073}, V{.49, .174, .01}, V{.629, .18, -.103}, V{.76, .186, -.109}}, .011,
             BRASS);
        orb(V{.825, .158, -.119}, V{.086, .049, .052}, BRONZE, 17, 10);
        orb(V{.842, .199, -.109}, V{.042, .014, .026}, NIGHT, 12, 6);
        tube({V{.58, .136, -.341}, V{.69, .141, -.325}, V{.78, .181, -.289}, V{.85, .187, -.266},
              V{.918, .164, -.267}, V{.945, .01, -.27}},
             .009, NIGHT, 7);
        for (int j = 0; j < 8; j++)
            ball(V{.182f + .073f * cosf(j * .78), .296f, -.137f + .071f * sinf(j * .78)}, .008, BRASS,
                 7);
    }
    if (!calf) {
        Hold z(V{.683, 0, .102}, ry(-.091));
        bezel(O, .144, .061, BRASS, .012, GOLD, 31);
        // Single swept horn with ribbed polished base
        V a = O;
        for (int j = 0; j < 22; j++) {
            float q = j / 22.f, r = (j + 1) / 22.f;
            V b = Z * .439 * r - X * (.098 * r * r);
            taper(a, b, .133 * powf(1 - q, 1.39) + .003, .133 * powf(1 - r, 1.39) + .003,
                  j < 6 && j % 2 ? GOLD : IVORY, 24);
            a = b;
        }
    }
}
void greatRhino(V centre, float a, float size, float time, bool calf = false) {
    Hold t(centre, rz(a) * sca(size));
    float step = time * tau / 1.68;
    float bob = .024 * sinf(2 * step);
    int metal = calf ? STEEL : SLATE;
    for (int j : {-1, 1})
        for (int s : {-1, 1})
            limb(j, s, time, metal, bob);
    Hold torso(Z * bob, ry(.011 * sinf(step)));
    Form hide{{F{-1.22, .911, 1.1, .044}, F{-1.158, .681, 1.34, .273}, F{-.973, .609, 1.516, .426},
               F{-.723, .532, 1.631, .484}, F{-.504, .496, 1.562, .482}, F{-.267, .46, 1.541, .532},
               F{-.003, .468, 1.572, .56}, F{.237, .486, 1.661, .561}, F{.424, .501, 1.744, .508},
               F{.651, .522, 1.826, .482}, F{.773, .55, 1.791, .451}, F{.974, .633, 1.562, .393},
               F{1.159, .757, 1.439, .324}, F{1.21, .859, 1.251, .201}, F{1.25, .913, 1.051, .062}}};
    hide.build(metal, 64, 92);
    for (auto seam :
         vector<pair<float, float>>{{.243, .105}, {.561, -.087}, {.72, .071}, {.803, .071}}) {
        hide.seam(seam.first, seam.second, .022, BRONZE, false);
        hide.seam(seam.first + .008, seam.second, .011, BRASS, true);
    }
    if (!calf)
        for (int side : {-1, 1}) {
            for (int j = 0; j < 15; j++)
                for (int i = 0; i < 9; i++) {
                    float k = .354f + .012f * i + .006f * (j % 2);
                    float a = side == 1 ? -.262 + .089 * j : PI + .262 - .089 * j;
                    V v = hide.pos(k, a, .0);
                    ball(v, .013, j % 4 == 0 && i % 3 == 0 ? BRASS : RAIL, 7);
                }
        }
    {
        Hold head(V{1.107, .0, 1.112}, rz(.073 * sinf(tau * time * .28f) - .104) *
                                           ry(.323 + .074 * sinf(step) - .294 * sm(1.146, 3.219, time) +
                                              .137 * sm(4.06, 5.473, time)));
        skull(time, metal, calf);
    }
    V t0{-1.091, .015, 1.361}, t1{-1.236f, .054f * sinf(2.17 * time), 1.001f},
        t2{-1.247f, .106f * sinf(2.17 * time - .78), .675};
    tube({t0, V{-1.204, 0, 1.222}, t1, t2}, .022, CHAIN, 7);
    taper(t2, t2 - Z * .133, .039, .01, BRONZE, 9);
}
} // namespace brahma
