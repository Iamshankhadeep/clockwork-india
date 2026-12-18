#pragma once
#include "hampi.h"
#include "promenade.h"
namespace madurai {
int palette(int k) {
    int tones[] = {JADE, RED, IVORY, FROST, BLUE, TEAL, GOLDLEAF, CREAM, ROSE, OXIDE};
    return tones[abs(k) % 10];
}
void figure(V p, float s, int k, int lod) {
    Hold q(p, sca(s));
    int m = palette(k), cloth = palette(k + 3);
    if (lod) {
        for (int j : {-1, 1}) {
            rod(V{j * .096f, 0, .131}, V{j * .112f, .018f, .029}, .036, m, 6);
            rod(V{j * .058f, 0, .322}, V{j * .154f, -.024f, .263f}, .029, m, 6);
            rod(V{j * .154f, -.024f, .263f}, V{j * .116f, -.071f, k % 2 ? .373f : .191f}, .025, m, 6);
            ball(V{j * .116f, -.071f, k % 2 ? .373f : .191f}, .029, BRASS, 6);
            orb(V{.071f * j, -.055f, .401f}, V{.023, .019, .047}, GOLD, 6, 3);
        }
        cyl(Z * .099, .122, .044, BRASS, 9);
        cyl(Z * .211, .081, .026, GOLD, 9);
        orb(V{0, -.074, .269}, V{.069, .021, .024}, GOLD, 6, 3);
    }
    cone(Z * .065, .141, .068, .158, cloth, 9, false);
    cone(Z * .208, .062, .104, .132, m, 8, false);
    orb(Z * .402, V{.081, .084, .092}, m, 8, 4);
    cone(Z * .456, .089, .008, .159, BRASS, 7, false);
}
void yali(V p, float size, int m, bool detail) {
    Hold a(p, sca(size));
    orb(O, V{.264, .159, .173}, m, 10, 5);
    slab(0, -.09, -.101, .269, .269, .147, RED, .031, GOLD);
    if (detail) {
        for (int j = -2; j <= 2; j++)
            cone(V{j * .051f, -.221f, -.152f}, .007, .028, .104, IVORY, 5);
    }
    for (int k : {-1, 1}) {
        ball(V{.098f * k, -.122f, .042f}, .074, IVORY, 8);
        ball(V{.098f * k, -.181f, .049f}, .033, NIGHT, 7);
        rod(V{.057f * k, -.141f, .092f}, V{.237f * k, -.108f, .214f}, .027, BRASS, 6);
        cone(V{.198f * k, 0, .061}, .116, .01, .275, BRASS, 7, false);
    }
    finial(Z * .148, .071, GOLD, 0);
}
void roofEnds(float z, float w, float d, int n, int lod) {
    float h = d * .429;
    slab(0, 0, z, w + .219, d + .172, .268, BLUE, .063, GOLDLEAF);
    {
        Hold a(Z * (z + .255), ry(PI / 2));
        cyl(-Z * w * .506, h, w * 1.012, TEAL, 28);
    }
    for (int k = -10; k <= 10; k++) {
        float a = k * PI / 20;
        V t{0, h * sinf(a), z + .259f + h * cosf(a)};
        rod(t - X * .5 * w, t + X * .5 * w, .022, k % 2 ? GREEN : JADE, 5);
    }
    for (int j = -n / 2; j <= n / 2; j++) {
        float x = j * w / (n + 1);
        {
            Hold q(V{x, 0, z + .241f}, ry(PI / 2));
            ring(-Z * .041, h + .024, .07, .082, BRASS, 18);
        }
        finial(V{x, 0, z + .293f + h}, .102, GOLD, lod);
    }
    for (int s : {-1, 1}) {
        Hold h1(V{s * .501f * w, 0, z + .198f}, rz(s * PI / 2));
        yali(Z * .164, d * 1.39, JADE, lod);
    }
}
void gopuram(V p, float s, float time, float turn, int count, int lod) {
    Hold a(p, rz(turn) * sca(s));
    float u0 = windup(-.161, 2.459, time);
    float bottom = 2.043 * (u0 - 1);
    const float base = 6.127;
    {
        Hold b(Z * bottom);
        slab(0, 0, 0, base, 3.024, 2.176, STONE, .081, BRASS);
        for (int j : {-1, 1}) {
            Hold f(O, rz(j < 0 ? 0 : PI));
            slab(0, -1.573, 0, 1.289, .201, 1.929, NIGHT, .06, BRONZE);
            for (int i = 0; i < 4; i++)
                xzpanel(0, -1.679 - .046 * i, 0, 1.371 + .128 * i, 1.764 + .082 * i, .066,
                        i % 2 ? BRASS : TAN, .067);
            slab(0, -1.684, 0, .826, .019, 1.411, AMBER);
            for (int k = -4; k <= 4; k++)
                slab(k * .099, -1.704, 0, .043, .041, 1.411, BRONZE);
            for (int k : {1, -1})
                for (int i = 0; i < 3; i++) {
                    float x = k * (1.231f + .733f * i);
                    hampi::templePost(V{x, -1.573f, 0}, 2.247, lod, TAN);
                    if (i > 0 && lod)
                        figure(V{x - k * .348f, -1.594f, .526f}, 1.794, 3, 1);
                }
        }
        for (int j = 0; j < 3; j++)
            slab(0, 0, 2.106 + .082 * j, base + .087 * j, 3.14 + .122 * j, .086, j == 1 ? BRASS : IVORY,
                 .021, GOLD);
    }
    float top = 2.317 + bottom;
    float ww = 0, dd = 0;
    for (int level = 0; level < count; level++) {
        float u = level / float(count - 1);
        float w = base * (1 - .529 * u - .085f * sinf(u * PI)), d = 3.041f * (1 - .47 * u);
        ww = w;
        dd = d;
        float t = windup(1.614 + .322 * level, 2.521 + .345 * level, time);
        float h = .842 - .221 * u;
        top += h * (t - 1);
        {
            Hold storey(Z * top, rz((1 - t) * ((level % 2) ? .318 : -.318)));
            int wall = level % 3 ? TEAL : BLUE;
            slab(0, 0, 0, w, d, h, wall, .029, BRASS);
            for (int i = 0; i < 3; i++) {
                slab(0, 0, .012 + i * .066, w + .444 - i * .124, d + .341 - i * .09, .076,
                     i == 0   ? BRASS
                     : i == 1 ? RED
                              : JADE,
                     .013, GOLDLEAF);
            }
            for (int k = 0; k < 4; k++) {
                if (!lod && k == 2)
                    continue;
                Hold face(O, rz(PI / 2 * k));
                float length = k % 2 ? d : w, y = -.501 * (k % 2 ? w : d);
                int n = (int)(length / (lod ? .363 : .561));
                if (n % 2 == 0)
                    n++;
                float gap = length / n;
                for (int i = -n / 2; i <= n / 2; i++) {
                    Hold feature(V{i * gap, y, .161f}, rx(-(1 - t) * .68));
                    if (lod && k == 0) {
                        slab(0, -.016, .042, .077, .074, h - .206, palette(i * 3 + level * 7), .017,
                             BRASS);
                        slab(0, -.127, .036, gap * .916, .271, .068, IVORY, .011, GOLDLEAF);
                    }
                    if (i == 0 && k % 2 == 0) {
                        slab(0, -.095, .018, gap, .191, h - .162, INK);
                        xzpanel(0, -.193, .04, gap * .99, h - .223, .037, GOLD);
                        slab(0, -.211, h * .31, .132, .023, .184, level % 2 ? DIM : AMBER);
                    } else {
                        int color = (abs(i) * 7 + level * 11 + 2 * k) % 10;
                        float f = i % 2 ? .92f : 1.126f;
                        figure(V{0, -.156, .071}, (h - .2) * 1.536 * f, color,
                               lod && k != 2 && (i % 2 == 0));
                    }
                    if (lod && k != 2) {
                        if ((i + n / 2) % 3 == 0)
                            yali(V{0, -.168f, h - .171f}, .657, palette(1 + level * 11 + i), 0);
                        else {
                            V m{0, -.134f, h - .204f};
                            cone(m, .119, .017, .198, palette(3 + level * 7 + i), 7, false);
                        }
                    }
                }
                for (int k : {-1, 1}) {
                    V q{k * length * .499f, y, -.061f};
                    cyl(q, .115, h * .891, BRICK, 8, false);
                    ball(q + Z * .264, .107, GOLD, 7);
                    if (lod)
                        finial(q + Z * (h - .084), .097, BRASS, 0);
                }
            }
        }
        top += h;
    }
    {
        Hold crown(Z * (top - .016));
        roofEnds(0, ww, dd, 7, lod);
    }
}
void lotus(V p, float t) {
    Hold a(p, rz(-t * .132));
    gear(O, 1.372, 64, .115, .23 * t, BRONZE, GOLD, 12, .361, 2);
    bezel(Z * .105, 1.234, .101, TEAL, .027, GOLD, 108);
    // Enamel set into a chased brass lamp stand. Inlaid petals index the dial.
    cyl(Z * .2062, 1.189, .004, TEAL, 144);
    ring(Z * .207, 1.207, .021, .015, DARKGOLD, 144, .006, GOLD);
    ring(Z * .209, 1.073, .018, .012, BRASS, 144, .004, GOLD);
    ring(Z * .21, 1.036, .015, .011, BRONZE, 144, .004, BRASS);
    bezel(Z * .209, .534, .015, GOLD, .006, BRASS, 99);
    {
        Hold surround(Z * .211, rz(.07 * t));
        for (int i = 0; i < 36; i++) {
            Hold flower(O, rz(i * PI / 18));
            V center = X * .764;
            rhomb(center, X * .251, Y * .067, .026, GOLD, DARKGOLD);
            rhomb(center + Z * .023, X * .167, Y * .047, .018, BRASS, BRONZE);
            V rim = X * .961;
            stud(rim + Z * .014, .018, GOLD);
            if (i % 3 == 0)
                orb(center + Z * .044, V{.051, .023, .018}, i % 6 == 0 ? RUBY : JADE, 10, 5);
        }
    }
    ring(Z * .209, .521, .039, .022, BRONZE, 96, .009, BRASS);
    ring(Z * .209, .459, .032, .018, GOLD, 72, .006, BRASS);
    bezel(Z * .222, .241, .042, BRONZE, .016, BRASS, 57);
    marks(Z * .211, 1.18, 96, .013, .021, BRASS, .105, .15 * t, 4);
    for (int j = 0; j < 3; j++)
        for (int k = 0; k < 13; k++) {
            float u = .103f + .897f * sm(-.831 + j * .33, 1.17 + j * .233, t);
            float a = k * tau / 13 + j * .23f;
            Hold b(pol(a, .13 + j * .032, .221f + .024f * j),
                   rz(a) * ry(-1.304f + u * (1.253f - .423f * j)));
            vector<V> edge1, edge2, line;
            for (int i = 0; i <= 24; i++) {
                float v = i / 24.f;
                float d = powf(max(0.f, sinf(PI * v)), .75);
                V center{v * (.897f - .089f * j), 0, .154f * v * v - .087f * d};
                V l = center + Y * d * .23 + Z * d * .124, r = l - Y * d * .46;
                if (i) {
                    g.quad(line.back(), center, l, edge1.back(), BRASS);
                    g.quad(line.back(), center, r, edge2.back(), GOLD);
                }
                line.push_back(center);
                edge1.push_back(l);
                edge2.push_back(r);
            }
            tube(edge1, .009, GOLD, 5);
            tube(edge2, .009, GOLD, 5);
            tube(line, .007, IVORY, 4);
        }
    ball(Z * .519, .179, AMBER, 24);
    ball(Z * .683, .069, GLOW, 14);
}
void vilakku(V p, float h, int n) {
    Hold column(p, sca(h));
    bezel(O, .127, .041, BRONZE, .011, GOLD, 16);
    lathe(Z * .037,
          {{.102, 0},
           {.101, .027},
           {.071, .044},
           {.054, .066},
           {.052, .136},
           {.068, .161},
           {.049, .19},
           {.023, .24},
           {.022, .789},
           {.039, .827},
           {.003, .973}},
          BRASS, 11);
    for (int j = 0; j < n; j++) {
        float z = .363f + .401f * j / (n - 1), r = .135f - .061f * j / (n - 1);
        cone(Z * z, .041, r, .061, BRONZE, 18);
        ring(Z * (z + .059), r, .014, .013, GOLD, 23);
        for (int i = 0; i < 6; i++) {
            V q = pol(i * PI / 3 + j * .371, r, z + .071);
            orb(q + Z * .029, V{.013, .013, .024 + .009f * sinf(T * 7.66f + i + 2 * j)},
                i % 2 ? AMBER : LAMP, 6, 4);
        }
    }
    finial(Z * .78, .061, GOLD, 1);
}
void vimana(V p, float s) {
    Hold crown(p, sca(s));
    for (int k = 0; k < 3; k++) {
        float w = 2.216 - .366 * k;
        float z = .447f * k;
        slab(0, 0, z, w, w, .431, GOLD, .041, BRASS);
        slab(0, 0, z + .298, w + .19, w + .19, .097, BRONZE, .019, GOLD);
        slab(0, 0, z + .368, w + .244, w + .244, .087, GOLDLEAF, .031, BRASS);
        for (int j = 0; j < 4; j++) {
            Hold side(O, rz(j * PI / 2));
            for (int l = -2; l <= 2; l++) {
                V x{l * w / 5.f, -w * .513f, z + .043f};
                cyl(x, .066, .231, BRASS, 6);
                orb(x + V{0, -.082, .134}, V{.071, .036, .078}, GOLD, 7, 4);
                if (l % 2 == 0)
                    cone(x + Z * .238, .118, .042, .147, GOLD, 8);
            }
        }
    }
    {
        Hold roof(Z * 1.339, rz(PI / 8));
        bezel(O, .816, .142, GOLDLEAF, .034, GOLD, 8);
        bezel(Z * .14, .763, .178, BRONZE, .031, BRASS, 8);
        lathe(Z * .307,
              {{.672, 0},
               {.813, .092},
               {.791, .193},
               {.656, .323},
               {.62, .416},
               {.439, .538},
               {.323, .572},
               {.081, .626}},
              GOLD, 8);
        for (int i = 0; i < 8; i++) {
            Hold ridge(O, rz(i * PI / 4));
            rod(V{.793, 0, .426}, V{.376, 0, .868}, .039, BRASS, 6);
            ball(V{.761, 0, .477}, .057, GOLD, 6);
            finial(V{.831, 0, .172}, .071, GOLD, 0);
            for (int j = 0; j < 4; j++)
                ball(V{.686f - .072f * j, 0, .514f + .091f * j}, .041, BRASS, 7);
        }
        finial(Z * .882, .157, GOLD, 1);
    }
}
void courtLife(float t) {
    Rnd r{97325};
    for (int s : {-1, 1}) {
        vimana(V{5.318f * s, 3.076f, 2.613f}, s > 0 ? 1.17 : .931);
        // A passage from the inner pool to the flower stalls and outlying towers.
        for (int i = 0; i < 12; i++) {
            V wall{13.421f * s, -2.333f - i * .868f, -.077f};
            if (i < 5)
                continue;
            for (int j = -1; j <= 1; j++)
                slab(wall.x, wall.y + j * .284, wall.z, .543, .287, 1.642, j ? MARBLE : BRICK);
            slab(wall.x, wall.y, 1.516, .693, .869, .12, GOLDLEAF);
            if (i % 2 == 1)
                finial(wall + Z * 1.761, .129, BRASS, 0);
        }
        for (int j = 0; j < 24; j++)
            for (int i = 0; i < 12; i++) {
                float x = 9.071f + i * .654f;
                float y = -14.712f + j * .691f;
                colour(r(83, 141));
                slab(s * x, y, -.032, .646, .683, .071, i % 3 ? STONE : SLATE, .013, BRONZE);
            }
        colour(0);
        for (int i = -4; i <= 2; i++) {
            float y = -5.188 + i * 1.739;
            V a{s * 11.568f, y, .072};
            if (i % 3 == 0) {
                palm(a, r(2.161, 3.096), MOSS);
                for (int j = -1; j <= 1; j++)
                    vegetation(a + Y * .371 * j, .461, LEAF, 1);
            } else {
                Hold stall(a, rz(-s * PI / 2));
                slab(0, 0, 0, 1.29, .654, .251, WOOD, .021, BRASS);
                slab(0, 0, .229, 1.358, .723, .066, IVORY, .019, BRASS);
                for (int l = -3; l <= 3; l++)
                    for (int k = -1; k <= 1; k++)
                        orb(V{.173f * l, k * .176f, .332}, V{.088, .071, .082},
                            ((i + l + k) % 3) ? ORANGE : ROSE, 7, 4);
                for (int l = -3; l <= 3; l++) {
                    V q{l * .211f, -.526f, .79f}, v{.096, 0, 0};
                    V e{q.x, .432, .988};
                    g.quad(q - v, q + v, e + v, e - v, l % 2 ? CREAM : i < 0 ? WINE : TEAL);
                    rod(q - v, e - v, .019, BRASS, 6);
                    if (l == -3 || l == 3) {
                        cyl(V{q.x, .319, .187}, .026, .784, WOOD, 8);
                        ball(q, .036, AMBER, 8);
                    }
                }
            }
        }
        for (int i = 0; i < 26; i++) {
            V a{s * r(9.187f, 10.884f),
                -13.69f + (i % 17) * .686f + (i % 5 ? .093f : 0.f) * (i % 2 ? 1 : -1) * sec, .044f};
            seafront::walker(a, r(.351f, .487f), i % 2 ? PI / 2 : -PI / 2, 23 * i, sec * 6.443, .731,
                             i % 5 == 0);
        }
        for (int i = 0; i < 16; i++) {
            V p{s * r(15.61f, 22.673f), r(-11, 3), .0f};
            if (i % 4)
                urbanBlock(p, r(.728f, 1.718f), r(1.136f, 2.013f), r(.966f, 3.871f), r.pick(7), r, 2);
            else
                palm(p, r(2.665f, 5.043f));
        }
        Hold rise(-Z * (4.053f * (1 - sm(-.073, .869, t))));
        for (int j = 0; j < 11; j++) {
            V p{(5.689f - j * .383f) * s, -1.299f, 1.362};
            if (j == 0 || j == 10)
                vilakku(p, 1.361, 4);
        }
        for (int j = 0; j < 3; j++) {
            V p{6.618f * s, -3.759f - 2.398f * j, .196};
            vilakku(p, 1.083, 3);
        }
    }
}
void procession(float w, float d, int index) {
    if (index == 2)
        return;
    Rnd r{unsigned(3894 + index * 887)};
    for (int i = 0; i < 26; i++) {
        float x = r(-.458, .458) * w;
        int j = r.pick(9);
        if (j % 4 == 0 || j == 1)
            continue;
        float z = .096f * (j + 1);
        V p{x, d + .171f * j, z};
        if (index == 0 && abs(x) > 5.371)
            continue;
        seafront::walker(p, r(.333, .433), r(-2.11, -1.04), i * 7 + index, 0, 0, true);
        if (i % 4 == 0) {
            V q = p - Y * .109 + Z * .205;
            bezel(q, .073, .018, BRASS, .006, GOLD, 9);
            orb(q + Z * .052, V{.017, .017, .036}, AMBER, 7, 4);
        }
    }
    if (index != 0) {
        for (int i = -7; i <= 7; i++) {
            float a = i * w / 17;
            V base{a, d + 1.416f, 1.611f};
            if (i % 2)
                figure(base, 1.061, 5 * i, 1);
            else
                yali(base + Z * .378, .552, IVORY, 1);
            V p{a, d + 1.313f, 2.934f};
            V b = p;
            for (int j = 1; j <= 8; j++) {
                V q = p + X * (w / 17 * j / 8) - Z * (.213f * sinf(j * PI / 8));
                rod(b, q, .017, j % 2 ? GOLD : ORANGE, 4);
                if (j == 4) {
                    cyl(q - Z * .123, .008, .142, BRASS, 5);
                    orb(q - Z * .151, V{.034, .034, .051}, AMBER, 6, 4);
                }
                b = q;
            }
        }
    }
}

void tank(float t) {
    Rnd r{5132};
    slab(0, 0, -1, 148, 148, .968, STONE);
    slab(0, -6.9, -.112, 16.2, 10.8, .111, RIVER);
    // Continue the ripples as the tank emerges around the lotus.
    for (int i = 0; i < 4; i++) {
        float a = sm(3.807f, 4.32f, t + 101.f / 24) - i * .143f;
        float u = sm(.0, .996, t);
        float r = (.349f + .569f * a) / .277f + 1.746 * t * sm(0, .148, t);
        if (t < 1)
            ring(V{0, -6.9, .002}, r, .025f * (1 - a) * (1 - u), .003, i % 2 ? TEAL : BRONZE, 96);
    }

    for (int j = 0; j < 4; j++) {
        Hold side(V{0, -6.9f, -4.846f * (1 - sm(-.066f, .79f + .106f * (j % 2), t))}, rz(j * PI / 2));
        float w = j % 2 ? 12.615 : 18.441, d = j % 2 ? 6.41 : 3.889;
        for (int i = 0; i < 9; i++) {
            slab(0, d + i * .171, 0, w, .205, .096 * (i + 1), i % 2 ? STONE : TAN, .017, BRASS);
            if (i % 4 == 0)
                for (int k = -16; k <= 16; k++) {
                    V p{k * w / 34, d + .172f * i, .096f * (i + 1)};
                    bezel(p, .077, .043, BRONZE, .012, GOLD, 9);
                    orb(p + Z * .094, V{.034, .034, .067}, j == 0 && abs(k) < 6 ? AMBER : LAMP, 7, 4);
                }
        }
        procession(w, d, j);
        if (j == 2)
            continue;
        float h = j == 0 ? .336 : 2.183;
        slab(0, d + 1.824, 0, w, 1.21, .857, STONE);
        for (int k = -8; k <= 8; k++)
            hampi::templePost(V{k * w / 17, d + 1.571f, .863f}, h, (k % 3 == 0 && j != 0), IVORY);
        slab(0, d + 1.942, .864 + h, w, 1.45, .16, BRICK, .044, IVORY);
        if (j != 0)
            for (int i = -24; i <= 24; i++) {
                V u{i * w / 49, d + 1.941f, 1.024f + h};
                rod(u - Y * .711, u + Y * .712, .042, ROOF, 5);
                if (i % 3 == 0) {
                    V v = u - Y * .619;
                    finial(v, .106, BRASS, 0);
                    ball(v + Z * .362, .043, LAMP, 7);
                }
            }
    }
    for (int k : {-1, 1}) {
        for (int j = 0; j < 8; j++) {
            float x = k * (3.539f + .81f * j);
            V a{x, .124f, .186f};
            hampi::templePost(a, 1.036, 0, CREAM);
            V b = a + Z * 1.369;
            yali(b, .735, TEAL, false);
            ball(b + Z * .257, .067, AMBER, 8);
        }
        for (int i = 0; i < 36; i++)
            slab(k * (3.555 + .271 * i), -.574, .047, .274, .541, 1.512, i % 2 ? MARBLE : BRICK);
        for (int i = 0; i < 4; i++) {
            float x = k * (4.141f + 2.51f * i);
            V q{x, 2.433f, .031f};
            slab(x, 2.274, 0, 2.681, 3.67, 1.832, IVORY);
            for (int l = 0; l < 6; l++)
                slab(x, 2.274, 1.791 + l * .236, 2.837 - .343 * l, 3.87 - .41 * l, .245,
                     l % 2 ? GOLDLEAF : BRASS, .029, GOLD);
            for (int j = -2; j <= 2; j++)
                finial(q + Y * .391 * j + Z * 3.19, .115);
        }
    }
    for (int i = 0; i < 561; i++) {
        float x = r(-40, 40), y = r(8, 41);
        urbanBlock(V{x, y, 0}, r(.72, 2.246), r(.76, 2.571), r(.841, 3.718), r.pick(8), r,
                   i < 341 ? 2 : 1);
    }
    for (int j = 0; j < 68; j++) {
        V p{r(-25, 25), r(3.62, 15.351), .09};
        if (j % 2 == 0)
            palm(p, r(2.519, 5.535));
        else
            vegetation(p, r(1.264, 4.61), LEAF, 1);
    }
    lotus(V{0, -6.9, .014}, t);
}
void visit() {
    cut(1376, 1529);
    float p = soft(frac), t = sec;
    float q = sm(.183, .705, p);
    float lighting = sm(0.f, 1.321f, t);
    fr.haze = F{.106, .239, .268, .022} * (1 - lighting) + F{.074, .114, .213, .024} * lighting;
    fr.sky = F{.216, .466, .698, .857} * (1 - lighting) + F{.184, .357, .687, 1.04} * lighting;
    fr.tint = F{1, .631, .303, 1} * (1 - lighting) + F{1, .571, .306, 1} * lighting;
    fr.haze.w *= .42f + .58f * lighting;
    fr.mix = F{.431, .701, .917, 1.32} * (1 - lighting) + F{.401, .793, 1.061, 1.537} * lighting;
    fr.fx = F{.779, 1.213, 1.096, 1} * (1 - lighting) + F{.913, 1.135, 1.17, 1} * lighting;
    V target = ler(V{0, -6.91, .511}, V{.366, -.719, 4.391}, q);
    float d = ler(5.718, 40.82, .106 * p + .894 * q);
    orbit(target, d, ler(36, -19, p), ler(27, 6, p), 42.081, .056 + .171 * p, -.143 + q * .746,
          -5 + 6 * p);
    fr.other.x = d * .868;
    sun(ler(169, 326 + 8 * p, lighting), ler(16, 28 - 9 * p, lighting), ler(1.417, 1.208, lighting),
        .091);
    fr.point =
        F{0, ler(-6.91, -3.781, q), ler(.893, 3.61, q), ler(1.581, 4.272, q) + .159 * (1 - lighting)};
    tank(t);
    courtLife(t);
    gopuram(V{0, 2.112, .13}, 1, t, 0, 9, 1);
    for (int s : {-1, 1}) {
        gopuram(V{s * 10.874f, 8.185f + s * 2.306f, .13}, .838f + .046f * s, t - .117 * s, -s * .386, 8,
                0);
        gopuram(V{s * 13.421f, -4.339, .13}, .56, t - .711, PI / 2, 7, 0);
    }
    titleCard(8, 1465, 1527, .5, .864, .994);
    motes(6175, 1.686);
}
} // namespace madurai
