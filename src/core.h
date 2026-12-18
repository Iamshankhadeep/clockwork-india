#pragma once
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <array>
#include <string>
#include <algorithm>
#include <vector>
#include <chrono>
#include <map>
#include <random>
#include <fstream>
#include <cassert>
#include <simd/simd.h>
#include <stdexcept>
#include "inputs.h"
using namespace std;

bool makingCover = false;
bool offlineDemo = false;

using V = simd_float3;
using F = simd_float4;
struct M {
    V columns[3];
    M(V a, V b, V c) {
        columns[0] = a;
        columns[1] = b;
        columns[2] = c;
    }
    V operator*(V v) const { return columns[0] * v.x + columns[1] * v.y + columns[2] * v.z; }
    M operator*(M b) const {
        return M{(*this) * b.columns[0], (*this) * b.columns[1], (*this) * b.columns[2]};
    }
};
const float PI = 3.14159265359f, tau = 2 * PI;
const V O = {0, 0, 0}, X = {1, 0, 0}, Y = {0, 1, 0}, Z = {0, 0, 1};
const M I = {X, Y, Z};
float sat(float x) {
    return max(0.f, min(1.f, x));
}
float sm(float a, float b, float x) {
    x = sat((x - a) / (b - a));
    return x * x * (3 - 2 * x);
}
float ease(float x) {
    x = sat(x);
    return x * x * x * (x * (x * 6 - 15) + 10);
}
float soft(float x) {
    return .45f * sat(x) + .55f * sm(0, 1, x);
}
float ler(float a, float b, float x) {
    return a + (b - a) * x;
}
V ler(V a, V b, float x) {
    return a + (b - a) * x;
}
float rad(float x) {
    return x * PI / 180.f;
}
V norm(V v) {
    return simd_normalize(v);
}
float len(V v) {
    return simd_length(v);
}
V cross(V a, V b) {
    return simd_cross(a, b);
}
float dot(V a, V b) {
    return simd_dot(a, b);
}
V pol(float a, float r = 1, float z = 0) {
    return V{r * cosf(a), r * sinf(a), z};
}
M rz(float a) {
    float c = cosf(a), s = sinf(a);
    return M{V{c, s, 0}, V{-s, c, 0}, Z};
}
M ry(float a) {
    float c = cosf(a), s = sinf(a);
    return M{V{c, 0, -s}, Y, V{s, 0, c}};
}
M rx(float a) {
    float c = cosf(a), s = sinf(a);
    return M{X, V{0, c, s}, V{0, -s, c}};
}
M scale(float x, float y, float z) {
    return M{X * x, Y * y, Z * z};
}
M sca(float x) {
    return scale(x, x, x);
}
M basis(V z) {
    z = norm(z);
    V x = norm(cross(fabs(z.z) > .99f ? Y : Z, z));
    return M{x, cross(z, x), z};
}
uint32_t hash32(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}
struct Rnd {
    uint32_t state;
    float u() {
        state = state * 1664525 + 1013904223;
        return (hash32(state) >> 8) * 5.96046448e-8f;
    }
    float operator()(float a = 0, float b = 1) { return ler(a, b, u()); }
    int pick(int n) { return int(u() * n); }
};
float T = 0, lt = 0;
// Layout is shared with the Metal Frame structure. Keep all fields aligned to 16 bytes.
struct Frame {
    F eye, right, up, forward;
    F light, haze, mix, fx, ctl, params;
    F other, point;
    F text, title, tint, sky;
};
Frame fr;
void camera(V eye, V target, float focal = 48, float lens = .12f, float fd = 0, float roll = 0) {
    V d = norm(target - eye);
    V x = norm(cross(d, Z));
    V y = cross(x, d);
    V r = x * cosf(rad(roll)) + y * sinf(rad(roll));
    fr.eye = F{eye.x, eye.y, eye.z, fd > 0 ? fd : len(target - eye)};
    fr.forward = F{d.x, d.y, d.z, 36.f / focal};
    fr.right = F{r.x, r.y, r.z, lens};
    V u = cross(r, d);
    fr.up = F{u.x, u.y, u.z, 0};
}
void orbit(V target, float radius, float angle, float elevation, float focal, float lens = .12f,
           float focusadjust = 0, float roll = 0) {
    V eye = target + pol(rad(angle - 90), radius * cosf(rad(elevation)), radius * sinf(rad(elevation)));
    camera(eye, target, focal, lens, radius + focusadjust, roll);
}
void sun(float azimuth, float alt, float power = 1, float width = .09f) {
    V s = pol(rad(azimuth), cosf(rad(alt)), sinf(rad(alt)));
    fr.light = F{s.x, s.y, s.z, power};
    fr.up.w = width;
}
enum {
    EBON = 1,
    BRONZE,
    GOLD,
    BRASS,
    DARKGOLD,
    STEEL,
    TEAL,
    WOOD,
    WALNUT,
    STONE,
    MARBLE,
    IVORY,
    RUBY,
    OXIDE,
    BLACK,
    GLASS,
    LAMP,
    WATER,
    COPPER,
    GREEN,
    RED,
    SLATE,
    ROOF,
    CREAM,
    JADE,
    AMBER,
    YELLOW,
    INK,
    TAN,
    PEARL,
    ROSE,
    PAPER,
    ENAMEL,
    SILVER,
    PLATINUM,
    SKIN,
    BLUE,
    GLOW,
    MOSS,
    SAND,
    RIVER,
    BRICK,
    CHALK,
    DIM,
    CHAIN,
    ORANGE,
    LEAF,
    NIGHT,
    FROST,
    WINE,
    MAP,
    LETTER,
    RAIL,
    GOLDLEAF,
    MIRROR,
    RELIEF,
    SEA,
    HIMALAYA,
    BEACON
};
struct Vertex {
    float x, y, z;
    uint32_t n;
};
struct Geom {
    vector<Vertex> vv;
    vector<uint32_t> mm;
    M m = I;
    V p = O;
    uint32_t tone = 0;
    void clear() {
        vv.clear();
        mm.clear();
        m = I;
        p = O;
        tone = 0;
    }
    V pos(V v) const { return m * v + p; }
    V dir(V v) const { return m * v; }
    uint32_t pack(V d) {
        V n = norm(dir(d));
        return uint32_t((n.x + 1) * 511.5f + .5f) | (uint32_t((n.y + 1) * 511.5f + .5f) << 10) |
               (uint32_t((n.z + 1) * 511.5f + .5f) << 20);
    }
    Vertex v(V q, uint32_t n) {
        V t = pos(q);
        return {t.x, t.y, t.z, n};
    }
    void tri(V a, V b, V c, int id) {
        V z = cross(b - a, c - a);
        if (dot(z, z) < 1.e-20f)
            return;
        auto k = pack(z);
        vv.push_back(v(a, k));
        vv.push_back(v(b, k));
        vv.push_back(v(c, k));
        mm.push_back(id | tone);
    }
    void tri(V a, V b, V c, V A, V B, V C, int id) {
        vv.push_back(v(a, pack(A)));
        vv.push_back(v(b, pack(B)));
        vv.push_back(v(c, pack(C)));
        mm.push_back(id | tone);
    }
    void quad(V a, V b, V c, V d, int id) {
        tri(a, b, c, id);
        tri(a, c, d, id);
    }
    void quad(V a, V b, V c, V d, V A, V B, V C, V D, int id) {
        tri(a, b, c, A, B, C, id);
        tri(a, c, d, A, C, D, id);
    }
} g;
// Push a local coordinate system. On scope exit restore the parent transform and material tint.
struct Hold {
    M m;
    V p;
    uint32_t c;
    Hold(V a = O, M rot = I) : m(g.m), p(g.p), c(g.tone) {
        g.p = g.pos(a);
        g.m = m * rot;
    }
    ~Hold() {
        g.m = m;
        g.p = p;
        g.tone = c;
    }
};
void colour(int i) {
    g.tone = (i & 255) << 8;
}
void box(V pos, V dims, int mat, float b = 0, int edge = 0) {
    if (dims.x <= .000001f || dims.y <= .000001f || dims.z <= .000001f)
        return;
    V h = dims * .5f;
    b = min(b, .94f * simd_reduce_min(h));
    if (!edge)
        edge = mat;
    if (b < .00001f) {
        V x = X * h.x, y = Y * h.y, z = Z * h.z;
        g.quad(pos - x - y + z, pos + x - y + z, pos + x + y + z, pos - x + y + z, mat);
        g.quad(pos - x - y - z, pos - x + y - z, pos + x + y - z, pos + x - y - z, mat);
        g.quad(pos - x - y - z, pos + x - y - z, pos + x - y + z, pos - x - y + z, mat);
        g.quad(pos + x + y - z, pos - x + y - z, pos - x + y + z, pos + x + y + z, mat);
        g.quad(pos - x + y - z, pos - x - y - z, pos - x - y + z, pos - x + y + z, mat);
        g.quad(pos + x - y - z, pos + x + y - z, pos + x + y + z, pos + x - y + z, mat);
        return;
    }
    V r = h - b;
    for (int i = 0; i < 3; i++) {
        V u = I.columns[i], v = I.columns[(i + 1) % 3], w = I.columns[(i + 2) % 3];
        V a = u * r, d = v * r, e = w * h;
        for (int s : {-1, 1}) {
            V q = pos + e * s;
            g.quad(q - a - d, q + a - d, q + a + d, q - a + d, mat);
            for (int t : {-1, 1}) {
                V j = pos + v * s * r + w * t * r;
                g.quad(j - a + v * s * b, j + a + v * s * b, j + a + w * t * b, j - a + w * t * b, edge);
            }
        }
    }
    for (int s : {-1, 1})
        for (int t : {-1, 1})
            for (int k : {-1, 1}) {
                V q = pos + r * V{(float)s, (float)t, (float)k};
                g.tri(q + X * s * b, q + Y * t * b, q + Z * k * b, edge);
            }
}
void slab(float x, float y, float z, float w, float d, float h, int mat, float b = 0, int e = 0) {
    box(V{x, y, z + h * .5f}, V{w, d, h}, mat, b, e);
}
void bar(V a, V b, float w, float h, int mat, float bevel = 0, V up = Z) {
    V delta = b - a;
    float l = len(delta);
    if (l < .00001f)
        return;
    V x = delta / l;
    V y = cross(up, x);
    if (dot(y, y) < .00001f)
        y = cross(Y, x);
    y = norm(y);
    Hold t((a + b) * .5f, M{x, y, cross(x, y)});
    box(O, V{l, w, h}, mat, bevel);
}
void strip(V a, V b, float w, int mat) {
    bar(a, b, w, w, mat);
}
void cone(V base, float r, float R, float h, int mat, int n = 32, bool smooth = true, bool cap = true) {
    if (h < .000001f || max(r, R) < .000001f)
        return;
    V q = base + Z * h;
    V a = X;
    for (int i = 1; i <= n; i++) {
        V b = pol(tau * i / n);
        V va = base + r * a, vb = base + r * b, vc = q + R * b, vd = q + R * a;
        if (cap) {
            if (r > 0)
                g.tri(base, vb, va, mat);
            if (R > 0)
                g.tri(q, vd, vc, mat);
        }
        if (smooth) {
            V A = h * a + Z * (r - R), B = h * b + Z * (r - R);
            g.quad(va, vb, vc, vd, A, B, B, A, mat);
        } else
            g.quad(va, vb, vc, vd, mat);
        a = b;
    }
}
void cyl(V base, float r, float h, int mat, int n = 32, bool smooth = true) {
    cone(base, r, r, h, mat, n, smooth);
}
void rod(V a, V b, float r, int mat, int n = 8) {
    V d = b - a;
    float l = len(d);
    if (l < .00001f)
        return;
    Hold t(a, basis(d));
    cyl(O, r, l, mat, n);
}
void ring(V p, float r, float w, float h, int mat, int n = 64, float b = 0, int edge = 0,
          float arc = tau, float start = 0) {
    if (w < .00001f || h < .00001f)
        return;
    b = min(min(b, w * .49f), h * .49f);
    if (!edge)
        edge = mat;
    float u = r - w * .5f, v = r + w * .5f, top = h - b;
    V a = pol(start);
    V z = Z * top, l = Z * h;
    for (int i = 1; i <= n; i++) {
        V d = pol(start + arc * i / n);
        V A = p + u * a, B = p + u * d, C = p + v * d, D = p + v * a;
        g.quad(A, D, C, B, mat);
        g.quad(A, B, B + z, A + z, -a, -d, -d, -a, mat);
        g.quad(D, C, C + z, D + z, a, d, d, a, mat);
        V E = A + b * a + l, Ff = B + b * d + l, G = C - b * d + l, H = D - b * a + l;
        g.quad(E, Ff, G, H, mat);
        if (b > 0) {
            g.quad(A + z, B + z, Ff, E, edge);
            g.quad(D + z, C + z, G, H, edge);
        }
        if (arc < tau - .0001f) {
            if (i == 1)
                g.quad(A, D, D + z, A + z, edge);
            if (i == n)
                g.quad(B, C, C + z, B + z, edge);
        }
        a = d;
    }
}
void orb(V p, V r, int mat, int n = 12, int lat = 8, float lo = -PI * .5f, float hi = PI * .5f) {
    for (int i = 0; i < lat; i++) {
        float a = ler(lo, hi, i / (float)lat), b = ler(lo, hi, (i + 1) / (float)lat);
        V e = pol(0, cosf(a), sinf(a)), f = pol(0, cosf(b), sinf(b));
        for (int j = 1; j <= n; j++) {
            float ang = tau * j / n;
            V u = pol(ang, cosf(a), sinf(a)), v = pol(ang, cosf(b), sinf(b));
            g.quad(p + e * r, p + u * r, p + v * r, p + f * r, e / r, u / r, v / r, f / r, mat);
            e = u;
            f = v;
        }
    }
}
void ball(V p, float r, int mat, int n = 10) {
    orb(p, V{r, r, r}, mat, n, n / 2 + 1);
}
void stud(V p, float r, int mat) {
    cyl(p, r, r * .5, mat, 8, false);
    cone(p + Z * r * .5, r, r * .66, r * .35, mat, 8, false);
}
void lathe(V p, initializer_list<pair<float, float>> path, int mat, int n = 32, bool smooth = true) {
    auto t = path.begin();
    float r = t->first, h = t->second;
    for (++t; t != path.end(); ++t) {
        float b = t->first, z = t->second;
        if (fabs(z - h) < 1.e-6f) {
            V a = X;
            for (int i = 1; i <= n; i++) {
                V d = pol(tau * i / n);
                g.quad(p + Z * z + a * r, p + Z * z + d * r, p + Z * z + d * b, p + Z * z + a * b, mat);
                a = d;
            }
        } else if (z > h)
            cone(p + Z * h, r, b, z - h, mat, n, smooth, false);
        else
            cone(p + Z * z, b, r, h - z, mat, n, smooth, false);
        h = z;
        r = b;
    }
}
void torus(V p, float r, float tube, int mat, int n = 48, int m = 8) {
    V a = X;
    for (int i = 1; i <= n; i++) {
        V b = pol(tau * i / n);
        V u = a, v = b;
        for (int j = 1; j <= m; j++) {
            float ang = tau * j / m;
            V w = a * cosf(ang) + Z * sinf(ang), k = b * cosf(ang) + Z * sinf(ang);
            g.quad(p + a * r + u * tube, p + b * r + v * tube, p + b * r + k * tube,
                   p + a * r + w * tube, u, v, k, w, mat);
            u = w;
            v = k;
        }
        a = b;
    }
}
void tube(const vector<V> &pts, float rad, int mat, int n = 6) {
    if (n < 3 || n > 32)
        throw runtime_error("Tube segment count must be in [3,32]");
    if (pts.size() < 2)
        return;
    V old[32], x[32], cur[32], nor[32];
    V side = basis(pts[1] - pts[0]).columns[0];
    for (int i = 0; i < int(pts.size()); i++) {
        V tangent = norm(pts[min(i + 1, (int)pts.size() - 1)] - pts[max(0, i - 1)]);
        V yp = norm(cross(tangent, side));
        side = cross(yp, tangent);
        for (int j = 0; j < n; j++) {
            float a = tau * j / n;
            nor[j] = side * cosf(a) + yp * sinf(a);
            cur[j] = pts[i] + nor[j] * rad;
        }
        for (int j = 0; i > 0 && j < n; j++) {
            int k = (j + 1) % n;
            g.quad(old[j], old[k], cur[k], cur[j], x[j], x[k], nor[k], nor[j], mat);
        }
        for (int j = 0; j < n; j++) {
            x[j] = nor[j];
            old[j] = cur[j];
        }
    }
}
struct GlyphTri {
    float v[10];
};
void letters(int id, V p, float size, int face = LETTER, int side = BRONZE, int rim = GOLD,
             float block = .093f, float b = .021f, float expand = 1.f) {
    if (offlineDemo)
        return;
    static const auto glyphs = [] {
        Input in("letters.bin");
        vector<vector<GlyphTri>> meshes(24);
        for (auto &mesh : meshes) {
            mesh.resize(in.count(500000));
            in.read(mesh.data(), mesh.size() * sizeof(GlyphTri));
        }
        in.finish();
        return meshes;
    }();
    Hold t(p, sca(size));
    for (auto &tri : glyphs.at(id)) {
        V pts[3];
        int type = int(tri.v[9]);
        for (int j = 0; j < 3; j++) {
            const float *a = tri.v + j * 3;
            pts[j] = V{a[0] * expand, a[1], a[2] < 0 ? 0.f : block + b * a[2]};
        }
        g.tri(pts[0], pts[1], pts[2], type == 0 ? face : type == 1 ? rim : side);
    }
}
void placeName(int n, float begin, float end, float x = .5f, float y = .836f, float scale = 1.f) {
    float fade = sm(begin, begin + .824f, T) * sm(end, end - .68f, T);
    fr.text = F{float(n), x, y + .013f * (1 - sm(begin, begin + 1.61f, T)), fade};
    fr.title = F{scale * (1.f + .027f * sm(begin, end, T)), (T - begin) / (end - begin), 0, 0};
}
