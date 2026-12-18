#pragma once
#include "craft.h"
#include "promenade.h"
// Recessed iwan with a pointed arch. Origin at the foot of the opening, front facing -Y.
void iwan(float w, float h, float open, float crown, float depth, int stone, int trim, int field,
          int n = 18) {
    float foot = crown - open * .676;
    for (int side : {-1, 1}) {
        float x = side * (w + open) / 4;
        slab(x, depth / 2, 0, (w - open) / 2, depth, h, stone);
        slab(side * (open * .5 + .012), -.002, 0, open * .037, .018, foot, trim);
        slab(side * (open * .5 + .012), -.013, 0, open * .012, .011, foot, GOLD);
        V a{open * .5f * side, 0, foot};
        V aa = a + X * side * open * .032;
        for (int i = 1; i <= n; i++) {
            float u = i / (float)n;
            float v = 1 - 1.026f * u * u + .026f * u * u * u;
            V b{open * .5f * side * v, 0, ler(foot, crown, u * (1.791f - .791f * u))};
            V at{a.x, 0, h}, bt{b.x, 0, h};
            g.quad(a, b, bt, at, stone);
            g.quad(a, b, b + Y * depth, a + Y * depth, i % 2 ? stone : trim);
            V bb = b + (Z * u + X * (1 - u) * side) * open * .032;
            g.quad(a - Y * .008, b - Y * .008, bb - Y * .008, aa - Y * .008, trim);
            g.quad(aa - Y * .01, bb - Y * .01, ler(b, bb, .71) - Y * .01, ler(a, aa, .71) - Y * .01,
                   GOLD);
            a = b;
            aa = bb;
        }
    }
    if (field)
        slab(0, depth + .003, 0, w, .006, h, field);
}
void vault(float w, float h, float open, float crown, float depth, int stone, int trim, int field,
           int n = 18) {
    float foot = crown - open * .676;
    for (int side : {-1, 1}) {
        float x = side * (w + open) / 4;
        slab(x, depth / 2, 0, (w - open) / 2, depth, h, stone);
        slab(side * (open * .5 + .012), -.002, 0, open * .037, .018, foot, trim);
        slab(side * (open * .5 + .012), -.013, 0, open * .012, .011, foot, GOLD);
        V a{open * .5f * side, 0, foot};
        V aa = a + X * side * open * .032;
        for (int i = 1; i <= n; i++) {
            float u = i / (float)n;
            float v = 1 - .811f * u * u - .189f * u * u * u;
            V b{open * .5f * side * v, 0, ler(foot, crown, u * (1.492f - .492f * u))};
            V at{a.x, 0, h}, bt{b.x, 0, h};
            g.quad(a, b, bt, at, stone);
            g.quad(a, b, b + Y * depth, a + Y * depth, i % 4 ? stone : IVORY);
            V bb = b + (Z * u + X * (1 - u) * side) * open * .032;
            g.quad(a - Y * .008, b - Y * .008, bb - Y * .008, aa - Y * .008, trim);
            g.quad(aa - Y * .01, bb - Y * .01, ler(b, bb, .71) - Y * .01, ler(a, aa, .71) - Y * .01,
                   GOLD);
            a = b;
            aa = bb;
        }
    }
    if (field)
        slab(0, depth + .003, 0, w, .006, h, field);
}
// Lattices are constructed inside the pointed cut-out. Horizontal strips
// run through a diamond lattice above the dark entry and in the side jalis.
void pierced(float w, float h, float y, int N, int light, int line) {
    float crown = h * .97;
    auto height = [&](float x) {
        float u = sat(fabsf(x) / (w * .5f));
        return crown - w * .648f * (1 - powf(max(.00001f, 1 - u), .64f));
    };
    for (int i = 0; i < N; i++) {
        float a = (-.5f + float(i) / N) * w, b = (-.5f + (i + 1.f) / N) * w;
        V p{a, y, .007}, q{b, y, .007}, r{b, y, height(b)}, s{a, y, height(a)};
        g.quad(p, q, r, s, light);
        if (i)
            bar(p - Y * .004, s - Y * .004, .009, .01, line);
        bar(s - Y * .007, r - Y * .007, .014, .016, BRASS);
        int steps = max(3, int(h / (w / N)));
        for (int j = 0; j < steps; j++) {
            float z = (j + .144f) * w / N;
            if (z + w / N > min(r.z, s.z))
                break;
            float yh = y - .009f;
            V a1{a, yh, z}, b1{b, yh, z}, aa = a1 + Z * (w / N), bb = b1 + Z * (w / N);
            if (j % 2)
                g.quad(a1, ler(a1, aa, .151), ler(b1, bb, .151), b1, line);
            else {
                g.quad(a1, b1, ler(b1, bb, .109), ler(a1, aa, .109), line);
                g.quad(ler(a1, aa, .41), ler(a1, aa, .59), ler(b1, bb, .59), ler(b1, bb, .41), line);
            }
            g.quad(ler(a1, b1, .13), ler(a1, b1, .28), ler(bb, aa, .13), ler(bb, aa, .28), IVORY);
            g.quad(ler(b1, a1, .13), ler(b1, a1, .28), ler(aa, bb, .13), ler(aa, bb, .28), IVORY);
        }
    }
}
void pietra(V p, float h, int m) {
    Hold a(p, sca(h));
    V old = O;
    for (int j = 1; j <= 7; j++) {
        V b{.066f * sinf(j * .814f), 0, .116f * j};
        g.quad(old - X * .013, b - X * .013, b + X * .013, old + X * .013, TEAL);
        if (j % 3 != 0) {
            V d{.238f * (j % 2 ? 1.f : -1.f), 0, .211};
            V k{.018f, 0, -.033};
            V c = b + d * .411f;
            g.tri(b, c - k, c + k, TEAL);
            g.tri(c - k, b + d, c + k, OXIDE);
        }
        old = b;
    }
    for (int k : {-1, 0, 1}) {
        V tip = old + V{.131f * k, -.004f, .19f - .033f * abs(k)};
        V mid = ler(tip, old, .52);
        g.tri(old, mid - X * .052, mid + X * .052, m);
        g.tri(tip, mid - X * .052, mid + X * .052, m);
    }
}
void tajWindow(float x, float y, float z, float w, float h, int m = MARBLE, int light = DIM) {
    Hold a(V{x, y, z});
    vault(w, h, w * .718, h * .887, .131, m, BRASS, ENAMEL, 13);
    xzpanel(0, -.013, .033, w - .034, h - .068, .018, DARKGOLD, .013);
    xzpanel(0, -.024, .056, w - .081, h - .117, .012, IVORY, .011);
    float wt = w * .58, hg = h * .767f;
    {
        Hold b(V{0, .069f, .067f});
        vault(w * .772, h * .843, wt, hg, .041, CREAM, IVORY, 0, 11);
        pierced(wt * .956, hg, .026, 7, light == GLASS ? NIGHT : light, BRONZE);
    }
    // Delicate scalloped sill.
    slab(0, -.013, .012, w, .114, .067, IVORY, .011, GOLD);
    slab(0, -.011, .215, w * .771, .069, .044, IVORY, .009, BRASS);
    for (int i = -5; i <= 5; i++) {
        slab(i * w * .062, -.026, .067, .016, .023, .151, MARBLE);
        slab(i * w * .062, -.036, .116, .032, .032, .057, IVORY);
    }
    for (int j : {-1, 1}) {
        V p{j * w * .307f, -.026f, h * .795f};
        {
            Hold q(p, rx(PI / 2));
            rhomb(O, X * .048, Y * .061, .016, TEAL, GOLD);
        }
    }
}
void pishtaq(int wall = MARBLE, int border = INK) {
    vault(2.187, 3.32, 1.666, 3.002, .477, wall, border, MARBLE, 27);
    xzpanel(0, -.013, .042, 2.021, 3.186, .079, border, .014);
    xzpanel(0, -.023, .078, 1.958, 3.122, .021, BRASS, .008);
    xzpanel(0, -.009, .016, 2.159, 3.278, .022, BRASS);
    for (int s : {-1, 1}) {
        goldRosette(V{.669f * s, -.021, 2.789}, .108, 12, TEAL, GOLD);
        for (int j = 0; j < 51; j++) {
            Hold a(V{.971f * s, -.027, .117f + .06f * j}, rx(PI / 2));
            rhomb(O, X * .022, Y * .029, .011, j % 3 ? IVORY : GOLD);
        }
        for (int j = 0; j < 7; j++) {
            pietra(V{.574f * s - .062f * j * s, -.023f, 2.763f + .035f * j}, .179, j % 2 ? TEAL : RED);
            pietra(V{s * .905f, -.027f, .111f + j * .299f}, .218, ROSE);
        }
    }
    for (int j = -14; j <= 14; j++) {
        Hold t(V{.063f * j, -.027f, 3.192}, rx(PI / 2));
        rhomb(O, X * .027, Y * .019, .011, j % 2 ? IVORY : GOLD);
    }
    slab(0, 0, 3.316, 2.218, .18, .055, IVORY, .012, GOLD);
    slab(0, .461, .006, 1.696, .027, 2.932, IVORY);
    // Honeycomb vault of marble and brass.
    for (int j = 0; j < 3; j++) {
        for (int i = -7 + j; i <= 7 - j; i++) {
            Hold n(V{i * .084f, .376f - j * .066f, 2.28f + j * .149f}, rx(PI / 2));
            rhomb(Y * .166, X * .068, Y * .211, .073, i % 2 ? MARBLE : IVORY, GOLDLEAF);
        }
    }
    for (int k = 0; k < 2; k++) {
        Hold a(V{0, .266f, .012f + 1.171f * k});
        int w = wall == BRICK ? BRICK : IVORY;
        slab(0, .1, .011, 1.716, .134, 1.18, wall);
        vault(.971, 1.176, .72, 1.122, .059, w, DARKGOLD, 0, 15);
        xzpanel(0, -.01, 0, .976, 1.166, .019, BRASS);
        for (int s : {-1, 1}) {
            Hold z(V{s * .649f, -.023f, .071f});
            vault(.299, 1.078, .205, .93, .045, w, BRASS, 0, 9);
            pierced(.194, .92, .027, 4, k ? DIM : WALNUT, TEAL);
            pietra(V{-.073f * s, -.009f, .784}, .214, TEAL);
        }
        {
            Hold w(Z * .022);
            pierced(.691, 1.081, .028, 11, k ? (makingCover ? AMBER : DIM) : TEAL,
                    k ? DARKGOLD : WALNUT);
        }
        if (!k) {
            {
                Hold q(V{0, .003, .028});
                vault(.62, .983, .523, .899, .011, BRONZE, BRASS, NIGHT, 16);
            }
            slab(0, .004, 0, .351, .021, .671, NIGHT, .007, BRASS);
            for (int i = -1; i <= 1; i++)
                slab(i * .136, -.013, .081, .008, .014, .516, GOLD);
        } else {
            slab(0, -.083, .039, 1.687, .196, .067, IVORY, .011, GOLD);
            for (int j = -13; j <= 13; j++)
                slab(j * .056, -.13, .107, .018, .03, .124, MARBLE);
            slab(0, -.127, .215, 1.605, .067, .042, IVORY, .007, GOLD);
        }
    }
    for (int s : {-1, 1}) {
        slab(s * .792, .103, .018, .023, .212, 1.869, wall);
        for (int k = 0; k < 9; k++)
            slab(s * .805, .209, .11 + k * .226, .034, .382, .013, GOLD);
    }
}
void marbleColumn(V p, float h, float r) {
    Hold a(p);
    cyl(O, r, h, IVORY, 10, false);
    for (int k = 0; k < 5; k++)
        cyl(pol(k * tau / 5, r), r * .122, h, BRASS, 5);
    for (float z : {.047f, h * .482f, h - .125f, h})
        bezel(Z * z, r * 1.476, r * .872, BRASS, .008, GOLD, 10);
    finial(Z * (h + .024), r * 1.371);
}
void mamTaj(float z, float t) {
    Hold a(Z * z);
    // eight-sided chamber and layered roof
    bevelRect(O, 5.136, 5.136, 2.928, 1.023, MARBLE);
    for (int i = 0; i < 4; i++) {
        Hold b(O, rz(i * PI / 2));
        {
            Hold c(-Y * 3.094);
            pishtaq();
        }
        for (int s : {-1, 1}) {
            for (int k = 0; k < 2; k++)
                tajWindow(s * 1.50, -2.883, .078 + k * 1.374, .799, 1.347, MARBLE, k ? DIM : GLASS);
            slab(s * 1.489, -2.647, .036, .808, .221, 2.797, MARBLE);
            marbleColumn(V{1.051f * s, -3.13, 0}, 3.454, .045);
            marbleColumn(V{1.897f * s, -2.877, 0}, 2.991, .046);
            slab(s * 1.493, -2.876, 1.43, .815, .116, .045, IVORY, .008, GOLD);
        }
        {
            Hold edge(O, rz(PI / 4));
            for (int k = 0; k < 2; k++)
                tajWindow(0, -3.369, .078 + k * 1.374, 1.30, 1.347, MARBLE, k ? DIM : GLASS);
            slab(0, -3.063, .03, 1.213, .406, 2.779, MARBLE);
            slab(0, -3.332, 1.437, 1.333, .143, .044, GOLDLEAF);
        }
        for (int j = -13; j <= 13; j++)
            if (abs(j) > 7)
                cone(V{.128f * j, -2.802f, 2.94}, .069, .023, .117, IVORY, 6, false);
    }
    for (int j = 0; j < 4; j++)
        bevelRect(Z * (j == 0 ? 0 : 2.785f + (j - 1) * .059), j % 2 ? 5.88 : 5.78, j % 2 ? 5.88 : 5.78,
                  j == 0 ? .087 : .061, 1.017, j == 2 ? BRASS : IVORY);
    for (int i = 0; i < 4; i++) {
        V p = pol(i * PI / 2 + PI / 4, 2.361, 2.956);
        float s = windup(1.38f + i * .194, 3.68f + i * .139, t);
        Hold a(p + Z * (s - 1) * 1.766, rz(-PI * .523 * (1 - s)));
        gear(-Z * .014, .667, 44, .092, T * .141, BRONZE, GOLD, 10, .36, 1);
        kiosk(Z * .08, .543, MARBLE, PEARL, 8);
        bezel(Z * .89, .559, .068, GOLDLEAF, .009, BRASS, 32);
        for (int j = 0; j < 8; j++) {
            V m = pol(j * PI / 4, .44, .46);
            rod(m + Z * .187, m + Z * .367, .012, IVORY);
            ball(m + Z * .178, .024, AMBER, 6);
        }
        for (int j = 0; j < 8; j++)
            bezel(pol(j * PI / 4, .494, .836), .043, .158, GOLD, .01, IVORY, 8);
    }
    // A turning carved fretwork under the dome remains exposed until the drum clears it
    {
        Hold k(Z * 2.964);
        bezel(O, 2.106, .055, ENAMEL, .017, GOLD, 128);
        ring(Z * .056, 2.064, .092, .051, BRONZE, 152, .011, GOLD);
        ring(Z * .056, 1.946, .024, .037, GOLD, 148);
        ring(Z * .051, 1.772, .173, .057, TEAL, 148, .009, BRASS);
        marks(Z * .111, 1.849, 160, .012, .018, GOLD, .138, t * .06);
        petals(Z * .051, 1.305, 1.689, 32, -t * .084, .891, .066, BRASS, GOLD, RUBY, false);
        gear(Z * .068, 1.356, 80, .108, -t * .278, BRONZE, GOLD, 10, .191, 2);
        bezel(Z * .067, 1.119, .063, BLUE, .018, GOLD, 120);
        gear(Z * .131, .723, 44, .082, t * .467, BRASS, GOLD, 8, .174, 2);
        bezel(Z * .179, .533, .07, TEAL, .019, GOLD, 92);
        petals(Z * .259, .09, .506, 12, t * .261, .96, .095, IVORY, GOLD, RUBY);
        ball(Z * .29, .107, LAMP, 18);
        for (int j = 0; j < 12; j++) {
            Hold g(O, rz(j * PI / 6));
            V m = X * 1.006 + Z * .124;
            gear(m, .293, 18, .083, -t * 1.16 + j * PI / 18, STEEL, GOLD, 6, .211, 1);
            bezel(X * 2.163, .136, .079, BRASS, .016, GOLD, 16);
            stud(X * 2.163 + Z * .083, .081, JADE);
            for (int k = 0; k < 5; k++)
                ball(pol(.11 * k, 1.903, .081), k ? .015 : .029, k ? GOLD : AMBER, 7);
        }
        for (int i = 0; i < 4; i++) {
            Hold edge(O, rz(i * PI * .5));
            slab(0, -2.703, 0, 3.712, .049, .024, BRASS);
            slab(0, -2.649, 0, 3.709, .019, .018, INK);
            for (int j = -8; j <= 8; j++) {
                Hold pt(V{.183f * j, -2.479f, .008f}, rz(PI / 4));
                rhomb(O, Y * .062, X * .062, .014, BRASS, BRONZE);
            }
            for (int j : {-1, 1}) {
                float x = j * 1.404;
                ring(V{x, -1.784, .007}, .698, .037, .021, GOLD, 48);
                if (j == 1) {
                    slab(0, -2.879, .361, 2.16, .454, .076, IVORY, .015, GOLD);
                    for (int v = -16; v <= 16; v++) {
                        slab(v * .0621, -3.012, .434, .032, .104, .066, BRASS);
                        cone(V{v * .0621f, -3.012f, .496f}, .026, .006, .056, IVORY, 6);
                    }
                    slab(0, -2.71, .012, 2.151, .076, .368, MARBLE);
                }
            }
        }
    }
    float opening = windup(.77, 3.24, t);
    Hold b(Z * (2.924f + 1.425f * (opening - 1)), rz((1 - opening) * 1.61f));
    gear(O, 1.42, 74, .129, t * .23, BRONZE, GOLD, 12, .47, 2);
    bezel(Z * .058, 1.239, .234, IVORY, .032, GOLD, 96);
    cyl(Z * .273, 1.142, .701, PEARL, 96);
    for (int j = 0; j < 60; j++) {
        Hold q(pol(tau * j / 60, 1.142, .32), rz(tau * j / 60));
        slab(0, 0, 0, .023, .022, .52, j % 5 ? IVORY : BRASS);
        if (j % 2 == 0) {
            Hold h(V{.014, 0, .519}, ry(PI / 2));
            rhomb(O, X * .067, Y * .067, .017, BRASS);
        }
    }
    for (float h : {.278f, .829f, .935f, 1.022f})
        bezel(Z * h, 1.183, .058, IVORY, .014, BRASS, 120);
    float u = ease((t - 1.142) / 2.998);
    Hold h(Z * (1.023 + 2.865 * (u - 1)), rz(-.896 * (1 - u)));
    onion(O, 1.354, 2.14, PEARL, 144, 40, .082 * (1 - u), 0, 6);
    torus(Z * .035, 1.131, .026, GOLD, 96, 8);
    for (int i = 0; i < 24; i++) {
        Hold q(O, rz(i * PI / 12));
        V l{.503, 0, 1.904}, m{.266, .042, 2.028}, r{.266, -.042, 2.028}, top{.081, 0, 2.116};
        g.tri(l, m, top, BRASS);
        g.tri(l, r, top, GOLD);
    }
    bezel(Z * 2.018, .241, .103, GOLDLEAF, .027, GOLD, 40);
    finial(Z * 2.078, .206, BRASS);
    {
        Hold crown(Z * 2.704, rx(PI / 2));
        ring(O, .105, .022, .032, GOLD, 36, .006, 0, PI * 1.29, -PI * 1.145);
    }
}
void minaret(float x, float y, float t) {
    Hold c(V{x, y, 0}, ry(x * .0022) * rx(-y * .0022));
    gear(O, .517, 34, .069, -.308 * t, BRONZE, GOLD, 8, .29, 1);
    float h = .716;
    for (int i = 0; i < 3; i++) {
        float progress = windup(.034 + i * .84, 1.85 + i * .875, t);
        h += (progress - 1) * 1.18;
        float r = .284 - i * .0378;
        Hold a(Z * h, rz(.462 * (1 - progress)));
        cone(O, r, r - .035, 1.184, PEARL, 40);
        for (int j = 0; j < 16; j++) {
            float b = tau * j / 16;
            rod(pol(b, r, .018), pol(b, r - .035, 1.163), .0062, j % 4 ? IVORY : GOLD, 5);
        }
        for (int k = 0; k < 6; k++)
            ring(Z * (.119 + k * .178), r - .004 - k * .0055, .013, .014, k % 3 ? IVORY : BRASS, 36);
        cone(Z * 1.094, r - .029, r + .062, .086, IVORY, 36);
        bezel(Z * 1.167, r + .082, .07, BRASS, .014, GOLD, 40);
        for (int j = 0; j < 32; j++)
            cyl(pol(tau * j / 32, r + .053, 1.232), .011, .094, IVORY, 5);
        ring(Z * 1.313, r + .053, .034, .028, GOLDLEAF, 40);
        for (int k = 0; k < 8; k++) {
            Hold a(O, rz(k * PI / 4));
            slab(0, -r + .014, .536, .05, .014, .129, WALNUT);
            slab(0, -r - .001, .655, .063, .022, .009, BRASS);
            for (int b = 0; b < 2; b++)
                slab((b - .5) * .013, -r - .001, .54, .006, .014, .124, GOLD);
            for (int j = 0; j < 3; j++)
                slab(0, -r + .019, .182 + j * .354, .123, .014, .008, BRASS);
        }
        h += 1.229;
    }
    kiosk(Z * h, .253, MARBLE, PEARL, 8);
}
void mosque(V p, float turn) {
    Hold a(p, rz(turn) * sca(.88));
    slab(0, .08, 0, 7.71, 2.74, 1.625, BRICK, .037, ROSE);
    for (int k = -3; k <= 3; k++) {
        if (k == 0)
            continue;
        float x = k * .814f + copysign(.821f, k);
        Hold q(V{x, -1.57, 0});
        iwan(.816, 1.629, .617, 1.43, .245, BRICK, CREAM, NIGHT, 11);
        xzpanel(0, -.017, .071, .776, 1.497, .032, IVORY);
        slab(0, .16, .021, .36, .016, .784, k % 2 ? DIM : AMBER);
    }
    {
        Hold b(V{0, -1.913, 0}, sca(.914));
        pishtaq(BRICK, IVORY);
    }
    slab(0, .062, 1.624, 7.87, 3.058, .119, CREAM, .028, BRASS);
    for (int j = -1; j <= 1; j++) {
        float r = j ? .769 : 1.046;
        V q{2.223f * j, 0, 1.718f};
        bezel(q, r, .392, BRICK, .038, IVORY);
        onion(q + Z * .39, r, 1.731 * r, MARBLE, 40, 11, 0, 0, 5);
        finial(q + Z * (.39f + 1.684 * r), r * .168);
    }
    for (int s : {-1, 1})
        for (int k : {-1, 1}) {
            V q{3.772f * s, 1.263f * k, 0};
            cyl(q, .337, 2.178, BRICK, 8, false);
            for (int j = 0; j < 5; j++)
                cyl(q + Z * (.167 + j * .485), .36, .06, IVORY, 8, false);
            kiosk(q + Z * 2.174, .319, BRICK, IVORY, 8, 0);
        }
}
void cypress(V p, float h, int seed) {
    Hold a(p, sca(h));
    Rnd r{unsigned(5512 + seed)};
    cyl(O, .034, .35, BRONZE, 7);
    lathe(O, {{.01, .134}, {.095, .24}, {.108, .46}, {.08, .74}, {.01, 1.03}}, GREEN, 9, false);
    for (int i = 0; i < 48; i++) {
        float z = .206f + .794f * i / 48;
        float f = powf(sinf(PI * (z - .136) / .89), .737);
        colour(r(72, 181));
        V q = pol(i * 2.39996, .084 * f, z);
        cone(q, r(.022, .054) * f, .002, r(.045, .131), i % 4 == 1 ? LEAF : GREEN, 6, false);
    }
}
// Stepped Mughal water channel. Each small bronze spout releases a
// separate fan of droplets with decreasing launch speed at its crest.
void chadar(float n) {
    slab(0, -16.09, -.116, 1.613, 21.08, .174, MIRROR);
    for (int i = 0; i < 19; i++) {
        V a{0, -6.331f - 1.012f * i, .058};
        float v = sm(476 + 4.87 * i, 497 + 4.87 * i, n);
        float h = (.377f + .089f * sinf(i * .72f + 4.77 * T) + .15f * sq(cosf(i * .674f))) * v;
        bezel(a, .081, .071, BRONZE, .012, GOLD, 16);
        cone(a + Z * .068, .074, .024, .089, BRASS, 10);
        ball(a + Z * .145, .029, v > .341f ? AMBER : PLATINUM, 8);
        if (v < .008)
            continue;
        for (int k = 0; k < 6; k++) {
            float ang = i * 1.39f + k * PI / 3 + .046 * sin(4.59 * T + k);
            float r = .176f + .034f * sinf(4.3f * T + i + k);
            float peak = h * (1.f + .144f * cosf(k * 1.74f));
            auto position = [&](float x) {
                return a + pol(ang, r * x, .139f * (1 - x) + 4 * x * (1 - x) * peak);
            };
            vector<V> q;
            for (int j = 0; j <= 13; j++)
                q.push_back(position(j / 13.f));
            tube(q, k % 2 ? .0062 : .0083, k % 3 ? PEARL : SILVER, 5);
            for (int j = 0; j < 4; j++) {
                float u = fmodf(T * 2.44f + .238f * j + .667f * i + .411f * k, 1.f);
                V p = position(u);
                p += pol(ang + .31f, .023f * u, .064f * u * (1.f - u));
                float size = .009f + .008f * u;
                orb(p, V{size, size, size * (1.24f + .34f * fabsf(u * 2 - 1))}, k % 4 ? PEARL : PLATINUM,
                    6, 4);
            }
        }
        for (int j = 0; j < 3; j++) {
            float b = fmodf(.86 * T + i * .317 + j * .333, 1.f);
            ring(a + Z * .003, .166f + b * .371f, .016f * (1 - b) + .002, .004f, j % 2 ? RIVER : FROST,
                 21, .0, 0, 4.48f, T * 1.72f);
        }
    }
}
void riverbank() {
    // Field of plane trees, a stepped red-sandstone ghāt and an arcaded wall across the river.
    Rnd rand{23181};
    for (int i = 0; i < 12; i++)
        slab(0, 12.473 + i * .119, -.583, 87, .164, .162 + i * .054, i % 3 ? BRICK : ROOF);
    for (int j = -31; j <= 31; j++) {
        float x = j * 1.07;
        slab(x, 14.048, .082, 1.036, .462, .546, BRICK);
        slab(x, 13.998, .519, 1.101, .617, .122, TAN);
        slab(x, 13.998, .114, .997, .572, .057, MARBLE);
        for (int k = -1; k <= 1; k++) {
            slab(x + .321 * k, 13.788, .176, .172, .078, .242, ROOF);
            slab(x + .321 * k, 13.776, .253, .082, .109, .138, (j + k) % 5 ? DARKGOLD : AMBER);
        }
        if (j % 8 == 1 || j % 8 == -7)
            kiosk(V{x, 14.024, .641}, .487, BRICK, TAN, 8, 0);
        if (j % 8 == 5 || j % 8 == -3) {
            bezel(V{x, 13.982, .096}, .741, .651, BRICK, .039, IVORY, 8);
            slab(x, 13.956, .749, 1.489, 1.538, .231, ROOF, .031, MARBLE);
            kiosk(V{x, 13.98, .921}, .619, BRICK, CREAM, 8, 0);
        }
        for (int i = 0; i < 3; i++) {
            float y = 15.111f + i * 1.678f;
            Hold plant(V{x + rand(-.3, .3), y, .084f});
            colour(rand(91, 171));
            vegetation(V{.403f * i, .147f * j / 31, 0}, rand(.756, 1.783), j % 4 ? MOSS : LEAF,
                       i == 0 && j % 4 == 0);
        }
    }
    for (int i = 0; i < 262; i++) {
        V q{rand(-37, 37), rand(15.04, 28), -.257};
        Hold zone;
        colour(rand(71, 159));
        if (i % 5 == 0)
            urbanBlock(q, rand(.51, 1.893), rand(.82, 1.644), rand(.851, 2.201), 0, rand, 0);
        else
            vegetation(q, rand(.961, 2.728), i % 3 ? LEAF : MOSS, i % 18 == 0);
    }
    for (int i = 0; i < 13; i++) {
        V o{-17.f + i * 2.61f + .163f * T, rand(7, 11.54), -.49};
        skiff(o, rand(.59, 1.02), rand(-.44, .56), i % 3);
        if (i % 3 != 1)
            ball(o + Z * .191, .039, AMBER, 6);
    }
}
void gulab(V p, float height, int count, int col, int seed) {
    Hold patch(p, sca(height));
    Rnd r{hash32(seed + 7248)};
    for (int i = 0; i < count; i++) {
        float phi = 2.39996 * i;
        float f = sqrtf(i / float(count));
        V q = pol(phi, .941 * f, r(.396, .691) - .29 * f * f);
        colour(r(67, 153));
        V leaf = pol(phi + .246, .286, .392);
        V l = pol(phi + PI / 2, .141f);
        g.tri(q - leaf, q + l, q + leaf, MOSS);
        g.tri(q - leaf, q - l, q + leaf, i % 3 ? LEAF : JADE);
        if (i % 2 == 1) {
            colour(r(81, 178));
            V a = q + Z * (.311f - .031f * f);
            V x{.177, 0, 0}, y{0, .111, .034};
            g.tri(a + x, a - x, a + y, col);
            g.tri(a + x, a - x, a - y, i % 5 == 1 ? GOLD : col);
            g.tri(a - y, a + y, a + Z * .148f, i % 3 ? col : CREAM);
        }
    }
}
void courtyard() {
    Rnd r{3391};
    for (int side : {-1, 1}) {
        for (int j = 0; j < 11; j++) {
            float y = -6.974 - 1.647 * j;
            float x = side * 2.57f;
            float h = r(.169, .277);
            slab(x, y, -.04, .893, 1.564, .168, MOSS);
            slab(side * 3.011, y, .117, .107, 1.576, .067, BRONZE, .011, GOLD);
            for (int k = -2; k <= 2; k++) {
                V p{x + r(-.067, .091), y + k * .31f, .106};
                gulab(p, h, 32, k % 2 ? ORANGE : ROSE, j * 32 + k);
                if (k % 2 == 0)
                    gulab(p - X * .342 * side, .136, 23, j % 2 ? CREAM : YELLOW, j * 12 + k);
            }
        }
        for (int j = 0; j < 6; j++) {
            for (int i = 0; i < 3; i++) {
                float x = (3.946 + 3.476 * i) * side, y = -7.436 - j * 3.202;
                float h = 1.32f + r(-.187, .686);
                V p{x, y, .04};
                vegetation(p, h, i % 2 == 0 ? LEAF : MOSS, 1);
                for (int k = 0; k < 7; k++) {
                    V q = p + pol(k * tau / 7 + i, 1.092);
                    if (i == 0 && q.x * side < 3.66)
                        continue;
                    if (k % 3 == 0)
                        vegetation(q, r(.418, .931), MOSS, 1);
                    else
                        gulab(q, r(.321, .522), 43, i % 2 ? ORANGE : ROSE, k + 31 * j + i * 139);
                }
            }
        }
        for (int i = 0; i < 9; i++) {
            float y = -6.682f - i * 2.351f;
            V p{side * 1.654f, y, .041};
            bezel(p, .087, .144, BRONZE, .018, GOLD, 8);
            cone(p + .129 * Z, .081, .039, .188, GOLD, 10);
            orb(p + Z * .367, V{.051, .051, .094}, i % 3 == 2 || filmFrame > 507 + i * 8 ? LAMP : BRASS,
                9, 6);
            cone(p + Z * .453, .114, .014, .078, BRONZE, 10);
            stud(p + Z * .531, .036, GOLD);
        }
        for (int i = 0; i < 12; i++) {
            float h = r(.278, .404), s = i % 2 ? -1 : 1;
            float x = (6.448 + .876f * cosf(2.747f * i) + 1.319f * (i % 3 == 1)) * side;
            float y = -3.67f + 5.881f * fmodf(.679f * i + .126f, 1.f) + .224f * s * (sec - 3.664f);
            seafront::walker(V{x, y, .087}, h, s * PI * .5, i + 3, sec * 4.93f, .791f);
        }
    }
}

