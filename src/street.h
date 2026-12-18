#pragma once
#include "city.h"
// plinths, capitals and arcades
void column(V p, float h, float r, int mat = MARBLE, int trim = BRASS, int n = 12) {
    Hold q(p);
    slab(0, 0, 0, 2.86 * r, 2.86 * r, .07 * h, mat);
    cyl(Z * (h * .07f), r * 1.389, .034 * h, trim, n);
    cone(Z * (h * .104f), 1.32 * r, r, h * .052, mat, n);
    cone(Z * (h * .15f), r, .85 * r, h * .695, mat, n);
    cyl(Z * (h * .825f), r * 1.03, .03 * h, trim, n);
    cone(Z * (h * .855f), .97 * r, 1.376 * r, h * .08, mat, n);
    slab(0, 0, h * .935f, r * 2.96, r * 2.96, h * .065, mat);
}
void arch(V p, float r, float thickness, float d, int mat, int n = 18, int keystone = 0) {
    Hold t(p, rx(PI * .5f));
    ring(O, r, thickness, d, mat, n, .012f * min(1.f, r * 2.f), mat, PI);
    if (keystone)
        box(V{0, r, d * .5f}, V{thickness * 1.48f, thickness * 1.75f, d * 1.27f}, keystone, .012);
}
void archedWindow(V p, float w, float h, float border, int glass, int trim, int n = 12,
                  bool mullions = true) {
    Hold t(p);
    float r = w * .5;
    float a = h - r;
    slab(0, 0, 0, w, .038, a + .004, glass);
    for (int i = 0; i < n; i++) {
        float s = PI * i / n, t = PI * (i + 1) / n;
        g.tri(V{0, -.019f, a}, V{r * cosf(s), -.019f, a + r * sinf(s)},
              V{r * cosf(t), -.019f, a + r * sinf(t)}, glass);
    }
    for (int s : {-1, 1})
        slab(s * r, -.024f, 0, border, border * 1.09f, a, trim);
    arch(V{0, 0, a}, r, border, border * .92f, trim, n);
    slab(0, -.023, -border * .68f, w + border * 2, border * 1.52f, border, trim);
    if (mullions) {
        slab(0, -.03, a, w, .05, border * .52f, trim);
        slab(0, -.024, 0, border * .44, .041, h, BRONZE);
        for (int s : {-1, 1}) {
            bar(V{0, -.028f, a}, V{s * r * .707f, -.028f, a + r * .707f}, border * .28f, border * .31f,
                trim);
            slab(r * s * .52f, -.026, 0, border * .244f, .028, a, BRONZE);
        }
    }
}
void fence(V p, float width, float height, int posts, int mat, int trim = BRASS, bool luxury = false) {
    Hold t(p);
    for (float z : {.08f, .87f, 1.0f})
        box(Z * (height * z), V{width, height * .086f, height * (z == 1.f ? .083f : .041f)},
            z == 1.f ? trim : mat);
    float w = width / posts;
    for (int j = 0; j <= posts; j++) {
        float x = -width * .5f + j * w;
        slab(x, 0, 0, .036f * height, .038f * height, height, mat);
        if (luxury && j < posts) {
            Hold s(V{x + .5f * w, 0, height * .457f}, rx(PI / 2));
            V a = Y * height * .33f, b = X * w * .465f;
            strip(-a, b, .01, mat);
            strip(-a, -b, .01, mat);
            strip(a, b, .01, mat);
            strip(a, -b, .01, mat);
            ring(Z * (-.006f), w * .231f, .011, .012, trim, 12);
        }
    }
}
void streetFacade(float x, float y, float w, int floors, int idx, int paint, int shutter) {
    Hold h(V{x, y, 0});
    float fh = 2.54f, base = 2.398f, top = base + floors * fh;
    int n = max(3, int(w / 1.366f));
    float pitch = w / n;
    int trim = idx % 2 ? CREAM : CHALK;
    // heritage stucco and recessed bays
    slab(0, 1.89, 0, w, 3.8, top, paint, .04f);
    slab(0, 1.39, top, w, 2.58, .21, trim, .041);
    slab(0, 1.41, top + .214, w + .076, 2.676, .087, BRONZE, .012, GOLD);
    for (int s : {-1, 1}) {
        float xx = s * (w * .5f - .112f);
        slab(xx, -.086f, .15, .182f, .198f, top - .15f, trim, .01);
        for (int j = 0; j < top / .28f; j++)
            slab(xx, -.136f, .22f + j * .28f, .238, .154, .202, paint, .012);
    }
    for (int j = 0; j < n; j++) {
        float x = (j + .5f) * pitch - w * .5f;
        archedWindow(V{x, -.017f, .094f}, pitch * .76f, 1.997f, .088, idx % 2 ? INK : WALNUT, trim, 14,
                     true);
        for (int k = 0; k < 2; k++)
            slab(x - .213f + k * .429f, -.081, .21, .334, .021, .52, shutter, .013, BRONZE);
        if (j > 0)
            column(V{x - .5f * pitch, -.195, .134}, 1.896, .069, trim, DARKGOLD);
    }
    if ((idx % 4) != 2) {
        int boards = 17;
        for (int j = 0; j < boards; j++) {
            float x = (j + .5f) * w * .94f / boards - w * .47f;
            V a = V{x, -.11, 2.035}, b = V{x, -1.019, 1.697};
            int cloth = j % 2 == 1 ? PAPER : idx % 2 == 0 ? RED : GREEN;
            bar(a, b, w * .94f / boards, .028, cloth);
            box(b - Z * .061f, V{w * .94f / boards, .043f, .131f}, cloth);
            if (j % 4 == 0)
                rod(V{x, -.133f, 1.296f}, b, .017, BRONZE);
        }
        int textID = idx % 3;
        box(V{0, -.264f, 2.202f}, V{2.61, .142, .618}, shutter, .036, BRASS);
        {
            Hold label(V{0, -.341f, 2.189f}, rx(PI / 2));
            letters(15 + textID, O, .391f, IVORY, BRASS, GOLD);
        }
    }
    for (int k = 0; k < floors; k++) {
        float z = base + k * fh;
        bool balcony = (idx + k) % 3 != 0;
        slab(0, -.083, z, w, .26, .097, trim, .012);
        slab(0, -.069, z + .125f, w, .22, .038, BRONZE);
        for (int j = 0; j < n; j++) {
            float x = (j + .5f) * pitch - w * .5f;
            Hold b(V{x, -.02f, z + .194f});
            float hw = pitch * .313f;
            archedWindow(O, 2.f * hw, 1.928, .067f, (k + j + idx) % 4 == 1 ? AMBER : GLASS, trim, 14);
            slab(0, -.08, 1.5, 2.34f * hw, .181, .058, trim, .011);
            for (int sign : {-1, 1}) {
                Hold sh(V{hw * sign, -.07f, 0}, rz(sign * ((j + idx) % 3 == 1 ? .76f : .097f)));
                box(V{-sign * hw * .482f, 0, .769f}, V{hw * .96f, .067, 1.425f}, shutter, .012, BRONZE);
                for (int i = 0; i < 19; i++)
                    box(V{-sign * hw * .47f, -.048f, .157f + .066f * i}, V{hw * .77f, .048f, .032f},
                        i % 7 ? shutter : DARKGOLD);
            }
            if (j < n - 1) {
                column(V{pitch * .5f, -.067f, 0}, 2.196, .061, trim, BRONZE);
                box(V{pitch * .5f, -.067f, 2.21f}, V{.22, .269, .16}, trim, .028);
            }
        }
        if (balcony) {
            slab(0, -.376, z, w * .912f, .758, .117, trim, .021);
            fence(V{0, -.716f, z + .118f}, w * .88f, .604f, n * 8, CHAIN, BRASS, k == 0 && abs(x) < 25);
            for (int side : {-1, 1}) {
                Hold t(V{side * w * .44f, -.376f, z + .118f}, rz(PI / 2));
                fence(O, .677f, .604f, 6, CHAIN);
                if ((idx + k) % 3 == 1)
                    column(V{-.25f, 0, .0}, 2.43, .043, CHAIN, BRASS, 8);
            }
            for (int i = 0; i < n * 3; i++)
                slab((i + .5f) * w * .89f / (n * 3) - w * .445f, -.327f, z - .159f, .099, .412, .168,
                     BRONZE, .017);
        }
    }
    fence(V{0, -.056f, top + .285f}, w, .515f, n * 7, BRONZE);
    if (idx % 3 == 1)
        rosette(V{0, .514f, top + .298f}, .424, TEAL, GOLD, RUBY);
}
void bulbLamp(V p, float height, int kind = 1) {
    Hold t(p, sca(height / 2.f));
    lathe(O,
          {{.118, 0},
           {.118, .14},
           {.074, .18},
           {.069, .39},
           {.047, .44},
           {.033, 1.52},
           {.061, 1.582},
           {.06, 1.62},
           {.026, 1.65},
           {.026, 1.798}},
          CHAIN, 12);
    for (float z : {.139f, .411f, 1.58f})
        cyl(Z * z, z > 1 ? .068 : .079, .021, BRASS, 12);
    for (int j = 0; j < (kind == 1 ? 1 : 3); j++) {
        V pos = Z * 1.716;
        if (j > 0) {
            float s = j == 1 ? -1 : 1;
            pos += X * (s * .291f) - Z * .156;
            tube({Z * 1.404f, Z * 1.453f + X * s * .166f, pos - Z * .086f, pos}, .023f, CHAIN, 8);
        }
        bezel(pos, .097, .048, BRASS, .009, BRONZE, 12);
        orb(pos + Z * .151f, V{.115, .115, .155}, LAMP, 14, 10);
        cone(pos + Z * .265, .098, .043, .058, BRONZE, 12);
        stud(pos + Z * .32, .035, BRASS);
    }
}
void bogie(V p, float r, bool hero = true) {
    Hold h(p, rx(PI * .5f) * rz(-T * 9.51f) * sca(r));
    cyl(-Z * .27, 1, .52, BLACK, 24);
    bezel(Z * .23f, .735, .116, STEEL, .032, BRASS, 20);
    if (hero) {
        for (int i = 0; i < 12; i++) {
            Hold t(Z * .353f, rz(tau * i / 12));
            box(X * .453f, V{.47, .051, .061}, DARKGOLD);
        }
        ring(Z * .35, .66, .084, .09, PLATINUM, 24);
    }
    cyl(Z * .334, .29, .145, BRONZE, 12, false);
    stud(Z * .479, .135, GOLD);
}
void tramcar(V pos, bool front) {
    Hold h(pos);
    // bogies, wheels, undercarriage
    box(Z * .301, V{4.56, 1.027, .184}, CHAIN, .053, DARKGOLD);
    slab(0, 0, .227, 2.023, 1.047, .28, BRONZE, .033);
    for (int s : {-1, 1}) {
        for (float x : {-1.98f, -1.48f, 1.48f, 1.98f}) {
            Hold q(V{x, s * .461f, .211f}, s == 1 ? rz(PI) : I);
            bogie(O, .207f);
            rod(-Y * .018, Y * .48, .052, CHAIN);
        }
        for (int j : {-1, 1})
            box(V{j * 1.733f, s * .561f, .219f}, V{.682, .079, .103}, RAIL, .015f, BRASS);
        for (int k = -6; k <= 6; k++)
            box(V{k * .13f, s * .53f, .331f}, V{.042, .025, .183}, BRASS);
    }
    for (int j : {-1, 1}) {
        box(X * (j * 2.541) + Z * .289, V{.213, 1.384, .131}, CHAIN, .04, BRONZE);
        box(X * (j * 2.65) + Z * .278, V{.089, .899, .067}, BRASS, .025);
    }
    slab(0, 0, .39, 5.294, 1.388, .081, WALNUT, .025f, BRASS);
    slab(0, 0, .47, 5.22, 1.32, .512, GREEN, .055, TEAL);
    slab(0, 0, .523, 5.241, 1.353, .031, GOLD);
    slab(0, 0, .933, 5.24, 1.346, .051, BRASS, .006);
    slab(0, 0, .985, 5.209, 1.335, .774, CREAM, .046, IVORY);
    slab(0, 0, 1.727, 5.27, 1.382, .077, BRASS, .02, GOLD);
    slab(0, 0, 1.8, 5.367, 1.456, .117, TEAL, .046, BRONZE);
    slab(0, 0, 1.914, 5.201, 1.313, .093, IVORY, .042);
    slab(0, 0, 2.005, 4.7, .766, .113, OXIDE, .039, BRONZE);
    for (int k = -10; k <= 10; k++)
        box(V{k * .204f, 0, 2.113f}, V{.021, .66, .018}, BRASS, .006);
    for (int s : {-1, 1}) {
        Hold q(O, s < 0 ? I : rz(PI));
        slab(0, -.678, .645, 5.13, .02, .025, GOLD);
        for (int i = -4; i <= 4; i++) {
            float x = i * .438f;
            slab(x, -.666, 1.023, .385, .039, .638, WALNUT, .017, BRONZE);
            for (int j : {-1, 1}) {
                float xx = x + j * .088f;
                int light = (i + 5 + s) % 5 == 0 ? AMBER : ((i + 4) % 3 == 1 ? GLASS : DIM);
                slab(xx, -.69, 1.075, .162, .016, .41, light);
                slab(xx, -.689, 1.504, .16, .013, .125, light == AMBER ? DIM : GLASS);
            }
            for (int j = 0; j < 3; j++)
                box(V{x, -.704f, 1.132f + j * .074f}, V{.38, .012, .011}, BRASS);
            box(V{x, -.661f, .792f}, V{.408, .018, .188}, TEAL, .01, BRASS);
        }
        for (int j : {-1, 1}) {
            float x = j * 2.239f;
            slab(x, -.669f, .431, .518, .069, 1.28, EBON, .019, BRASS);
            slab(x, -.697f, .481, .441, .063, 1.171, WALNUT, .01, GOLD);
            for (int k : {-1, 1}) {
                slab(x + k * .111f, -.731f, .996, .181, .008, .557, GLASS);
                slab(x + k * .111f, -.731f, .55, .181, .012, .392, GREEN);
                rod(V{x + k * .265f, -.762f, .569f}, V{x + k * .265f, -.762f, 1.45f}, .013, BRASS);
            }
            for (int k = 0; k < 2; k++)
                slab(x, -.776f, .201f + k * .127f, .564f, .188f, .034f, STEEL, .007, BRASS);
        }
        {
            Hold text(V{0, -.688, .795}, rx(PI / 2));
            letters(18, O, .125, IVORY, BRASS, GOLD);
        }
    }
    for (int s : {1, -1}) {
        Hold q(O, s == 1 ? I : rz(PI));
        // windshield with wood mullions
        for (int j = -1; j <= 1; j++) {
            float y = j * .404f;
            slab(2.61f, y, .994, .056, .394, .61, BRONZE, .015, BRASS);
            slab(2.639f, y, 1.036, .023, .346, .513, GLASS, .009);
            slab(2.652f, y, 1.483, .009, .346, .059, DIM);
            rod(V{2.668f, y - .086f, 1.041f}, V{2.668f, y + .119f, 1.264f}, .007, CHAIN, 6);
            rod(V{2.671f, y + .086f, 1.193f}, V{2.671f, y + .129f, 1.395f}, .008, BLACK, 6);
            slab(2.619f, y, 1.602, .026, .355, .062, BRONZE);
            for (int i = 0; i < 4; i++)
                slab(2.632, y, 1.609 + .014 * i, .008, .334, .006, GOLD);
        }
        for (int j : {-1, 1}) {
            rod(V{2.578f, .636f * j, 1.534}, V{2.701, .82f * j, 1.566}, .012f, CHAIN);
            box(V{2.714f, j * .816f, 1.493f}, V{.033, .066, .137}, BRONZE, .014);
            V a = V{2.629f, j * .476f, .788f};
            rod(a, a + X * .021, .054, BRASS, 12);
            ball(a + X * .031, .036, s == 1 ? AMBER : RUBY, 10);
            rod(V{2.638f, .43f * j, .514f}, V{2.638f, .116f * j, .691f}, .013, IVORY);
        }
        V lamp = V{2.628f, 0, .784f};
        rod(lamp, lamp + X * .087, .141f, BRONZE, 20);
        rod(lamp + X * .086, lamp + X * .119, .12f, BRASS, 20);
        orb(lamp + X * .113f, V{.047, .101, .101}, (front && s == 1) ? GLOW : RUBY, 20, 12);
        Hold lab(V{2.683f, 0, 1.836f}, rz(PI / 2) * rx(PI / 2));
        box(O, V{1.18, .308, .102}, BRONZE, .021, GOLD);
        box(Z * .052, V{1.112, .266, .025}, NIGHT, .009);
        letters(5, V{-.122, .047, .065}, .154f, IVORY, BRASS, IVORY);
        letters(6, V{-.122, -.076, .065}, .049f, IVORY, BRASS, IVORY);
        box(V{.291, 0, .071}, V{.014, .246, .015}, BRASS);
        letters(8, V{.42, 0, .069}, .119f, AMBER, BRASS, IVORY);
    }
    for (int s : {-1, 1}) {
        V a = V{.815f, s * .178f, 2.133f}, b = V{-.078f, s * .239f, 2.504f},
          c = V{.522f, s * .229f, 2.865f};
        rod(a, b, .021, CHAIN, 8);
        rod(b, c, .017, BRASS, 8);
        ball(b, .044, STEEL, 10);
        rod(V{.68f, s * .178f, 2.133f}, ler(b, c, .28), .012, CHAIN, 7);
    }
    rod(V{.522f, -.41, 2.865f}, V{.522f, .41, 2.865f}, .023, BRONZE, 10);
}
void taxi(V pos, float size, int paint = YELLOW) {
    Hold h(pos, rz(PI) * sca(size));
    // rounded fenders and cabin of an Ambassador
    for (int s : {-1, 1}) {
        for (int j : {-1, 1}) {
            Hold r(V{j * .826f, s * .472f, .202}, s > 0 ? rz(PI) : I);
            bogie(O, .202, false);
        }
    }
    slab(0, 0, .183, 2.56, 1.041, .378, paint, .123, paint);
    slab(0, 0, .379, 2.543, 1.044, .039, BLUE, .011);
    slab(-.087, 0, .51, 1.811, 1.026, .131, paint, .059);
    for (int i : {-1, 1}) {
        orb(V{.921f * i, 0, .486}, V{.393, .43, .16}, paint, 20, 9);
        for (int j : {-1, 1}) {
            orb(V{.871f * i, .385f * j, .448}, V{.411, .173, .171}, paint, 16, 8);
            V c = V{1.196f * i, .379f * j, .49};
            rod(c, c + X * .083 * i, .087, SILVER, 12);
            ball(c + X * .091 * i, .066, i > 0 ? LAMP : RUBY, 12);
        }
        box(V{1.283f * i, 0, .242}, V{.084, 1.03, .098}, SILVER, .029, BRONZE);
    }
    for (int i = -5; i <= 5; i++)
        box(V{1.31f, i * .047f, .428f}, V{.027, .027, .204}, SILVER);
    V a = V{-.881, -.46, .601}, b = V{.727, -.46, .601}, c = V{.43, -.379, .936},
      d = V{-.624, -.379, .936};
    for (int s : {-1, 1}) {
        V u = V{1, (float)s, 1};
        g.quad(a * u, b * u, c * u, d * u, GLASS);
        for (float t : {0.f, .476f, 1.f})
            strip(ler(a, b, t) * u, ler(d, c, t) * u, .034f, paint);
        strip(a * u, b * u, .024, PLATINUM);
        box(V{-.124f, .529f * s, .427f}, V{.551f, .012, .121}, BLUE);
    }
    g.quad(b, b * V{1, -1, 1}, c * V{1, -1, 1}, c, GLASS);
    g.quad(a, a * V{1, -1, 1}, d * V{1, -1, 1}, d, GLASS);
    slab(-.097, 0, .907, 1.145, .839, .085, paint, .038);
    orb(V{-.097, 0, .961}, V{.563, .413, .089}, paint, 20, 10);
    slab(-.14, 0, 1.026, .13, .287, .093, AMBER, .024);
}
void tramShot() {
    float t = T - 22.5f, p = soft(t / 6.f);
    float travel = -5.f + 1.823f * t;
    V target = V{travel + ler(2.174f, -1.93f, p), 0, 1.121f + .188f * sinf(p * PI) - .118f * p};
    float dist = ler(7.72f, 18.741f, p);
    orbit(target, dist, ler(62.f, 22.f, p), ler(8.94f, 16.f, p), 43, .099f + .132f * p, -.96f,
          ler(3.881f, -1.481f, p));
    fr.other.x = dist * .876f;
    sun(27 + 15 * p, 37.f, 2.13f, .097);
    fr.haze = F{.218, .266, .299, .029};
    fr.tint = F{1, .696, .388, 1};
    fr.mix = F{.511f, 1.125f, .957, 1.17f};
    fr.sky = F{.321, .541, .771, 1};
    fr.fx = F{.87, 1.22, 1, 1};
    fr.point = F{travel + 2.93f, -.14f, .851f, .064};
    slab(0, 0, -1.28, 121, 70, 1.266, SLATE);
    Rnd pav{8726};
    for (int i = -16; i <= 8; i++) {
        for (int j = -56; j < 56; j++) {
            colour(pav(88, 167));
            box(V{j * .476f + (i % 2) * .238f, i * .353f, -.052f}, V{.471, .349, .095},
                i % 8 ? SLATE : RAIL, .011);
        }
    }
    colour(0);
    for (int s : {-1, 1}) {
        slab(0, .466 * s, -.004, 106, .083, .018, RAIL);
        slab(0, .466 * s, .014, 106, .031, .008, PLATINUM);
        slab(0, 3.332 * s, -.014, 106, .277, .082, BRONZE, .012);
        rod(V{-56, s * .108f, 2.888f}, V{56, s * .108f, 2.888f}, .009, BRONZE);
    }
    slab(0, 4.49, -.1, 122, 2.21, .235, STONE, .035);
    for (int i = -6; i <= 6; i++) {
        int paints[] = {TAN, BRICK, CHALK, OXIDE, ROOF, CREAM, RED, WOOD};
        int idx = i + 6;
        streetFacade(i * 5.868f, 4.61f, .995f * 5.868f, 2 + idx % 2, idx, paints[(idx * 3) % 8],
                     idx % 2 ? GREEN : TEAL);
        float x = (i + .439f) * 5.868f;
        bulbLamp(V{x, 3.491, .137}, 2.68, idx % 2 ? 1 : 3);
        if (idx % 2)
            palm(V{x - 1.25f, 3.591, .096}, 5.7f, TEAL);
        cyl(V{x + .225f, 3.245, 0}, .049, 4.18, CHAIN, 8);
        for (float h : {2.94f, 3.84f, 4.03f})
            cyl(V{x + .225f, 3.245, h}, .084, .118, BRASS, 10);
        rod(V{x + .224f, 3.24f, 2.936f}, V{x + .224f, -.65f, 2.936f}, .018, BRONZE);
        rod(V{x + .224f, 3.24f, 3.977f}, V{x + .224f, 0, 2.936f}, .014, CHAIN);
        for (int j = 0; j < 3; j++) {
            vector<V> v;
            for (int k = 0; k <= 18; k++) {
                float f = k / 18.f;
                V p = V{x + .223f + f * 5.868f, 3.229f - .124f * j,
                        3.95f + j * .127f - (.524f + .121f * j) * sinf(f * PI)};
                v.push_back(p);
                if (j == 1 && k % 2 == 0) {
                    rod(p, p - Z * .12, .007, CHAIN, 4);
                    ball(p - Z * .14, .044, LAMP, 8);
                }
            }
            tube(v, .009, CHAIN, 4);
        }
    }
    tramcar(X * travel + Z * .019f, true);
    tramcar(X * (travel - 5.67f) + Z * .019f, false);
    box(X * (travel - 2.837f) + Z * .4, V{.562, .701, .11}, CHAIN);
    taxi(V{17.4f - t * 2.26f, -1.856, .0}, .978f);
    for (int i = 0; i < 9; i++)
        bulbLamp(V{(i - 5) * 6.79f, -3.43, 0}, 2.42, 1);
}
