#pragma once
#include "pink.h"
#include "promenade.h"
namespace harbour {
void ship(V q, float w, float yaw, int style) {
    Hold t(q, rz(yaw) * sca(w) * ry(.024 * sinf(2 * T + q.x)));
    // planked hull, gunwales and stem
    int m = style == 1 ? TEAL : WINE;
    auto hull = [](int i, int j, int s) {
        float x = i / 28.f;
        float a = 2 * x - 1;
        float y = powf(max(0.f, sinf(PI * x)), .55f) * (.64f + .13f * (1 - x));
        return V{a * (2.367f + j * .058f), y * (.77f + .064f * j) * s,
                 .122f * powf(abs(a), 3) + .136f * j - .15f};
    };
    for (int i = 0; i < 28; i++) {
        for (int j : {-1, 1}) {
            for (int k = 0; k < 5; k++)
                g.quad(hull(i, k, j), hull(i + 1, k, j), hull(i + 1, k + 1, j), hull(i, k + 1, j),
                       k == 0   ? RED
                       : k == 3 ? IVORY
                                : m);
            V a = hull(i, 5, j), b = hull(i + 1, 5, j);
            rod(a, b, .033, BRASS, 7);
            g.quad(a, b, b - Y * b.y, a - Y * a.y, WOOD);
            rod(a, a + Z * .242, .012, BRASS, 5);
            rod(a + Z * .24, b + Z * .24, .017, IVORY, 5);
            if (i % 2 == 0 && i > 1 && i < 26) {
                Hold tyre(a + Y * j * .04 - Z * .079, rx(PI / 2));
                ring(O, .124, .052, .069, BLACK, 14, .015, RAIL);
            }
        }
    }
    slab(-.114, 0, .533, 3.763, 1.023, .113, IVORY, .031, GOLD);
    for (int k = 0; k < 2; k++) {
        float h = .642 + .625 * k;
        float len = k ? 2.911 : 3.641;
        int n = k ? 8 : 10;
        slab(-.234, 0, h, len, .949, .548, k ? IVORY : MARBLE, .022);
        for (int s : {-1, 1}) {
            for (int i = 0; i < n; i++) {
                float x = -.241 + ((i + .5) / n - .5) * len;
                slab(x, .481 * s, h + .156, .284, .027, .263, (i + k) % 3 ? GLASS : AMBER);
                xzpanel(x, .498 * s, h + .135, .312, .309, .023, m, .028);
                if (i % 2 == 0)
                    slab(x, .511 * s, h + .461, .318, .052, .051, GOLD);
            }
            slab(-.234, .467 * s, h + .068, len, .044, .056, BRASS);
        }
        slab(-.236, 0, h + .534, len + .269, 1.186, .09, k ? m : ROOF, .029, GOLD);
        slab(-.231 + len * .5, 0, h + .148, .054, .887, .286, GLASS);
        for (int j = -2; j <= 2; j++)
            slab(-.197 + len * .5, .194 * j, h + .148, .054, .026, .307, BRASS);
    }
    bezel(V{-.791, 0, 1.868}, .188, .622, TEAL, .03, BRASS, 16);
    cyl(V{-.791, 0, 2.216}, .192, .127, IVORY, 16);
    cyl(V{-.791, 0, 2.449}, .196, .076, RAIL, 16);
    for (int s : {-1, 1}) {
        for (int k = 0; k < 2; k++) {
            float x = k ? -.834f : 1.128f;
            Hold ringpos(V{x, .584f * s, .767}, rx(-s * PI / 2));
            torus(O, .145, .038, ORANGE, 26, 8);
            for (int j = 0; j < 4; j++)
                ring(Z * .016, .146, .078, .022, IVORY, 5, .007, 0, .297, j * PI * .5);
        }
        for (int j = -4; j < 5; j++) {
            rod(V{.397f * j, s * .522f, .649f}, V{.397f * j, s * .522f, 1.16f}, .014, BRASS, 6);
            ball(V{.401f * j, s * .544f, 1.143f}, .017, AMBER, 7);
        }
        for (int j = 0; j < 3; j++)
            rod(V{-1.793f, s * .549f, 1.279f + j * .131f}, V{1.246f, s * .549f, 1.279f + j * .131f},
                .013, IVORY, 5);
        for (int j = 0; j < 15; j++)
            cyl(V{-1.771f + j * .214f, s * .554f, 1.241f}, .014, .38, BRASS, 5);
    }
    for (int j = 0; j < 2; j++) {
        float x = j ? -1.707 : -2.08, z = .913 + j * .641;
        for (int k = -1; k <= 1; k++) {
            V a{x - .019f, k * .279f, z};
            rod(a, a - X * .047, .112, BRASS, 16);
            rod(a - X * .038, a - X * .054, .08, k ? GLASS : DIM, 14);
        }
    }
    for (int v = 0; v < 3; v++) {
        Hold t(V{-1.369f + v * .883f, .312, 1.94}, ry(PI / 2));
        cyl(O, .088, .597, IVORY, 12);
        for (int i = 0; i < 3; i++)
            cyl(Z * (.06f + .219f * i), .097, .063, RED, 12);
    }
    for (int j = 0; j < 7; j++) {
        float y = -.302, z = .649 + j * .079;
        rod(V{-2.176f, y - .087f, z}, V{-2.176f, y + .087f, z}, .011, GOLD);
    }
    for (float y : {-.389f, -.215f})
        rod(V{-2.176f, y, .604f}, V{-2.176f, y, 1.23f}, .014, BRASS);
    V mast{.62, 0, 1.881};
    cyl(mast, .034, .912, BRASS, 8);
    rod(mast + Z * .639 - Y * .351, mast + Z * .639 + Y * .351, .023, GOLD, 7);
    ball(mast + Z * .928, .053, LAMP, 8);
    for (float x : {-1.851f, 1.093f})
        rod(mast + Z * .806, V{x, 0, 1.873}, .009, BRASS, 4);
    for (int j : {-1, 1})
        for (int i = 0; i < 5; i++) {
            vector<V> curve;
            for (int l = 0; l <= 28; l++) {
                float a = l / 28.f;
                curve.push_back(
                    V{2.23f - (6.f + i * .564f) * a,
                      j * (.41f + 1.074f * sqrtf(a) + i * .135f * a + .081f * sinf(14 * a + T * 2 + i)),
                      .008f + .023f * sinf(i + .631f * l + T)});
            }
            tube(curve, i == 0 ? .029 : .014, i % 2 ? FROST : PEARL, 5);
        }
}
void shikhara(V pos, float r, float h) {
    Hold a(pos, sca(r));
    float z = h / r;
    for (int i = 0; i < 6; i++) {
        float u = i / 6.f, r1 = 1 - .801 * u;
        cyl(Z * (z * u), r1, z * .133, SAND, 8, false);
        if (i < 4)
            for (int j = 0; j < 8; j++) {
                Hold edge(pol(PI * j * .25f + .393f, r1 * .932f, z * u), rz(j * PI * .25f + .393f));
                for (int k = -1; k <= 1; k++)
                    slab(0, .173 * k * r1, .013, .027, .099 * r1, z * .081, DARKGOLD);
            }
        cone(Z * (z * (u + .129)), r1 * 1.087, r1 * .876, z * .042, i % 2 ? DARKGOLD : BRASS, 8, false);
    }
    finial(Z * z, .164, GOLD, 0);
}
void spire(V base, float t) {
    float p = windup(.94, 3.629, t);
    Hold h(base + Z * (p - 1) * 4.353, rz(PI / 8));
    cyl(O, .441, 4.716, SAND, 8, false);
    cyl(O, .473, .788, STONE, 8, false);
    for (float z : {.16f, .66f, .82f, 3.549f, 3.673f, 4.107f, 4.452f, 4.722f}) {
        cyl(Z * z, .489, .098, IVORY, 8, false);
        cyl(Z * (z + .079), .496, .027, BRASS, 8, false);
    }
    for (int j = 0; j < 8; j++) {
        Hold post(O, rz(j * PI / 4 + PI / 8));
        xzpanel(0, -.41, .896, .277, 2.632, .024, STONE, .031);
        slab(0, -.416, 1.114, .076, .023, 2.289, BRASS);
        xzpanel(0, -.42, 3.803, .268, .258, .019, BRONZE);
        for (int k = -1; k <= 1; k++)
            slab(k * .077, -.427, 4.247, .049, .025, .147, k == 0 ? DIM : RAIL);
        for (int i = 0; i < 3; i++) {
            Hold band(V{0, -.429f, 3.929f}, rx(PI * .5f) * rz(i * PI / 3));
            rhomb(O, X * .031f, Y * .103f, .014, TAN, BRASS);
        }
        for (int j = 0; j < 31; j++)
            ball(V{.002f, -.431f, 1.111f + j * .077f}, .018f, j % 5 == 0 ? GOLDLEAF : SAND, 6);
        bar(V{0, -.411, 4.493}, V{0, -.633, 4.741}, .092, .093, BRASS, .012);
    }
    cyl(Z * 4.768, .709, .113, BRASS, 8, false);
    cyl(Z * 4.877, .56, .212, TAN, 8, false);
    shikhara(Z * 5.068, .579, .981);
}
void gate(float t) {
    float delay = 1 - windup(-.36, 2.621, t);
    Hold transform(V{0, 0, -4.759f * delay});
    for (int s : {-1, 1}) {
        for (int k : {-1, 1}) {
            V p{1.744f * s, 1.363f * k, 0};
            gear(p, .671, 34, .145, T * .371, BRONZE, GOLD, 6, .29, 1);
            spire(p, t - .19 * s + .138 * k);
        }
        slab(1.652 * s, 0, 0, .643, 2.848, 4.754, SAND, .047, BRASS);
        slab(1.713 * s, 0, 0, .842, 3.067, .563, STONE, .043, BRASS);
    }
    for (int s : {-1, 1}) {
        Hold front(O, rz(s > 0 ? 0 : PI));
        {
            Hold deep(-Y * 1.43);
            for (int j : {-1, 1}) {
                for (int k = 0; k < 14; k++) {
                    V v{1.247f * j, .113f + k * .092f, 2.224f};
                    slab(v.x, v.y, 2.237, .211, .066, .063, BRASS);
                }
            }
            iwan(3.248, 4.693, 2.663, 3.966, 1.43, SAND, BRASS, 0, 51);
            xzpanel(0, -.011, .204, 2.877, 4.071, .048, STONE, .046);
            xzpanel(0, -.037, .232, 2.914, 4.156, .027, CREAM, .024);
            for (int j : {-1, 1}) {
                V p{1.393f * j, -.078f, .74};
                for (int k = 0; k < 29; k++) {
                    Hold edge(p + Z * (k * .119f), rx(PI / 2));
                    rhomb(O, X * .026f, Y * .059f, .021f, BRASS);
                }
                for (int l = 0; l < 12; l++) {
                    float a = l / 11.f;
                    V q{j * (.451f + .893f * a), -.023f, 4.051f + .043f * sinf(2 * a * PI)};
                    stud(q, .036, GOLDLEAF);
                }
            }
            for (int k : {-1, 1})
                goldRosette(V{k * 1.049f, -.041, 3.819}, .194, 12, BRASS, STONE);
            slab(0, -.037, 4.264, 3.445, .143, .096, BRONZE, .025, GOLD);
            slab(0, -.045, 4.342, 3.362, .114, .364, STONE);
            for (int j = -14; j <= 14; j++) {
                Hold panel(V{j * .091f, -.121f, 4.517f}, rx(PI * .5f));
                rhomb(O, X * .044f, Y * .096f, .014f, IVORY, BRASS);
                rhomb(Z * .017, X * .027f, Y * .059f, .011f, BRONZE);
                stud(Z * .033, .012, GOLD);
            }
            xzpanel(0, -.101, 4.361, 2.776, .316, .029, BRASS, .042);
            for (int j = -13; j <= 13; j++) {
                V v{.112f * j, -.047f, 4.696f};
                if (j % 4 == 0)
                    ball(v + Z * .166 - Y * .132, .033, AMBER, 8);
                bar(v - Z * .083, v + Z * .193 - Y * .197, .059, .091, TAN, .014);
                slab(v.x, -.061, 4.947, .077, .14, .201, BRASS);
                cone(V{v.x, -.061f, 5.148f}, .051, .012, .087, TAN, 6, false);
            }
            slab(0, -.123, 4.84, 3.496, .436, .128, TAN, .028, GOLD);
        }
    }
    for (int i = 0; i < 9; i++) {
        float h = 4.441 + i * .058;
        bezel(Z * h, 1.367 - .027 * i, .061, i % 2 ? BRASS : SAND, .012, GOLD, 48);
    }
    {
        Hold d(Z * (4.68f - .64f * (1 - sm(.91, 3.42, t))));
        bezel(O, 1.213, .359, STONE, .074, GOLD, 64);
        orb(Z * .272, V{1.104, 1.104, .381}, TAN, 40, 12, 0, PI / 2);
        finial(Z * .62, .136);
    }
    for (int side : {1, -1}) {
        float u = windup(.341, 2.417, t - .36 * side);
        Hold wing(X * side * (2.995f - (1 - u) * .981f) - Z * (1 - u) * 3.188f);
        for (int s : {1, -1}) {
            Hold a(O, rz(s > 0 ? 0 : PI));
            {
                Hold side(-Y * .934);
                iwan(2.151, 2.619, 1.047, 2.311, .934, SAND, DARKGOLD, 0, 19);
                for (int j : {-1, 1}) {
                    slab(j * .817, 0, 0, .611, .17, .453, STONE, .021);
                    slab(j * .817, -.031, .417, .639, .151, .119, IVORY, .022, GOLD);
                    jaali(.818 * j, -.052, .818, .227, 1.177, ENAMEL, 1);
                    xzpanel(.818 * j, -.061, .69, .329, 1.47, .038, TAN, .067);
                    goldRosette(V{.661f * j, -.041, 2.29}, .121, 8, DARKGOLD, IVORY);
                }
                slab(0, 0, 2.534, 2.277, .331, .131, BRASS, .023, IVORY);
            }
            slab(0, -.028, 2.633, 2.172, 1.826, .665, SAND, .027, IVORY);
            for (int k = -3; k <= 3; k++) {
                float x = k * .281;
                jaali(x, -.968, 2.703, .231, .416, GLASS, 1);
                V a{x, -.936f, 3.176f};
                bar(a, a - Y * .261 + Z * .146, .092, .125, BRASS, .023);
                cone(V{x, -.982f, 3.473f}, .143, .021, .229, TAN, 8, false);
            }
            slab(0, -.152, 3.296, 2.373, 2.119, .174, SAND, .047, GOLD);
        }
        for (int k : {-1, 1}) {
            V p{.973f * side, .86f * k, 0};
            cyl(p, .194, 3.473, STONE, 8, false);
            shikhara(p + Z * 3.474, .216, .352);
        }
    }
}
void palace(float t) {
    Hold h(V{-9.796f, 8.831f, -.112f - 4.676f * (1 - sm(-.525f, 2.896f, t))}, rz(.105f));
    slab(0, .134, 0, 17.42, 3.548, 4.363, BRICK, .044, IVORY);
    for (int j = 0; j <= 5; j++) {
        float z = .569 + .744 * j;
        slab(0, .08, z, 17.928, 3.962, .105, j % 2 ? CREAM : ROSE, .018, IVORY);
        for (int i = -14; i <= 14; i++) {
            float x = .58 * i;
            float y = -1.701;
            if (j == 5)
                continue;
            if (j % 2 == 0) {
                slab(x, -1.953, z + .081, .442, .035, .019, BRASS);
                ball(V{x, -1.981f, z + .131f}, .027, AMBER, 6);
            }
            int m = (hash32(i + 39 * j + 7945) % 9) < 3 ? AMBER : (i % 2 ? GLASS : DIM);
            {
                Hold w(V{x, y - .119f, z + .109f});
                iwan(.54, .648, .339, .551, .132, ROSE, CREAM, m, 7);
                slab(0, .082, .037, .021, .021, .395, BRASS);
                slab(0, -.054, .014, .55, .169, .083, IVORY);
                for (int k : {-1, 1})
                    cyl(V{k * .244f, -.028f, .013f}, .031, .588, IVORY, 7);
            }
        }
    }
    for (int k : {-1, 1})
        for (int j = 0; j < 3; j++) {
            V a{k * (1.711f + 3.282f * j), -1.694f, .187f};
            Hold tower(a);
            cyl(O, .794, 4.67, BRICK, 8, false);
            for (int i = 0; i < 6; i++) {
                V base = Z * (.451 + .724 * i);
                cyl(base, .828, .093, IVORY, 8, false);
                for (int k = 0; k < 4; k++) {
                    Hold v(base, rz(k * PI / 4 - 3 * PI / 8));
                    slab(0, -.747, .126, .378, .019, .48, i % 2 ? DIM : GLASS);
                    xzpanel(0, -.77, .11, .463, .514, .03, IVORY);
                    slab(0, -.779, .11, .034, .029, .496, CREAM);
                }
            }
            bezel(Z * 4.642, .86, .164, IVORY, .047, GOLD, 8);
            cone(Z * 4.771, .828, .157, 1.21, ROOF, 8, false);
            finial(Z * 5.94, .119);
        }
    for (int j = -31; j <= 31; j++) {
        V q{j * .276f, -1.953f, 4.374f};
        cyl(q, .067, .221, IVORY, 8);
        ball(q + Z * .23, .045, AMBER, 8);
    }
    slab(0, -.667, 4.206, 3.211, 2.231, .694, ROSE, .024, IVORY);
    V p{0, -1.106, 4.757};
    {
        Hold a(p - Z * (1 - sm(1.112, 3.82, t)) * 2.669f);
        cyl(O, 1.238, 1.146, BRICK, 24, false);
        for (int j = 0; j < 24; j++) {
            Hold q(O, rz(tau * j / 24));
            slab(0, -1.224, .167, .184, .048, .763, j % 3 ? AMBER : GLASS);
            cyl(V{.148, -1.234, .08}, .041, .947, IVORY, 8);
        }
        for (float z : {.091f, 1.024f, 1.156f})
            bezel(Z * z, 1.37, .128, IVORY, .034, GOLD, 64);
        orb(Z * 1.28, V{1.322, 1.322, 1.577}, RED, 72, 23, 0, PI / 2);
        for (int j = 0; j < 24; j++) {
            vector<V> b;
            for (int k = 0; k < 15; k++) {
                float a = PI * k / 28;
                b.push_back(pol(tau * j / 24, 1.332 * cosf(a), 1.281 + 1.582 * sinf(a)));
            }
            tube(b, .022, COPPER, 5);
        }
        bezel(Z * 2.834, .268, .336, ROSE, .027, GOLD, 16);
        onion(Z * 3.116, .289, .361, RED, 20, 8);
        finial(Z * 3.42, .119);
    }
    for (int i = -5; i <= 5; i++) {
        float x = 1.578 * i;
        Hold a(V{x, -1.92f, 0});
        iwan(1.576, .869, .916, .849, .388, STONE, IVORY, DIM, 12);
    }
}
void colaba(float t) {
    Rnd r{61894};
    slab(0, 0, -1.27, 240, 240, 1.27, WATER);
    slab(0, 24, -.883, 95, 43, 1.387, ROOF, .081, BRASS);
    slab(0, 24, .484, 95, 42.871, .106, CHALK, .021);
    bevelRect(V{.04, 1.93, -.67}, 14.35, 10.73, 1.112, 1.76, STONE);
    bevelRect(V{.04, 1.93, .418}, 14.447, 10.791, .112, 1.76, BRASS);
    bevelRect(V{.04, 1.93, .532}, 14.366, 10.73, .086, 1.76, CHALK);
    for (int s : {-1, 1}) {
        for (int k = 0; k < 8; k++)
            slab(s * 2.877, -3.421 - .121 * k, .018, 4.079, .268, .581 - .074 * k, k % 2 ? TAN : STONE,
                 .019);
        for (int j = 0; j < 25; j++) {
            V a{(8.101f + j * 1.014f) * s, 2.671, .592};
            cyl(a, .061, .247, BRONZE, 9);
            rod(a + Z * .11, a + Z * 1.248, .023, BRASS);
            ball(a + Z * 1.336, .092, LAMP);
            cone(a + Z * 1.381, .123, .027, .118, BRONZE, 9);
            for (int k = 0; k < 8; k++) {
                float y = k * 1.031 + 3.13;
                slab(a.x, y, .585, 1.003, 1.019, .037, k % 5 ? STONE : CHALK);
            }
            if (j % 3 == 0)
                palm(a + Y * .329, r(1.728, 3.19));
        }
        for (int j = 0; j < 8; j++) {
            V b{6.964f * s, .136f + j * .414f, .628};
            cyl(b, .063, .32, BRONZE, 8);
            ball(b + Z * .35, .053, AMBER, 7);
        }
    }
    for (int i = -11; i <= 11; i++)
        for (int j = -4; j <= 8; j++) {
            float x = i * .592, y = j * .651;
            if (fabs(x) > 5 && j < -2)
                continue;
            slab(x, y, .614, .586, .644, .032, ((i + j) % 7) ? CHALK : TAN);
        }
    for (int i = -12; i <= 12; i++) {
        V a{i * .429f, -3.139f, .621};
        bezel(a, .071, .168, RAIL, .012, BRASS, 9);
        ball(a + Z * .184, .046, AMBER, 7);
        if (i < 12)
            rod(a + Z * .149, a + Z * .149 + X * .429, .012, BRASS, 4);
    }
    gear(V{0, 0, .61}, 2.886, 91, .087, .223 * t, BRONZE, GOLD, 12, .25);
    ring(V{0, 0, .651}, 3.045, .124, .091, BRASS, 144, .013, GOLD);
    for (int s : {-1, 1}) {
        gear(V{s * 3.923f, 0, .622}, 1.031, 31, .117, -.668 * t, BRONZE, GOLD, 9, .23);
        palm(V{s * 5.811f, -1.01f, .612f}, 2.951);
        palm(V{s * 6.16f, .551f, .61f}, 3.715);
    }
    for (int j = 0; j < 6; j++) {
        V c{8.14f + j * 2.604f, 8.382f, .526f};
        float h = r(2.217, 4.138);
        urbanBlock(c, 2.541, 3.627, h, j + 2, r, 2);
        if (j % 2)
            kiosk(c + Z * (h + .101), .471, TAN, RED, 8, 0);
    }
    for (int i = 0; i < 291; i++) {
        V c{r(-44, 42), r(11.6, 39), .494};
        float h = r(1.352, 5.351);
        if (c.y > 18.13 && r() < .22)
            h += r(1.183, 3.723);
        urbanBlock(c, r(.814, 2.517), r(.816, 2.612), h, r.pick(10), r, i < 121 ? 2 : 1);
    }
    for (int i = -19; i <= 19; i++) {
        float x = 1.937 * i;
        float y = r(19, 28);
        float z = r(5.615, 11.41);
        if (i % 9 == 0)
            z *= 1.263;
        V a{x, y, 0};
        Hold skyscraper(a, rz(r(-.71, .1)));
        float w = r(1.326, 2.116), v = r(1.134, 1.841);
        int n = int(z / .36);
        slab(0, 0, .028, w, v, z, SLATE);
        slab(0, .016, z, w * .721, v * .823, .434, STEEL);
        for (int j = 0; j < n; j++) {
            float h = (j + .2) * z / n;
            slab(0, 0, h, w + .091, v + .084, .059, i % 2 ? STONE : STEEL);
            for (int k = -3; k <= 3; k++) {
                slab(w * k * .142f, -.509 * v, h + .064, .103 * w, .024, .138, r() < .137 ? DIM : GLASS);
                if (r() < .147)
                    slab(w * .505, k * v * .141, h + .064, .027, .097 * v, .141, AMBER);
            }
        }
        if (i % 3 == 0) {
            cyl(Z * z, .033, 1.328, STEEL, 6);
            ball(Z * (z + 1.336), .051, LAMP, 7);
        }
    }
    for (int i = 0; i < 47; i++) {
        V b{r(-23, 22), r(5.726, 6.821), .579};
        if (i % 4 == 0)
            palm(b, r(2.218, 3.621));
        else
            vegetation(b, r(1.541, 2.79), LEAF, 1);
    }
    for (int i = 0; i < 14; i++) {
        bool dir = i % 2;
        float x = (dir ? 1 : -1) * (-18.71 + 2.946f * i + 1.417f * t);
        Hold cab(V{x, dir ? 4.882f : 3.966f, .642f}, rz(dir ? 0 : PI));
        if (i == 4 || i == 12) {
            seafront::doubleDeck();
            continue;
        }
        slab(0, 0, .048, .676, .27, .136, BLACK, .031, BRASS);
        slab(-.013, 0, .17, .362, .239, .124, GLASS, .027, STEEL);
        slab(-.01, 0, .286, .387, .248, .041, YELLOW, .017);
        for (int j : {-1, 1}) {
            ball(V{.332f, .09f * j, .112f}, .029, LAMP, 7);
            for (int k : {-1, 1})
                rod(V{k * .212f, j * .109f, .078f}, V{k * .212f, j * .153f, .078f}, .064, RAIL);
        }
    }
    // Fixed moorings leave a clear shipping channel parallel to the steps.
    for (int s : {-1, 1}) {
        for (int j = 0; j < 5; j++) {
            float x = 9.3f + j * 3.247f, y = 1.21f - .276f * (j % 3);
            if (j % 2 == 0)
                skiff(V{x * s, y, 0}, 1.282f + j * .117, -1.62f + .017f * s, 1);
            else
                ship(V{x * s, y - .117f, 0}, .38f, -1.691f, j % 2);
            V k{x * s - .81f * s, 2.373f, 0};
            cyl(k, .081, .297, BRONZE, 9);
            rod(k + Z * .251, V{x * s, y + .31f, .267f}, .009, BRASS, 5);
        }
        ship(V{s * 15.18f + .94f * t * s, -3.314f, 0}, .628, s > 0 ? .115 : PI - .136, 1);
        skiff(V{(12.871f + .211f * t) * s, -1.41f, 0}, 1.584, s > 0 ? -.44 : PI + .203, 2);
        skiff(V{s * (15.163f + .34f * t), -5.487f, 0}, 1.497, .19f * s, 1);
        skiff(V{s * (19.411f + .241f * t), -7.419f, 0}, 1.366, .111f * s, 2);
    }
    skiff(V{-6.259f + .612f * t, -5.341f, 0}, 1.016, -.087, 2);
}
void bombay() {
    cut(970, 1122);
    float t = sec, p = soft(frac);
    float roll = ler(-7.54, 1.6, p);
    V eye = ler(V{-10.31, -12.484, 2.486}, V{7.89, -28.879, 5.832}, p);
    V tgt = ler(V{-4.326, -6.178, 1.537}, V{-2.76, -.12, 3.112}, sm(.047, .766, p));
    eye.z += 3.481 * sinf(PI * p);
    tgt.z += 1.343 * sm(.11, .43, p) - 1.024 * sm(.51, .94, p);
    float d = len(tgt - eye);
    camera(eye, tgt, ler(36.75, 43.14, p), .079 + .116 * p,
           d + ler(-.891, -.643, p) + .422f * sm(.0, .311, p) * (1 - p), roll);
    fr.other.x = .881 * d;
    fr.haze = F{.119, .232, .317, .0268};
    fr.tint = F{1, .631, .33, 1};
    fr.sky = F{.278, .507, .79, .93};
    fr.mix = F{.477, .796, .993, 1.511};
    fr.fx = F{.837, 1.107, 1.28, 1};
    sun(148 + 54 * p, 22 - 9 * p, 1.911, .066);
    fr.point = F{-1.397, -3.716, 1.757, float(2.336 * sm(.11, .58, p))};
    colaba(t);
    seafront::street(t);
    palace(t);
    {
        Hold a(Z * .699);
        gate(t);
    }
    ship(V{-5.618f + t * 2.79f, -6.816f - .497f * sinf(t * .51f), .0}, .939, .024, 1);
    ship(V{-6.971f - t * .614f, -3.414f + .11f * t, 0}, .477, PI - .18, 0);
    skiff(V{5.497f - t * .32f, -4.74f, .0}, 1.28, PI, 0);
    flock(V{5.16f, -1.284f, 4.24f}, 1.762, t - .151, -1.77, 14, 213);
    titleCard(5, 1044, 1120, .301, .853, .987);
    motes(4121, 1.47);
}
} // namespace harbour
