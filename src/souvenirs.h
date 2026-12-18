// Keepsakes locked to the railway stations on the relief chart.
namespace miniature {
void port(float x, float y, float z, float w, float h, int light, int trim) {
    V p{x, y, z};
    float r = .5 * w;
    slab(x, y, z, w, .028, h - r, light);
    for (int k = -1; k <= 1; k += 2)
        slab(x + r * k, y - .014, z, .014, .027, h - r, trim);
    {
        Hold u(p + Z * (h - r), rx(PI / 2));
        cyl(O, r, .017, light, 14);
        ring(Z * .017, r, .027, .012, trim, 12, .0, trim, PI);
    }
}
void pillar(V p, float height, int m) {
    Hold post(p, sca(height));
    cone(O, .081, .039, .847, m, 11);
    for (int j = 0; j < 4; j++)
        bezel(Z * (.032f + .261f * j), .092 - j * .006, .041, BRASS, .008, GOLD, 12);
    cyl(Z * .843, .061, .091, m, 8, false);
    onion(Z * .937, .088, .115, IVORY, 10, 5);
    ball(Z * 1.058, .026, GOLD, 6);
}
void taj() {
    slab(0, 0, 0, 2.475, .636, .122, IVORY, .046, BRASS);
    slab(0, 0, .09, 1.676, .599, .063, BRASS, .017, GOLD);
    bevelRect(Z * .134, 1.47, .586, .676, .11, IVORY);
    for (int s : {-1, 1}) {
        V p{1.069f * s, -.031f, .119f};
        pillar(p, 1.173, MARBLE);
        pillar(V{.843f * s, .153, .138}, 1.011, CREAM);
        for (int k = 0; k < 2; k++) {
            port(s * .479, -.299, .184 + .281 * k, .224, .229, k ? BRONZE : INK, GOLD);
        }
        onion(V{s * .507f, 0, .917f}, .139, .182, IVORY, 14, 6);
        cyl(V{s * .507f, 0, .777f}, .126, .159, BRASS, 8);
        finial(V{s * .507f, 0, 1.072}, .037, GOLD, 0);
    }
    slab(0, -.306, .126, .629, .201, .804, MARBLE, .024, IVORY);
    port(0, -.422, .167, .474, .681, ENAMEL, GOLD);
    port(0, -.452, .166, .265, .357, AMBER, BRASS);
    cyl(Z * .806, .342, .238, IVORY, 18);
    ring(Z * 1.011, .359, .048, .038, BRASS, 26);
    onion(Z * 1.038, .41, .554, MARBLE, 21, 9);
    finial(Z * 1.561, .072, BRASS, 1);
}
void monastery() {
    for (int j = -3; j <= 3; j++) {
        int n = 4 - abs(j) + (j == -3);
        for (int k = 0; k < n; k++) {
            V a{j * .344f, 0, .292f * k};
            slab(a.x, a.y, a.z, .372, .538, .301, abs(j) < 2 && k > 1 ? ROOF : IVORY);
            slab(a.x, 0, a.z + .251, .394, .589, .056, BRONZE);
            for (int i = -1; i <= 1; i++)
                slab(a.x + .091 * i, -.281, a.z + .089, .063, .064, .137, i == 0 ? AMBER : EBON);
            if (k == n - 1) {
                cone(a + Z * .294, .271, .195, .123, RED, 4, false);
                ball(a + Z * .413, .044, GOLD, 7);
            }
        }
    }
    for (int k = 0; k < 4; k++)
        slab(.09, 0, 1.179 + .052 * k, .953 - .176 * k, .613 - .079 * k, .047, k % 2 ? ROOF : GOLD);
    finial(V{.09, 0, 1.33}, .074, GOLD, 0);
    for (int j : {-1, 1}) {
        V p{.917f * j, -.112f, .034};
        cyl(p, .021, 1.16, BRASS, 6);
        g.tri(p + Z * 1.136, p + Z * .941, p + Z * 1.13 + X * .381, j == 1 ? ORANGE : RED);
    }
}
void palace() {
    for (int j = -4; j <= 4; j++) {
        int n = 5 - (abs(j) > 1) - (abs(j) > 2) - (abs(j) > 3);
        for (int k = 0; k < n; k++) {
            V p{.263f * j, .015f * j * j, k * .294f};
            slab(p.x, p.y, p.z, .28, .47, .309, ROOF);
            slab(p.x, p.y, p.z + .233, .287, .549, .064, k % 2 ? ROSE : BRICK, .012, IVORY);
            port(p.x, p.y - .257, p.z + .041, .145, .171, k % 2 ? DARKGOLD : AMBER, IVORY);
            if (k == n - 1) {
                onion(p + Z * .289, .123, .143, BRICK, 10, 5);
                ball(p + Z * .431, .031, GOLD, 7);
            }
        }
    }
}
void gateway() {
    slab(0, 0, 0, 2.041, .697, .137, BRASS, .031, GOLD);
    for (int h : {-1, 1})
        ball(V{.917f * h, 0, 1.526f}, .036, AMBER, 8);
    for (int s : {-1, 1}) {
        V p{s * .633f, 0, .113};
        slab(p.x, 0, .092, .621, .557, 1.046, TAN, .041, GOLD);
        port(p.x, -.297, .141, .351, .588, NIGHT, BRASS);
        for (int j : {-1, 1}) {
            V v = p + X * .234 * j - Y * .274;
            cyl(v, .076, 1.347, SAND, 8, false);
            bezel(v + Z * 1.279, .109, .05, BRASS, .009, GOLD, 8);
            onion(v + Z * 1.339, .09, .126, IVORY, 9, 5);
        }
    }
    slab(0, 0, .891, .742, .516, .416, TAN);
    port(0, -.291, .111, .607, .968, ENAMEL, GOLD);
    for (int j = -3; j <= 3; j++)
        slab(.159 * j, -.312, 1.126, .086, .033, .084, AMBER);
    for (int k = 0; k < 3; k++)
        slab(0, 0, 1.13 + k * .094, 1.911 - .451 * k, .587, .081, k % 2 ? SAND : BRASS, .011);
    for (int k = -4; k <= 4; k++)
        slab(.098 * k, -.266, 1.394, .059, .131, .115, TAN);
}
void cart() {
    slab(0, 0, .343, 1.537, .764, .233, TAN, .041, BRASS);
    for (int s : {-1, 1}) {
        Hold wheel(V{s * .47f, -.367, .352f}, rx(PI / 2) * rz(sec * .587));
        gear(O, .366, 19, .059, 0, BRASS, BRONZE, 8, .32, 1);
        torus(Z * .076, .301, .046, IVORY, 24, 6);
        ball(Z * .07, .127, GOLD, 9);
    }
    for (int j = -1; j <= 1; j++)
        for (int s : {-1, 1})
            cyl(V{j * .512f, s * .278f, .556}, .073, .654, SAND, 8, false);
    slab(0, .079, .532, .611, .367, .747, BRONZE);
    slab(0, -.126, .557, .343, .052, .509, NIGHT);
    ball(V{0, -.161, .899}, .071, AMBER, 8);
    for (int j = 0; j < 4; j++)
        slab(0, 0, 1.193 + .091 * j, 1.581 - .167 * j, 1.021 - .057 * j, .092, j % 2 ? TAN : BRASS, .014,
             IVORY);
}
void vallam() {
    for (int j = 0; j < 4; j++)
        orb(Z * (.063f + j * .069f), V{1.329f + .077f * j, .425, .118f}, j == 3 ? BRASS : WALNUT, 19, 5);
    slab(0, 0, .28, 1.934, .69, .493, WOOD);
    for (int j = -3; j <= 3; j++)
        slab(j * .253, -.344, .397, .176, .056, .249, j % 2 ? AMBER : BRONZE);
    for (int j = -9; j <= 9; j++) {
        V p{j * .119f, 0, .722f - .0017f * j * j};
        Hold arch(p, ry(PI / 2));
        cyl(-Z * .06, .392, .127, j % 6 ? TAN : BRASS, 18);
    }
    for (int s : {-1, 1}) {
        V p{1.284f * s, 0, .272f};
        V q = p + V{.214f * s, 0, .39};
        rod(p, q, .048, BRONZE, 7);
        ball(q, .062, BRASS, 7);
    }
}
void mandir() {
    int colors[] = {TEAL, ROSE, IVORY, OXIDE, GOLD, CREAM, RED};
    slab(0, 0, 0, 1.362, .441, .46, STONE, .051, BRASS);
    port(0, -.27, 0, .341, .39, AMBER, BRASS);
    for (int k = 0; k < 7; k++) {
        float w = 1.583 - .148 * k, h = .434 + .209 * k;
        slab(0, 0, h, w, .49, .216, TEAL, .018, GOLD);
        slab(0, 0, h, w + .128, .581, .046, k % 2 ? GOLD : BRICK);
        for (int j = -6 + k / 2; j <= 6 - k / 2; j++) {
            V a{w * j / (13 - k), -.278f, h + .124f};
            orb(a, V{.041, .036, .073}, colors[abs(2 * j + 5 * k) % 7], 7, 4);
            if (!j)
                ball(a - Y * .04, .044, AMBER, 6);
        }
    }
    {
        Hold roof(Z * 1.925, ry(PI / 2));
        cyl(-Z * .374, .154, .748, TEAL, 11);
    }
    for (int k = -3; k <= 3; k++)
        cyl(V{.111f * k, 0, 1.941f}, .016, .187, BRASS, 5);
}
void chariot() {
    slab(0, 0, 0, 1.823, .663, .64, BRONZE, .031, TAN);
    for (int j = 0; j < 7; j++) {
        float w = 1.768 - .176 * j;
        slab(0, 0, .637 + .113 * j, w, .807 - .061 * j, .091, j % 2 ? TAN : BRASS, .024, GOLD);
    }
    for (int j = 0; j < 3; j++)
        bezel(Z * (1.42 + .077 * j), .302 - .079 * j, .096, GOLD, .012, BRASS, 10);
    for (int i : {1, -1}) {
        Hold wheel(V{.608f * i, -.372f, .279}, rx(PI / 2) * rz(sec * .526));
        gear(O, .284, 24, .096, 0, BRONZE, GOLD, 8, .23, 1);
        ring(Z * .086, .243, .057, .041, BRASS, 23);
    }
    {
        Hold sun(V{0, -.398, .581}, rx(PI / 2) * rz(sec * -.219));
        bezel(O, .512, .076, TEAL, .034, BRONZE, 28);
        gear(Z * .057, .526, 32, .067, 0, GOLD, BRASS, 12, .286, 2);
        for (int j = 0; j < 12; j++) {
            V p = pol(j * PI / 6, .403, .143);
            ball(p, .026, j % 2 ? IVORY : AMBER, 6);
        }
        ball(Z * .135, .121, BRASS, 9);
    }
}
void bridge() {
    slab(0, 0, .27, 3.384, .671, .136, RAIL, .041, GOLD);
    for (int j = -7; j <= 7; j++)
        slab(j * .18, -.21, .332, .08, .087, .082, j % 3 ? CREAM : TEAL);
    slab(0, 0, .226, 3.423, .624, .047, IVORY, .016, GOLD);
    for (int s : {-1, 1}) {
        V q{.947f * s, 0, .013};
        slab(q.x, 0, -.071, .388, .594, .413, STONE, .034, BRASS);
        for (int k : {-1, 1}) {
            V a = q + Y * .261 * k;
            rod(a + X * .121, a + Z * 1.317, .046, PLATINUM, 6);
            rod(a - X * .121, a + Z * 1.317, .046, PLATINUM, 6);
            rod(a + Z * 1.274, a + Z * 1.274 - Y * .521 * k, .052, GOLD, 7);
            ball(a + Z * 1.378, .056, LAMP, 8);
            for (int level = 0; level < 5; level++) {
                float z = .484f + .191f * level;
                rod(a + Z * z, a + Z * z - Y * .517 * k, .035, PLATINUM, 6);
                rod(a + Z * z - X * .087, a + Z * z + X * .087, .025, BRASS, 6);
                if (level < 4)
                    rod(a + Z * z, a + Z * (z + .174) - Y * .518 * k, .018, BRASS, 6);
            }
            V start = V{s * 1.583f, a.y, .574};
            for (int i = 1; i <= 16; i++) {
                float x = (1.583f - .099f * i) * s;
                float q = abs(x - .947f * s) / .634f;
                float z = q > 1 ? .75f : 1.245f - q * .495f - .092f * sinf(q * PI);
                if (i <= 6)
                    z -= .136f * sat(q);
                V b{x, a.y, z};
                if (i > 6) {
                    float l = .113f * sm(6, 11, i);
                    float lastL = .113f * sm(6, 11, i - 1);
                    V old = V{start.x, start.y, .411f + lastL};
                    V new1 = V{x, a.y, .411f + l};
                    rod(old, new1, .025, STEEL, 6);
                    rod(old, b, .021, GOLD, 6);
                }
                rod(start, b, .039, PLATINUM, 6);
                rod(start, V{b.x, b.y, .411}, .015, BRASS, 6);
                rod(b, V{b.x, b.y, .419}, .015, PLATINUM, 6);
                if (i % 2 == 0)
                    rod(b, V{start.x, start.y, .411}, .022, PLATINUM, 6);
                else
                    rod(b, b - Y * (.518 * k), .018, BRASS, 6);
                if (i <= 6 || i >= 12)
                    rod(ler(b, start, .52), V{.5f * (b.x + start.x), b.y, .411}, .018, PLATINUM, 6);
                if (i % 2)
                    ball(V{b.x, b.y, .319}, .036, AMBER, 6);
                start = b;
            }
        }
    }
}
} // namespace miniature