void agraSurround() {
    slab(0, 0, -1.67, 190, 190, 1.17, RIVER);
    slab(0, -24, -1.19, 88, 60, 1.17, LEAF);
    slab(0, 35, -1.2, 90, 45, .83, MOSS);
    slab(0, .061, -.563, 28.27, 11.65, .622, BRICK, .082, GOLD);
    for (int s : {-1, 1}) {
        mosque(V{10.966f * s, .12, .048}, -s * PI / 2 + .077f * s);
        for (int j = 0; j < 22; j++) {
            float x = s * (.331 + .624 * j);
            Hold h(V{x, 5.908, -.443}, rz(PI));
            iwan(.62, .45, .353, .433, .048, BRICK, ROSE, NIGHT, 7);
            slab(0, .013, .084, .083, .025, .174, AMBER);
        }
        for (int i = 0; i < 19; i++) {
            Hold k(V{s * 13.45f, -6.f - i * 1.126f, 0}, rz(-s * PI / 2));
            iwan(1.13, 1.076, .874, .97, .296, BRICK, TAN, NIGHT, 9);
            slab(0, .14, 1.069, 1.136, .483, .107, ROSE);
            if (i % 6 == 0)
                kiosk(Z * 1.17, .372, BRICK, BRICK, 8, 0);
        }
        for (int j : {-1, 1}) {
            V q{13.344f * s, 5.218f * j, 0};
            cyl(q, .852, 1.427, BRICK, 8, false);
            kiosk(q + Z * 1.397, .724, BRICK, IVORY);
        }
        for (int k = 0; k < 22; k++) {
            float x = (4.82 + .39 * k) * s;
            for (int j = 0; j < 21; j++)
                slab(x, -5.41 + .524 * j, .061, .369, .514, .021, ((j + k) % 7) ? ROOF : TAN);
        }
        slab(1.212 * s, -16.09, -.041, .91, 21.07, .109, BRICK);
        slab(.821 * s, -16.09, .017, .131, 21.07, .09, IVORY, .023, GOLD);
        for (int j = 0; j < 44; j++)
            slab(1.242 * s, -5.841 - .476 * j, .067, .716, .435, .018, TAN);
        for (int j = 0; j < 14; j++) {
            float y = -6.317 - 1.436 * j;
            cypress(V{1.868f * s, y, .015}, 1.189 + .196 * sinf(j * 43.71), j);
            V q{.827f * s, y, .089};
            cyl(q, .036, .082, BRASS, 8);
            ball(q + Z * .105, .033, AMBER, 7);
        }
        for (int j = 0; j < 6; j++)
            for (int i = 0; i < 3; i++) {
                float y = -7.436 - j * 3.202;
                float x = s * (3.946 + 3.476 * i);
                slab(x, y, -.024, 3.316, 2.926, .062, j % 2 ? MOSS : LEAF);
                for (int k : {-1, 1}) {
                    slab(x + 1.613 * k, y, .018, .11, 2.872, .116, GREEN);
                    slab(x, y + 1.425 * k, .02, 3.272, .122, .114, GREEN);
                }
            }
    }
    courtyard();
    riverbank();
    for (int k : {-1, 1})
        for (int i = 0; i < 24; i++) {
            V a{(2.625f + i * .424f) * k, -5.629, .064};
            cyl(a, .048, .141, BRONZE, 8);
            ball(a + Z * .166, .054, LAMP, 9);
        }
    chadar(filmFrame);
    citySkyline(29);
}
void ensemble(float t) {
    agraSurround();
    gear(Z * .071, 4.696, 161, .147, .294 * t, BRONZE, GOLD, 16, .382, 2);
    for (int s : {-1, 1})
        for (int k : {-1, 1})
            gear(V{4.07f * s, 4.07f * k, .063}, 1.093, 38, .193, -t * 1.24, BRASS, GOLD, 9, .366, 1);
    float h = .688 * sm(-1.124, 1.25, t) + .045;
    bevelRect(Z * (h - .75), 9.434, 9.434, .75, .361, MARBLE);
    bevelRect(Z * (h - .094), 9.539, 9.539, .095, .351, IVORY);
    for (int i = 0; i < 4; i++) {
        Hold a(O, rz(i * PI / 2));
        for (int j = -12; j <= 12; j++) {
            float x = j * .343;
            slab(x, -4.728, h - .49, .307, .029, .326, CREAM);
            slab(x, -4.747, h - .496, .268, .019, .291, MARBLE);
            if (j % 3 == 0) {
                Hold u(V{x, -4.762f, h - .337f}, rx(PI / 2));
                rhomb(O, X * .037, Y * .073, .009, GOLDLEAF);
            }
        }
        for (int v = -6; v <= 6; v++) {
            Hold n(V{v * .13f, -4.841f, h - .036f}, rx(PI / 2));
            rhomb(O, X * .063, Y * .031, .012, BRASS);
        }
        slab(0, -4.713, h - .142, 8.692, .099, .054, BRASS, .012, GOLD);
        slab(0, -4.701, h - .542, 8.65, .067, .033, GOLDLEAF);
        for (int j = 0; j < 14; j++)
            slab(0, -4.713 - j * .061, h - .049 * (j + 1), 2.21, .27, .054, j % 3 ? MARBLE : IVORY,
                 .009);
        for (int k = -8; k <= 8; k++) {
            slab(k * .454f, -3.979, h + .003, .014, 1.492, .008, BRASS);
            V q{k * .454f, -4.49, h + .003};
            cyl(q, .032, .107, GOLDLEAF, 8);
            ball(q + Z * .137, .038, AMBER, 8);
        }
        for (int k = 0; k < 5; k++)
            slab(0, -3.256 - .279 * k, h + .003, 7.938, .014, .008, BRASS);
        slab(0, -4.378, h + .002, 8.689, .036, .006, GOLD);
    }
    for (int i = 0; i < 4; i++) {
        float x = (i % 2 ? 4.24 : -4.24), y = (i < 2 ? -4.24 : 4.24);
        minaret(x, y, t - .23 * i);
    }
    mamTaj(h - 3.426 * (1 - windup(-1.562, 2.313, t)), t);
}
void agra() {
    cut(360, 614);
    float t = sec;
    fr.haze = F{.165, .297, .366, .025};
    fr.sky = F{.331, .566, .846, .87};
    fr.tint = F{1, .702, .41, 1};
    fr.mix = F{.412f, .691, .932, 1.731f};
    fr.fx = F{.839, 1.06, 1, 1};
    if (filmFrame < 461) {
        float q = soft(sec * 24 / 101.);
        float d = 6.496 + 10.433 * q;
        float z =
            .723 - 3.426 * (1 - windup(-1.562, 2.313, t)) + 2.943 + 1.425 * (windup(.77, 3.24, t) - 1);
        orbit(V{ler(-.516, 0, sm(0, .6, q)), 0,
                z + 1.425f - .43f * sm(.119, .559, q) + .674f * sm(.57, .98, q)},
              d, ler(141, -7, q), ler(73, 7, q), 42, .082 + .071 * q, -.19, ler(-15, 3, q));
        sun(155 - 36 * q, 21 + 8 * q, 1.896, .083);
        fr.point = F{.51, -.03, z + 1.95, 1.18f * sm(.56, .21, q)};
        fr.other.x = d * .79;
        fr.haze.w = .029;
    } else {
        const float n = filmFrame - 461;
        struct Track {
            float f, x, y, z, d, a, e, lens, roll, iris, shift;
        };
        Track K[] = {{-6, 0, 0, 5.335, 16.651, -3.04, 8.765, 42, 2.518, .151, -.19},
                     {0, 0, 0, 5.335, 16.929, -7, 7, 42, 3, .153, -.19},
                     {12, -.028, -.156, 5.043, 18.117, -16.53, 6.591, 42, 4.17, .149, -.297},
                     {33, -.119, -.967, 3.717, 26.809, -35.733, 18.77, 42.874, 7.611, .162, -.199},
                     {57, -.303, -1.529, 3.343, 33.257, -39.196, 24.76, 43.134, 6.84, .211, .461},
                     {85, 0, -1.944, 3.123, 34.649, -23.268, 17.21, 42.13, .761, .244, .833},
                     {110, 0, -1.714, 2.668, 32.732, -5.74, 5.17, 39.463, -2.026, .226, -.417},
                     {128, 0, -1.631, 2.49, 31.898, -.193, -.137, 38.71, -.177, .231, -1.19},
                     {142, 0, -1.333, 2.427, 30.672, .573, -1.696, 38.796, .62, .239, -1.382},
                     {156, 0, -1.278, 2.361, 29.622, 2.749, -1.937, 38.699, 1.163, .239, -1.379},
                     {169, 0, -1.151, 2.547, 28.56, 6.863, -1.741, 39.111, 2.189, .234, -1.37}};
        int k = 1;
        while (n > K[k + 1].f)
            k++;
        auto a = K[k - 1], b = K[k], c = K[k + 1], d = K[k + 2];
        auto interp = [&](float Track::*member) {
            float L = c.f - b.f, p = (n - b.f) / L;
            float u = L * (c.*member - a.*member) / (c.f - a.f),
                  v = L * (d.*member - b.*member) / (d.f - b.f);
            float x = b.*member, y = c.*member;
            return x + p * (u + p * (3 * (y - x) - 2 * u - v + p * (u + v + 2 * (x - y))));
        };
        float dist = interp(&Track::d);
        V target{interp(&Track::x), interp(&Track::y), interp(&Track::z)};
        orbit(target, dist, interp(&Track::a), interp(&Track::e), interp(&Track::lens),
              interp(&Track::iris), interp(&Track::shift), interp(&Track::roll));
        fr.other.x = dist * ler(.79, .844, sm(0, 71, n));
        float p = sm(0, 150, n);
        sun(119 + 72 * sm(0, 105, n) + 18 * p, ler(29, 15.632, p), ler(1.896, 2.11, p),
            ler(.083, .103, p));
        fr.haze.w = .029 - .0081f * sin(PI * p);
        fr.mix.y = ler(.691, .761, p);
        fr.point = F{.083, -5.19, 2.397, .677f * sm(7, 84, n)};

        titleCard(2, 498, 598, .271, .818, 1.014);
        fr.ctl.y = 3;
        fr.ctl.z = sm(42, 123, n);
    }
    flock(V{-6, -5.44, 4.41}, 1.48, t - 5, 1.722, 13);
    ensemble(t);
    motes(4347, 1.41);
}
