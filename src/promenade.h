#pragma once
#include "craft.h"
// Miniature cam-driven figures. The levers at knees & shoulders have opposing phase.
namespace seafront {
void walker(V p, float h, float angle, int id, float step, float stride, bool stand = false) {
    Hold human(p, rz(angle) * sca(h));
    int jackets[] = {TEAL, CREAM, MOSS, ROOF, ROSE, IVORY, BLUE, ORANGE, RED, ENAMEL, WALNUT, JADE};
    int shirt = jackets[id % 12], cloth = id % 4 ? INK : DARKGOLD;
    float phase = step + id * 4.816;
    float up = stand ? 0 : .024f * (1 - cosf(phase * 2));
    V waist{0, 0, .417f + up};
    float sw = stand ? 0 : stride;
    for (int k : {-1, 1}) {
        float m = k * sinf(phase) * sw;
        V hip = waist + Y * (.067 * k);
        V foot{.233f * m, .081f * k, .061f + sw * .144f * max(0.f, k * cosf(phase))};
        V knee = ler(hip, foot, .5) + X * (.029 + .062f * sw * max(0.f, k * cosf(phase)));
        rod(knee, hip, .061, cloth, 5);
        rod(knee, foot, .052, cloth, 5);
        orb(foot + X * .017, V{.092, .051, .056}, BRONZE, 6, 4);
        V shoulder = waist + Z * .31 + Y * (k * .107f);
        V elbow = shoulder - X * (.079f * m) - Z * .181;
        V hand = elbow + X * (.053f - .07f * m) - Z * .12;
        rod(shoulder, elbow, .046, shirt, 5);
        rod(elbow, hand, .039, BRASS, 5);
        ball(hand, .044, GOLDLEAF, 6);
    }
    cone(waist - Z * .054, .141, .157, .377, shirt, 7);
    if (id % 5 == 2)
        cone(waist - Z * .308, .207, .122, .385, shirt, 8);
    cyl(waist + Z * .31, .096, .075, IVORY, 9);
    orb(waist + Z * .461, V{.101, .098, .137}, DARKGOLD, 7, 5);
    orb(waist + Z * .504 - X * .024, V{.119, .116, .116}, id % 6 == 1 ? CREAM : WALNUT, 7, 4);
    if (id % 3 == 0)
        slab(.057, 0, waist.z + .513, .227, .224, .036, BRONZE, .017, GOLD);
    if (id % 4 == 1)
        ball(waist + Z * .629, .049, ROSE, 6);
    if (id % 5 == 2)
        bar(waist + V{.121, -.127, .031}, waist + V{.122, .119, .34}, .093, .044, ROSE);
}
void doubleDeck() {
    // Driver's cab, drop windows, hand rails and tyres
    slab(0, 0, .044, 1.698, .481, .184, RAIL, .048, BRASS);
    slab(-.009, 0, .141, 1.735, .473, .632, RED, .046, BRONZE);
    slab(-.012, 0, .756, 1.748, .515, .095, RED, .047, IVORY);
    slab(-.022, 0, .842, 1.654, .484, .044, CREAM, .023);
    slab(0, 0, .458, 1.761, .493, .065, CREAM, .008, GOLD);
    slab(0, 0, .167, 1.746, .493, .032, WINE, .012);
    for (int side : {-1, 1}) {
        float y = side * .24f;
        for (int k = 0; k < 2; k++) {
            for (int j = 0; j < 9; j++) {
                float a = .71f - j * .179f;
                float z = .259f + k * .309;
                slab(a, y, z, .153, .021, .159, (j + k) % 4 == 0 ? AMBER : GLASS, .007, BRASS);
                slab(a, y + .011 * side, z + .115, .159, .009, .013, IVORY);
            }
            for (int l = 0; l < 8; l++)
                slab(.794 - .177 * l, y, .233 + .316 * k, .019, .014, .197, RED);
        }
        for (float j : {.558f, -.518f}) {
            V a{j, y * .891f, .116};
            rod(a, a + Y * (side * .061f), .117, INK, 14);
            rod(a + Y * (side * .059f), a + Y * (side * .072f), .071, RAIL, 14);
            rod(a + Y * (side * .073f), a + Y * (side * .079f), .038, PLATINUM, 14);
        }
        slab(-.649, y + .019 * side, .205, .193, .017, .252, RAIL);
        slab(-.649, y + .033 * side, .238, .021, .024, .224, BRASS);
        slab(.871, .103 * side, .29, .181 * .033, .183, .213, GLASS);
        slab(.868, .104 * side, .569, .014, .173, .162, DIM);
        ball(V{.876f, .155f * side, .191}, .024, LAMP, 8);
        ball(V{-.872f, .159f * side, .179}, .024, RED, 8);
    }
    for (int k = 0; k < 4; k++)
        slab(.876, 0, .132 + k * .031, .023, .196, .017, IVORY);
    slab(.873, 0, .516, .029, .394, .049, NIGHT);
    for (int i = -4; i <= 4; i++)
        slab(.893, i * .026, .527, .014, .017, .026, DIM);
}
void lamp(V p, float h) {
    Hold a(p, sca(h));
    bezel(O, .067, .083, RAIL, .016, BRASS, 12);
    cone(Z * .077, .047, .023, .221, RAIL, 9);
    cyl(Z * .24, .023, .603, RAIL, 8);
    for (int i = 0; i < 3; i++)
        cyl(Z * (.17 + .31 * i), .038, .026, BRASS, 8);
    for (int i : {-1, 1}) {
        V q{.183f * i, 0, .868};
        rod(Z * .821, q, .016, DARKGOLD, 7);
        rod(Z * .72, q, .009, BRASS, 6);
        bezel(q, .061, .027, RAIL, .011, BRASS, 11);
        orb(q + Z * .072, V{.051, .051, .071}, LAMP, 9, 6);
        cone(q + Z * .123, .078, .016, .047, RAIL, 12);
        stud(q + Z * .174, .018, BRASS);
    }
    cone(Z * .814, .034, .002, .286, BRONZE, 10);
}
void cabana(V p, float angle, int m) {
    Hold a(p, rz(angle));
    cyl(O, .019, .666, BRONZE, 7);
    bezel(Z * .061, .121, .037, BRASS, .009, GOLD, 10);
    for (int j = 0; j < 16; j++) {
        V u = pol(j * PI / 8, .437, .616), v = pol((j + 1) * PI / 8, .437, .616);
        g.tri(u, v, Z * .763, j % 2 ? m : IVORY);
        g.quad(u, v, v - Z * .041, u - Z * .041, j % 2 ? m : IVORY);
        rod(u, Z * .761, .004, BRASS, 4);
    }
    stud(Z * .754, .021, GOLD);
    slab(0, 0, .067, .536, .367, .146, WOOD, .017, BRASS);
    slab(0, 0, .209, .581, .417, .043, IVORY);
    for (int i = -2; i <= 2; i++) {
        for (int k = -1; k <= 1; k++)
            ball(V{i * .096f, k * .11f, .287}, .054, (k + i) % 3 ? ORANGE : ROSE, 6);
    }
}
void street(float t) {
    Rnd r{61783};
    for (int s : {-1, 1}) {
        for (int k = 0; k < 6; k++) {
            V q{(1.468f + k * 2.14f) * s, 3.117, .663};
            lamp(q, 1.279);
        }
        for (int k = 0; k < 5; k++) {
            V q{s * 5.149f, -2.295f + k * 1.046f, .646};
            if (k % 2 == 0)
                lamp(q, .986);
            else {
                slab(q.x, q.y, q.z + .057, .218, .719, .094, WALNUT, .016, BRASS);
                slab(q.x + .079 * s, q.y, q.z + .122, .053, .724, .155, TEAL);
            }
        }
        for (int k = 0; k < 2; k++) {
            float x = s * (4.422f + 1.021f * k);
            V q{x, 2.026, .652};
            cabana(q, -.128f * s, k ? WINE : TEAL);
            walker(q + V{.264f, .144f, 0}, .359, -2.1, k + 3, t, .2f, true);
            walker(q + V{-.194f, -.437f, 0}, .343, .71, k * 6 + 2, t, .3f, true);
        }
        for (int j = 0; j < 17; j++) {
            float y = 2.394f + .279f * (j % 2) + r(-.029, .029);
            float h = r(.25, .362);
            float v = r(.277, .363);
            float x = (j * .91f - 7.972f + r(-.323, .207)) * s + s * t * v;
            if (s < 0)
                y += .144;
            walker(V{x, y, .653f}, h, s == 1 ? .079 : PI - .044, j + (s + 1) * 8, t * v * 13.58f, .689);
        }
        for (int j = 0; j < 5; j++) {
            float x = s * (4.483f - j * .346f - (j >= 2 ? .337f : .0f) + r(-.059, .051));
            float y = r(-2.906, -2.361);
            if (j == 1)
                y += .346;
            walker(V{x, y, .655f}, j == 4 ? .221 : r(.271, .331), r(-2.58, -.495), j * 3 + (s + 1) * 4,
                   t, .3, true);
        }
        for (int j = 0; j < 6; j++) {
            V p{s * (1.339f + .352f * j), -3.198f, .677};
            V prev = p;
            for (int k = 1; k <= 5; k++) {
                V u = p + X * (k * .071f * s) - Z * (.066 * sinf(PI * k / 5.f));
                rod(prev, u, .009, BRONZE, 4);
                prev = u;
            }
        }
    }
}
} // namespace seafront
