#pragma once
#include "craft.h"
namespace rail {
void wheel(V p, float r, float turn, int side, int lod) {
    Hold frame(p, rx(-side * PI / 2) * rz(turn * side) * sca(r));
    int n = lod ? 32 : 16;
    ring(-Z * .042, .916, .171, .183, STEEL, n, .034, PLATINUM);
    ring(Z * .152, .838, .058, .073, BRASS, n);
    int spokes = lod ? 12 : 7;
    for (int j = 0; j < spokes; j++) {
        Hold a(O, rz(tau * j / spokes));
        slab(0, .477, .038, .088, .724, .114, RED, lod ? .018 : 0, BRASS);
    }
    bezel(O, .263, .252, BRONZE, .033, GOLD, 12);
    stud(Z * .236, .148, STEEL);
    if (lod)
        ring(Z * .073, .728, .214, .096, BRICK, 14, .012, GOLD, .571 * PI, .631 * PI);
}
void loco(float dist, int lod = 1) {
    // Coupled driving wheelsets with matching crank throw
    slab(0, 0, .612, 3.772, .886, .144, RAIL, .024, BRASS);
    slab(-.112, 0, .747, 3.615, 1.042, .083, TEAL, .014, BRASS);
    slab(-.107, 0, .834, 3.597, 1.045, .041, GOLDLEAF, .009);
    float spin = dist / .352;
    for (int s : {-1, 1}) {
        for (int j = -1; j <= 1; j++) {
            float x = j * .751 - .299;
            wheel(V{x, s * .433f, .352}, .352, spin, s, lod);
        }
        for (float x : {1.031f, 1.49f, -1.506f})
            wheel(V{x, s * .421f, .219}, .219, dist / .219, s, lod);
        if (lod) {
            V a{-.299f + .182f * cosf(spin), s * .544f, .352f - .182f * sinf(spin)};
            box(a, V{1.647f, .068f, .079f}, STEEL, .013, PLATINUM);
            for (int j = -1; j <= 1; j++) {
                V b = a + X * .751 * j;
                rod(b - Y * .057 * s, b + Y * .072 * s, .079, BRASS, 12);
                rod(b + Y * .073 * s, b + Y * .102 * s, .044, RAIL, 8);
            }
            V crank = a + Y * s * .065;
            V plunger{1.204f + .182f * cosf(spin), .588f * s, .435f};
            bar(crank, plunger, .044, .064, SILVER, .012);
            rod(plunger - X * .178, plunger + X * .36, .041, STEEL, 10);
            rod(V{1.24f, .53f * s, .443f}, V{1.676f, .53f * s, .443f}, .156, BRONZE, 18);
            for (int i = 0; i < 3; i++)
                rod(V{1.279f + i * .161f, .53f * s, .443f}, V{1.311f + i * .161f, .53f * s, .443f}, .16,
                    GOLD, 18);
        }
    }
    {
        Hold drum(V{-.732, 0, 1.261}, ry(PI / 2));
        bezel(O, .411, 2.36, TEAL, .032, GOLD, lod ? 48 : 20);
        cyl(Z * 1.713, .428, .673, RAIL, lod ? 48 : 20);
        for (int j = 0; j < 7; j++)
            bezel(Z * (.069 + j * .336), .438, .045, BRASS, .011, GOLD, lod ? 44 : 16);
        bezel(Z * 2.369, .449, .086, BLACK, .02, BRASS, 40);
        bezel(Z * 2.442, .376, .088, STEEL, .023, BRONZE, 40);
        bezel(Z * 2.538, .318, .058, RAIL, .014, BRASS, 32);
        if (lod)
            for (int j = 0; j < 24; j++)
                stud(pol(tau * j / 24, .345, 2.533), .015, GOLD);
        star(Z * 2.611, .242, .086, 16, BRASS, GOLD);
        bezel(Z * 2.62, .096, .047, BRONZE, .014, GOLD, 20);
        ball(Z * 2.677, .055, AMBER);
    }
    for (int s : {-1, 1}) {
        rod(V{-.824f, .423f * s, 1.379f}, V{1.438f, .423f * s, 1.379f}, .021, GOLD);
        if (lod)
            for (int j = 0; j < 7; j++) {
                rod(V{-.663f + .321f * j, .362f * s, 1.312f}, V{-.663f + .321f * j, .438f * s, 1.388f},
                    .014, BRONZE);
                rod(V{-.561f + .316f * j, .418f * s, 1.019f}, V{-.56f + .316f * j, .469f * s, 1.065f},
                    .031, BRASS);
            }
        rod(V{-.691f, .458f * s, 1.051f}, V{.977f, .458f * s, 1.051f}, .04, COPPER);
        rod(V{1.681f, .325f * s, .696f}, V{1.996f, .325f * s, .696f}, .058, BRASS);
        rod(V{1.984f, .325f * s, .696f}, V{2.028f, .325f * s, .696f}, .127, STEEL);
        for (int i = 0; i < 6; i++)
            rod(V{1.916f, .089f * s * i, .616f}, V{2.13f, .12f * s * i, .112f}, .033, RED, 6);
    }
    slab(1.889, 0, .598, .128, 1.21, .19, RED, .024, BRASS);
    slab(2.114, 0, .109, .112, 1.361, .056, BRASS, .016, GOLD);
    {
        Hold headlamp(V{1.524, 0, 1.84}, ry(PI / 2));
        bezel(O, .166, .294, BRONZE, .036, GOLD, 24);
        bezel(Z * .291, .133, .042, LAMP, .011, GOLD, 24);
        ball(Z * .307, .077, GLOW, 10);
    }
    {
        Hold stack(V{1.256, 0, 1.625});
        lathe(O, {{.242, 0}, {.147, .084}, {.123, .345}, {.229, .541}, {.212, .612}}, RAIL, 24);
        for (float z : {.048f, .29f, .525f, .614f})
            bezel(Z * z, z > .4 ? .235 : .168, .047, GOLDLEAF, .01, GOLD, 24);
        cyl(Z * .663, .18, .007, NIGHT, 20);
    }
    for (int i = 0; i < 2; i++) {
        V a{.509f - .691f * i, 0, 1.607};
        bezel(a, .219, .056, BRASS, .012, GOLD, 16);
        cyl(a + Z * .052, .18, .213, i ? TEAL : BRONZE, 18);
        orb(a + Z * .26, V{.184, .184, .124}, i ? GOLD : BRASS, 18, 9);
        stud(a + Z * .371, .071, GOLD);
    }
    if (lod)
        for (int s : {-1, 1}) {
            for (int i = 0; i < 37; i++)
                ball(V{-1.718f + .096f * i, .527f * s, .787f}, .013, GOLD, 6);
            rod(V{-.794f, .394f * s, .936f}, V{1.035f, .394f * s, .936f}, .031, BRASS);
            slab(-1.562, .543 * s, .393, .532, .219, .056, RAIL, .011, GOLD);
            for (float x : {-1.773f, -1.345f})
                rod(V{x, .542f * s, .388f}, V{x, .542f * s, .803f}, .016, BRASS);
        }
    slab(-1.281, 0, .814, 1.128, 1.023, .623, WINE, .034, BRASS);
    slab(-1.287, 0, 1.322, 1.184, 1.086, .092, BRASS, .018, GOLD);
    for (int s : {-1, 1}) {
        for (int j = -1; j <= 1; j++) {
            slab(-1.285 + .361 * j, .492 * s, 1.409, .313, .041, .491, j == 1 ? AMBER : DIM);
            xzpanel(-1.285 + .361 * j, .528 * s, 1.406, .356, .531, .037, TEAL, .089);
            slab(-1.285 + .361 * j, .567 * s, 1.752, .311, .022, .027, BRASS);
        }
        slab(-1.286, .522 * s, 1.923, 1.131, .118, .073, GOLDLEAF);
        xzpanel(-1.286, .532 * s, .893, .997, .374, .019, BRASS, .023);
        {
            Hold banner(V{-1.286f, .547f * s, 1.077f}, rx(-s * PI / 2));
            star(O, .168, .072, 12, GOLD, IVORY);
            stud(Z * .02, .047, JADE);
        }
        slab(-.732, .328 * s, 1.403, .091, .281, .571, TEAL);
        rod(V{-.684f, .30f * s, 1.754f}, V{-.652f, .30f * s, 1.754f}, .123, BRASS, 16);
        rod(V{-.652f, .30f * s, 1.754f}, V{-.647f, .30f * s, 1.754f}, .092, AMBER, 16);
    }
    slab(-1.263, 0, 1.976, 1.415, 1.224, .083, TEAL, .028, BRASS);
    {
        Hold cab(V{-1.979, 0, 2.02}, ry(PI / 2) * scale(.179, 1, 1));
        cyl(O, .591, 1.423, ENAMEL, 24);
    }
    for (int i = -2; i <= 2; i++)
        slab(-1.284, i * .176, 2.121 - .088 * i * i * .13, 1.365, .021, .018, BRASS);
}
void wagon(float dist, int lod, int kind = 0) {
    int paint = kind % 2 ? TEAL : WINE;
    for (int j : {-1, 1}) {
        slab(1.29 * j, 0, .279, .73, .805, .108, CHAIN, .037, BRONZE);
        slab(j * 1.916, 0, .496, .157, .716, 1.074, RAIL, .039, BRONZE);
        for (int v = 0; v < 3; v++)
            slab(j * (1.901 + v * .046), 0, .528, .026, .801, 1.074, STEEL, .006);
    }

    for (int i : {-1, 1})
        for (int j : {-1, 1})
            for (int k : {-1, 1})
                wheel(V{1.29f * i + .237f * j, .426f * k, .204f}, .204, dist / .204, k, 0);
    slab(0, 0, .35, 4.01, .87, .272, RAIL, .037, STEEL);
    slab(0, 0, .581, 3.766, 1.092, .779, paint, .039, BRASS);
    slab(0, 0, .683, 3.779, 1.102, .041, CREAM);
    slab(0, 0, 1.016, 3.786, 1.122, .046, GOLD);
    slab(0, 0, 1.059, 3.742, 1.086, .671, CREAM, .023, GOLDLEAF);
    for (int j : {-1, 1}) {
        for (int v = -4; v <= 4; v++) {
            slab(v * .407, .565 * j, .723, .375, .018, .266, paint, .007, BRASS);
            if (lod)
                xzpanel(v * .407, .577 * j, .741, .337, .228, .009, BRASS, .009);
        }
        slab(0, .561 * j, 1.608, 3.701, .023, .032, BRONZE);
        for (int s : {-1, 1})
            rod(V{1.833f * s, .566f * j, .664f}, V{1.833f * s, .566f * j, 1.661f}, .018, GOLD);
    }
    slab(0, 0, 1.683, 3.879, 1.159, .064, BRASS);
    slab(0, 0, 1.739, 3.944, 1.239, .092, TEAL, .028, GOLD);
    {
        Hold top(V{-1.942, 0, 1.791}, ry(PI / 2) * scale(.279, 1, 1));
        cyl(O, .588, 3.884, SLATE, 24);
    }
    for (int i = -5; i <= 5; i++) {
        slab(i * .32, 0, 1.943, .159, .24, .041, BRONZE);
        for (int s : {-1, 1}) {
            slab(i * .321, .553 * s, 1.127, .231, .019, .471, (i + kind) % 3 ? AMBER : GLASS);
            xzpanel(i * .321, .572 * s, 1.108, .268, .512, .029, WOOD, .033);
            if (lod) {
                slab(i * .321, .596 * s, 1.389, .247, .011, .02, BRASS);
                slab(i * .321, .601 * s, 1.147, .012, .015, .435, BRASS);
            }
        }
    }
}
} // namespace rail
