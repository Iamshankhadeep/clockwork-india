#pragma once
#include "core.h"
void bezel(V p, float r, float h, int mat, float b = 0, int edge = 0, int n = 64) {
    if (!edge)
        edge = mat;
    b = min(b, min(h * .475f, r * .27f));
    if (b <= 0) {
        cyl(p, r, h, mat, n);
        return;
    }
    cone(p, r - b, r, b, edge, n, true, false);
    cone(p + Z * b, r, r, h - 2 * b, mat, n, true, false);
    cone(p + Z * (h - b), r, r - b, b, edge, n, true, true);
}
void gear(V p, float r, int teeth, float h, float turn, int mat = BRASS, int edge = GOLD, int spokes = 6,
          float hub = .26f, int lod = 2) {
    Hold t(p, rz(turn));
    float pitch = tau * r / teeth;
    float d = min(.56f * pitch, r * .21f);
    float root = r - d * .52f;
    float w = min(r * .29f, max(d * .98f, r * .112f));
    float bead = min(h * .114f, r * .026f);
    int seg = lod == 0 ? 24 : teeth * (lod == 1 ? 1 : 2);
    ring(O, root - w * .5f, w, h, mat, seg, bead, edge);
    if (lod >= 1) {
        ring(Z * h, root - w * .36f, bead * .79f, bead * .52f, edge, seg);
        ring(Z * h, root - w * .76f, bead * .42f, bead * .44f, DARKGOLD, seg);
    }
    for (int i = 0; i < teeth; i++) {
        float a = tau * i / teeth;
        Hold tt(pol(a, root), rz(a));
        float v = pitch * .28f, l = pitch * .185f;
        if (lod < 1) {
            box(V{d * .37f, 0, h * .48f}, V{d * 1.12f, .44f * pitch, .98f * h}, mat);
            continue;
        }
        V A = V{-d * .23f, v, 0}, B = V{d, l, 0}, C = V{d, -l, 0}, D = V{-d * .23f, -v, 0};
        V j = V{0, 0, h - bead}, k = V{0, 0, h};
        V a1 = A + k - Y * bead, b1 = B + k - X * bead - Y * bead, c1 = C + k - X * bead + Y * bead,
          d1 = D + k + Y * bead;
        g.quad(A, B, C, D, mat);
        g.quad(A, B, B + j, A + j, mat);
        g.quad(C, D, D + j, C + j, mat);
        g.quad(B, C, C + j, B + j, mat);
        g.quad(A + j, B + j, b1, a1, edge);
        g.quad(B + j, C + j, c1, b1, edge);
        g.quad(C + j, D + j, d1, c1, edge);
        g.quad(a1, b1, c1, d1, mat);
    }
    for (int i = 0; i < spokes; i++) {
        Hold q(O, rz(tau * i / spokes));
        float s = r * hub * .84f;
        float e = root - w * .6f;
        float width = min(.169f * r, 1.05f * r / spokes);
        box(V{(s + e) * .5f, 0, h * .485f}, V{e - s, width, h * .82f}, mat, lod ? bead : 0, edge);
        if (lod > 1) {
            box(V{(s + e) * .50f, 0, h * .88f}, V{(e - s) * .89f, width * .54f, bead * .74f}, DARKGOLD,
                .25f * bead);
            box(V{(s + e) * .50f, 0, h * .91f}, V{(e - s) * .84f, width * .24f, bead * .85f}, edge,
                .22f * bead);
            stud(V{root - w * .51f, 0, h}, bead * 1.19f, CHAIN);
        }
    }
    bezel(Z * (-.1f * h), hub * r, h * 1.33f, mat, bead, edge, 24);
    if (lod > 0) {
        ring(Z * (1.23f * h), r * hub * .728f, r * .043f, bead, edge, 32);
        cyl(Z * (1.235f * h), r * hub * .55f, h * .19f, SLATE, 8, false);
        box(Z * (h * 1.43f), V{r * hub * .8f, .02f * r, bead * .54f}, EBON);
    }
}
void marks(V p, float r, int n, float w, float h, int mat, float length, float rot = 0, int step = 5) {
    Hold q(p, rz(rot));
    for (int i = 0; i < n; i++) {
        float a = tau * i / n;
        float l = length * ((i % step == 0) ? 1.f : .44f);
        Hold t(pol(a, r - .5f * l), rz(a));
        box(Z * h * .5f, V{l, i % step == 0 ? 1.8f * w : w, h}, mat);
    }
}
void rhomb(V center, V x, V y, float h, int mat, int light = 0) {
    if (light == 0)
        light = mat;
    V p = center + Z * h;
    g.tri(center + x, center + y, p, mat);
    g.tri(center + y, center - x, p, light);
    g.tri(center - x, center - y, p, mat);
    g.tri(center - y, center + x, p, light);
}
void petals(V pos, float inner, float outer, int n, float angle, float width, float arch, int base,
            int edge, int accent, bool high = true) {
    Hold q(pos, rz(angle));
    float l = outer - inner;
    for (int j = 0; j < n; j++) {
        Hold t(O, rz(tau * j / n));
        float d = tau / n * .47f;
        vector<V> a, b, o;
        int m = high ? 20 : 8;
        for (int i = 0; i <= m; i++) {
            float s = i / (float)m, u = max(0.f, sinf(PI * s));
            float r = inner + l * s;
            float ang = d * powf(u, .79f) * width;
            V x = pol(ang, r, .033f * arch * u), y = pol(-ang, r, .033f * arch * u);
            V z = pol(0, r, arch * u);
            if (i) {
                g.quad(a.back(), x, z, o.back(), base);
                g.quad(b.back(), y, z, o.back(), base);
            }
            a.push_back(x);
            b.push_back(y);
            o.push_back(z);
        }
        float bead = l * .012f;
        tube(a, bead, edge, high ? 6 : 4);
        tube(b, bead, edge, high ? 6 : 4);
        if (high) {
            tube(o, .87f * bead, edge, 5);
            V c = o[m / 2];
            orb(c, V{.128f * l, .049f * l, .061f * l}, accent, 12, 8);
            for (int i = 1; i < 6; i++) {
                float s = .21f + i * .084f;
                V z = o[int(m * s)];
                for (int side : {-1, 1}) {
                    V pt = ler(z, (side == 1 ? a : b)[int(m * s) + 2], .95f);
                    rod(z, pt, .53f * bead, edge, 4);
                }
            }
        }
    }
}
void rosette(V center, float r, int mat, int edge, int jewel, int n = 12) {
    Hold h(center, sca(r));
    bezel(O, 1, .072, mat, .024, edge);
    petals(Z * .072f, .15, .96, n, 0, .88, .092, mat, edge, jewel, false);
    torus(Z * .11, .97, .027, edge, 64, 6);
    bezel(Z * .07, .208, .088, edge, .02);
    orb(Z * .14, V{.16, .16, .122}, jewel, 16, 8);
}
void wires(V p, float r, int n, int m, int mat, float offset = 0, float h = .02f) {
    Hold q(p);
    for (int k = 0; k < m; k++) {
        vector<V> v;
        for (int i = 0; i <= n * 10; i++) {
            float a = tau * i / (n * 10);
            v.push_back(
                pol(a, r + offset * cosf(n * a + tau * k / m), h * .87f * sinf(n * a + tau * k / m)));
        }
        tube(v, h, mat, 5);
    }
}
void star(V p, float r, float inner, int n, int main, int edge) {
    Hold h(p);
    for (int i = 0; i < n; i++) {
        Hold t(O, rz(tau * i / n));
        V a = pol(PI / n, inner), b = pol(-PI / n, inner), c = X * (i % 2 ? .76f * r : r),
          d = X * inner * .58f + Z * .054f * r;
        g.tri(a, c, d, main);
        g.tri(b, c, d, edge);
        g.tri(a, O, d, edge);
        g.tri(b, O, d, main);
    }
}
void petalCage(float r, float z, float progress) {
    for (int i = 0; i < 12; i++) {
        float a = tau * i / 12;
        float anim = sm(.07f * (i % 3), .84f + .07f * (i % 3), progress);
        Hold h(pol(a, r, z), rz(a) * ry(-rad(154.f) * (1 - anim)));
        float l = r * .94f, w = r * .197f;
        vector<V> stem, side, side2;
        for (int j = 0; j <= 24; j++) {
            float u = j / 24.f;
            float wave = sinf(u * PI);
            float d = w * powf(fabs(wave), .89f);
            V center = X * l * u + Z * (wave * .18f + .013f);
            V b = X * l * u + Y * d + Z * (wave * .068f), c = b - Y * 2 * d;
            if (j) {
                g.quad(stem.back(), center, b, side.back(), TEAL);
                g.quad(stem.back(), center, c, side2.back(), TEAL);
            }
            stem.push_back(center);
            side.push_back(b);
            side2.push_back(c);
        }
        tube(side, .021f, GOLD);
        tube(side2, .021f, GOLD);
        tube(stem, .016f, BRASS);
        for (int j = 2; j <= 17; j++) {
            V a1 = side[j + 3], a2 = side2[j + 3], s = stem[j];
            rod(a1, s, .008f, BRASS, 5);
            rod(a2, s, .008f, BRASS, 5);
        }
        rod(-Y * .17f, Y * .17f, .053, BRONZE, 12);
        rod(-Y * .075f, Y * .075f, .069f, GOLD, 16);
        orb(stem[13] + Z * .006f, V{.102, .055, .073}, RUBY, 12, 8);
    }
}
void machine(bool finale = false) {
    float act = finale ? 1.f : sm(.1, 4.4, lt);
    float clock = T * .095f + .54f * act;
    slab(0, 0, -2, 70, 70, 1.3, NIGHT);
    bezel(Z * (-.70f), 10, .28, WALNUT, .067, BRONZE, 144);
    bezel(Z * (-.445f), 8.32, .084, EBON, .034, BRASS, 144);
    for (int i = 0; i < 16; i++) {
        float a = tau * i / 16;
        gear(pol(a, 6.79, -.31), 1.315, 32, .267, ((i % 2) ? clock * 2.4f : PI / 32 - clock * 2.4f) + a,
             i % 2 ? BRONZE : STEEL, BRASS, 8, .26f, 2);
        for (float s : {4.45f, 8.2f}) {
            V p = pol(a + PI / 16, s, -.23f);
            bezel(p, .185, .32, BRONZE, .04, GOLD, 12);
            stud(p + Z * .32, .10, STEEL);
        }
    }
    for (int i = 0; i < 12; i++) {
        float a = tau * i / 12;
        gear(pol(a, 4.45, -.312), 1.15, 24, .32, ((i % 2) ? PI / 24 + clock * 2.f : -clock * 2.f) + a,
             i % 2 ? BRASS : BRONZE, GOLD, 6, .24f, 2);
    }
    ring(Z * (-.307), 5.91, .24, .44, TEAL, 192, .03, BRASS);
    ring(Z * .13, 5.92, .15, .023, BRASS, 192, .01, GOLD);
    marks(Z * .149, 5.98, 228, .016, .021, DARKGOLD, .13, clock);
    ring(Z * (-.30), 5.59, .237, .42, BRONZE, 192, .04, GOLD);
    wires(Z * .16, 5.59, 72, 2, GOLD, .055, .018);
    ring(Z * (-.37), 3.67, .54, .65, EBON, 176, .043, BRASS);
    torus(Z * .27, 3.902, .048, GOLD, 160);
    torus(Z * .29, 3.412, .043, GOLD, 160);
    marks(Z * .28, 3.864, 240, .014, .035, GOLD, .217, -clock, 10);
    for (int i = 0; i < 24; i++) {
        float a = tau * i / 24 - clock;
        V p = pol(a, 3.537, .28);
        Hold h(p, rz(a));
        if (i % 3 == 0) {
            rhomb(O, X * .125, Y * .105, .085, GOLD, COPPER);
            ball(Z * .076, .041, LAMP, 10);
        } else {
            stud(O, .059, BRASS);
        }
    }
    ring(Z * (-.225), 3.274, .156, .45, BRASS, 180, .023, GOLD);
    ring(Z * .22, 3.27, .028, .018, AMBER, 180);
    gear(Z * (-.237), 3.078, 88, .27, clock, BRONZE, GOLD, 12, .37, 2);
    bezel(Z * .022, 2.812, .164, ENAMEL, .042, BRASS, 160);
    {
        Hold q(Z * .185, rz(-clock * .64f));
        petals(O, 1.436, 2.77, 24, 0, .995, .112, OXIDE, GOLD, RUBY);
        torus(Z * .021, 2.762, .022, GOLD, 144);
        wires(Z * .056, 2.39, 24, 2, BRASS, .97f * .347f, .019);
        for (int i = 0; i < 24; i++) {
            float a = tau * i / 24 + PI / 24;
            V p = pol(a, 2.594, .025);
            stud(p, .065, BRONZE);
            ball(p + Z * .052, .029, AMBER, 8);
        }
    }
    bezel(Z * .177, 1.69, .102, BRONZE, .023, GOLD, 96);
    gear(Z * .262, 1.62, 60, .14, -clock * 1.6f, BRASS, GOLD, 10, .27f, 2);
    bezel(Z * .33, 1.44, .144, NIGHT, .027, BRONZE, 108);
    marks(Z * .475, 1.372, 120, .009, .022, BRASS, .086, clock, 5);
    ring(Z * .474, 1.238, .027, .026, GOLD, 112, .005);
    {
        Hold q(Z * .5f, rz(-clock * .72f));
        star(O, 1.19, .473, 16, GOLD, COPPER);
        torus(Z * .07, .482, .03, BRASS, 72);
        bezel(Z * .055, .458, .09, TEAL, .018, GOLD, 72);
        petals(Z * .15, .102, .43, 12, -clock, .94, .036, BRONZE, GOLD, AMBER, false);
        orb(Z * .174, V{.169, .169, .128}, act > .34f ? GLOW : RUBY, 34, 12);
    }
    {
        Hold h(O, rz(.22f * act));
        petalCage(1.502f, .538f, finale ? 1 : sm(.42, 4.68, lt));
    }
    for (int i = 0; i < 24; i++) {
        Hold t(pol(tau * i / 24, 3.98, .09), rz(tau * i / 24));
        box(X * .76, V{1.6, .093, .121}, BRONZE, .021, GOLD);
        for (float x : {.061f, 1.53f}) {
            bezel(X * x + Z * .036, .107, .14, BRASS, .014, BRONZE, 16);
            stud(X * x + Z * .17, .064, CHAIN);
        }
    }
}
