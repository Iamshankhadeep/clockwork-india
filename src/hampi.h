#pragma once
#include "hill.h"
namespace hampi {
void courses(float w, float l, float z, float h, int m, int n = 8) {
    float d = h / n;
    for (int i = 0; i < n; i++) {
        float e = i == 0 || i == n - 1 ? .164f : i % 3 == 0 ? .116f : i % 2 ? .037f : .0f;
        slab(0, 0, z + d * i, w + e, l + e, d, i == 1 || i == n - 3 ? DARKGOLD : m, .019,
             i % 3 == 0 ? BRASS : m);
    }
}
void templePost(V p, float h, int detail = 1, int m = SAND) {
    Hold a(p, sca(h / 3.61f));
    courses(.467, .467, 0, .591, m, 5);
    slab(0, 0, .578, .478, .478, .717, m, .036, BRASS);
    {
        Hold core(Z * 1.273, rz(PI / 8));
        cone(O, .258, .181, 1.483, m, 8, false);
    }
    for (float z : {1.298f, 1.434f, 2.331f, 2.59f, 2.724f})
        bezel(Z * z, z < 2 ? .293 : .242, .093, BRASS, .011, TAN, 8);
    slab(0, 0, 2.786, .491, .491, .391, m, .051, BRASS);
    courses(.637, .641, 3.108, .413, m, 5);
    slab(0, 0, 3.486, .867, .842, .128, m, .027, BRASS);
    if (detail) {
        for (int j = 0; j < 4; j++) {
            Hold s(O, rz(j * PI / 2));
            xzpanel(0, -.247, .639, .361, .603, .047, BRONZE, .043);
            {
                Hold v(V{0, -.263, .936}, rx(PI / 2));
                star(O, .173, .086, 16, IVORY, BRASS);
                stud(Z * .021, .053, DARKGOLD);
            }
            for (int k : {-1, 1}) {
                V q{.147f * k, -.226f, 1.314};
                cyl(q, .039, 1.342, m, 7, false);
                for (int b = 0; b < 4; b++)
                    cyl(q + Z * (b * .391 + .026), .059, .075, BRASS, 8);
            }
            bar(V{0, -.136f, 2.751f}, V{0, -.522, 3.442}, .133, .156, m, .016);
            slab(0, -.421, 3.413, .218, .557, .147, BRASS, .024, GOLD);
        }
    }
}
void carving(int kind, int stone = SAND) {
    // Three stacked lobes beneath a flame-shaped crown
    for (int j : {1, -1}) {
        rod(V{j * .087f, 0, .151}, V{j * .136f, .018f, .023}, .036, stone, 6);
        rod(V{j * .058f, 0, .317}, V{j * .139f, -.024f, .249f}, .027, stone, 6);
        rod(V{j * .139f, -.024f, .249f}, V{j * .071f, -.073f, .192f}, .026, stone, 6);
    }
    cone(Z * .091, .132, .069, .112, stone, 9, false);
    cone(Z * .204, .061, .091, .138, stone, 9, false);
    cyl(Z * .208, .086, .026, BRASS, 8);
    orb(Z * .404, V{.081, .075, .094}, stone, 8, 6);
    cone(Z * .459, .092, .012, .117, kind ? BRASS : stone, 8, false);
    for (int i : {1, -1}) {
        orb(V{.078f * i, -.014f, .396f}, V{.022, .024, .042}, stone, 8, 4);
        orb(V{.031f * i, -.069f, .409f}, V{.017, .009, .006}, DARKGOLD, 8, 4);
        orb(V{.069f * i, -.029f, .307f}, V{.039, .048, .049}, stone, 8, 4);
        ball(V{.139f * i, -.026f, .249f}, .03, stone, 7);
        ball(V{.067f * i, -.073f, .193f}, .034, stone, 7);
        orb(V{.136f * i, -.007, .027}, V{.036, .068, .029}, stone, 8, 4);
    }
    for (int j = 0; j < 4; j++)
        cyl(Z * (.472 + .028 * j), .092 - .016 * j, .014, BRASS, 12, false);
    cone(Z * .36, .018, .004, .057, stone, 7);
    orb(V{0, -.073, .389f}, V{.014, .022, .03}, stone, 7, 4);
    orb(V{0, -.07, .359f}, V{.03, .012, .007}, DARKGOLD, 8, 4);
    ball(Z * .579, .016, GOLDLEAF, 7);
    for (int k = 0; k < 2; k++) {
        vector<V> v;
        for (int j = 0; j <= 10; j++) {
            float a = j / 10.f;
            v.push_back(V{a * .136f - .068f, -.077f, .326f - (.051f + k * .033f) * sinf(PI * a)});
        }
        tube(v, .007, BRASS, 5);
    }
    for (int j = -4; j <= 4; j++) {
        float a = .341 * j;
        rod(pol(a - PI / 2, .117, .111), pol(a - PI / 2, .068, .206), .012, kind ? BRASS : stone, 5);
    }
}
void wheel(V p, float rotation, float s, int m, int detail) {
    Hold a(p, rx(PI / 2) * rz(rotation) * sca(s));
    ring(-Z * .119, .864, .267, .247, m, 64, .025, BRASS);
    ring(Z * .114, .853, .149, .052, DARKGOLD, 72, .009, BRASS);
    ring(Z * .162, .836, .036, .028, IVORY, 72);
    for (int i = 0; i < 32; i++) {
        Hold q(O, rz(i * PI / 16));
        rhomb(V{.881, 0, .17}, X * .067, Y * .074, .041, i % 2 ? m : BRASS, IVORY);
        if (i % 4)
            continue;
        {
            Hold spoke(X * .148, ry(PI / 2));
            lathe(O,
                  {{.076, 0},
                   {.13, .088},
                   {.087, .146},
                   {.061, .264},
                   {.106, .31},
                   {.067, .413},
                   {.106, .518},
                   {.15, .633}},
                  m, 12, false);
            for (int j = 0; j < 3; j++)
                cyl(Z * (.071 + j * .197), .118, .061, BRASS, 10, false);
        }
        if (detail) {
            Hold leaf(X * .461 + Z * .086, rz(PI / 4));
            rhomb(O, X * .131, Y * .128, .054, BRONZE, GOLDLEAF);
        }
    }
    bezel(-Z * .157, .291, .376, m, .033, BRASS);
    bezel(Z * .201, .235, .107, DARKGOLD, .029, GOLD);
    star(Z * .317, .196, .123, 16, IVORY, GOLDLEAF);
    stud(Z * .342, .084, BRONZE);
}
// Paired stone tuskers of the chariot, sculpted in local coordinates. -Y is the front.
void tusk(V p, float r) {
    Hold e(p, sca(r));
    int stone = TAN;
    auto limb = [](V a, V b, float f, float g, int m, int n = 13) {
        Hold l(a, basis(b - a));
        cone(O, f, g, len(b - a), m, n, true);
    };
    // Dampened shoulders and haunches bulge from a round body over four planted feet.
    for (int side : {-1, 1})
        for (int back : {-1, 1}) {
            V heel{side * .223f, back * .398f + (side == back ? .032f : -.032f), .082f};
            V knee{side * .218f, back * .346f + .021f, .364f};
            V hip{side * .177f, back * .344f, .743f};
            limb(heel, knee, .138, .107, stone);
            limb(knee, hip, .112, .186, stone);
            orb(knee, V{.117, .124, .138}, stone, 13, 8);
            orb(hip, V{.209, .252, .359}, stone, 19, 12);
            orb(heel, V{.146, .149, .093}, stone, 16, 8);
            cyl(heel - Z * .073, .14, .039, BRONZE, 15);
            for (int k = -2; k <= 2; k++) {
                V q = heel + pol(k * .529 - PI * .5, .141, -.023);
                orb(q, V{.027, .022, .034}, IVORY, 7, 5);
            }
            limb(ler(heel, knee, .26f), ler(heel, knee, .391f), .141, .138, BRASS, 16);
            for (int i = 0; i < 2; i++)
                limb(ler(heel, knee, .327f + .1f * i), ler(heel, knee, .36f + .1f * i), .144, .142,
                     IVORY, 16);
        }
    orb(V{0, .091, .777}, V{.419, .676, .482}, stone, 26, 14);
    orb(V{0, -.311, .844}, V{.386, .473, .401}, stone, 23, 16);
    vector<V> tail;
    for (int j = 0; j <= 16; j++) {
        float k = j / 16.f;
        tail.push_back(V{.064f * sinf(k * PI), .731f + .124f * k, .913f - .688f * k});
    }
    tube(tail, .021, stone);
    orb(tail.back(), V{.038, .038, .099}, BRONZE);
    // Relief saddle, neatly inlaid with flowers and pendant bosses
    for (int side : {-1, 1}) {
        Hold pad(V{.394f * side, .148f, .884f}, ry(side * PI * .5f));
        slab(0, 0, -.043, .496, .523, .062, STONE, .021, BRASS);
        for (int k : {-1, 1}) {
            slab(.211 * k, 0, .016, .021, .492, .024, BRASS);
            slab(0, .221 * k, .016, .432, .021, .024, BRASS);
        }
        star(Z * .021, .192, .114, 14, SAND, BRASS);
        stud(Z * .058, .057, GOLDLEAF);
        for (int j = -2; j <= 2; j++) {
            V a{side * .229f, .093f * j, .021f};
            rod(a, a + X * .092 * side, .009, BRONZE, 5);
            ball(a + X * .099 * side, .024, BRASS, 7);
        }
    }
    for (int j = 0; j < 9; j++) {
        float a = PI * j / 8;
        if (j >= 1 && j < 8) {
            V u = V{.393f * cosf(a - .197f), .088f, .833f + .424f * sinf(a - .197f)};
            V v = V{.393f * cosf(a + .197f), .088f, .833f + .424f * sinf(a + .197f)};
            g.quad(u - Y * .227, v - Y * .227, v + Y * .32, u + Y * .32, STONE);
            for (int t : {-1, 1})
                rod(u + Y * (t == 1 ? .32 : -.228), v + Y * (t == 1 ? .32 : -.228), .018, BRASS, 7);
        }
    }
    Hold head(V{0, -.616, .983}, rz(p.x < 0 ? -.061 : .071));
    orb(O, V{.344, .363, .346}, stone, 28, 17);
    orb(V{0, -.142, -.129}, V{.251, .236, .199}, stone, 19, 11);
    for (int s : {-1, 1}) {
        orb(V{.137f * s, -.123, .192}, V{.169, .143, .177}, stone, 15, 9);
        {
            Hold ear(V{s * .311f, .146f, -.051f}, rz(s * -.556f) * rx(.214));
            V center{s * .097f, .049f, 0};
            V prev{0, 0, 0};
            for (int j = 0; j <= 28; j++) {
                float a = tau * j / 28;
                float z = .339f * sinf(a);
                V b{.029f * s * cosf(2 * a), .256f * cosf(a) * (1.f + .385f * sinf(a)), z};
                if (j) {
                    g.tri(center, prev, b, stone);
                    g.tri(V{-.028f * s, .0, -.012}, prev, b, stone);
                    rod(prev, b, .014, BRASS, 6);
                    if (j % 2 == 0)
                        rod(center, ler(center, b, .849), .007, BRONZE, 5);
                }
                prev = b;
            }
            ball(V{0, 0, -.351}, .032, BRASS, 9);
        }
        V eye{.242f * s, -.241f, .024};
        orb(eye, V{.059, .046, .041}, BRONZE, 13, 8);
        ball(eye + V{s * .022f, -.014f, .004f}, .034, INK, 12);
        ball(eye + V{s * .039f, -.026f, .011f}, .010, IVORY, 8);
        V a{.167f * s, -.227f, -.186f};
        for (int i = 0; i < 14; i++) {
            float v = (i + 1) / 14.f;
            V b{(.167f + .102f * v) * s, -.227f - .568f * v, -.186f - .231f * v + .233f * v * v};
            limb(a, b, .061 * (1 - v + .098), .061 * (1 - v) + .002, i < 3 ? BRASS : IVORY);
            a = b;
        }
        vector<V> cord;
        for (int j = 0; j <= 27; j++) {
            float k = j / 27.f;
            V q{.338f * s * sinf(k * PI), -.272f + .371f * k, .229f - .579f * k};
            cord.push_back(q);
            if (j % 3 == 0)
                ball(q, .022, BRASS, 9);
        }
        tube(cord, .016, IVORY);
    }
    // Spiral trunk of tapering carved segments and brass rings
    V start{0, -.254f, .094f};
    V prev = start;
    for (int j = 1; j <= 37; j++) {
        float u = j / 37.f;
        float a = 3.294f * powf(u, 1.138f);
        V b{.073f * sinf(PI * u), -.254f - .351f * u - .243f * (1 - cosf(a)),
            -.094f * u + .056f - .681f * sinf(a * .812f)};
        float w = .066f + .094f * sq(1 - u);
        limb(prev, b, w + .007, w, j % 7 == 1 ? BRASS : stone, 19);
        ball(b, w, stone, 12);
        prev = b;
    }
    orb(prev + V{.0, -.048, .023}, V{.046, .03, .034}, BRONZE, 10, 7);
    {
        Hold plaquette(V{0, -.298, .169}, rx(1.151));
        orb(O, V{.161, .183, .037}, BRASS, 19, 9);
        orb(Z * .022, V{.138, .151, .046}, TAN, 21, 9);
        star(Z * .057, .134, .061, 14, IVORY, BRASS);
        stud(Z * .073, .048, GOLD);
        for (int i = 0; i < 14; i++)
            ball(pol(tau * i / 14, .146, .046), .013, IVORY, 7);
    }
}
void chariot(float t) {
    float lift = windup(-.391, 2.851, t);
    float turn = sm(-.525, 2.87, t) * 1.92;
    float deck = .241 - 1.944 * (1 - lift);
    {
        Hold base(Z * deck);
        courses(3.41, 3.937, 0, 1.74, TAN, 10);
        for (int j = 0; j < 4; j++) {
            bool side = j % 2;
            float w = side ? 3.931 : 3.427;
            Hold a(O, rz(j * PI / 2));
            Hold q(-Y * (side ? 1.774f : 2.017f));
            for (int k = 0; k < 13; k++) {
                float x = (k - 6) * w / 13;
                Hold panel(X * x + Z * .694, sca(.7));
                slab(0, 0, 0, .354, .084, .672, STONE, .017, DARKGOLD);
                Hold figure(-Y * .092);
                carving(k % 2);
            }
            for (int i = 0; i < 28; i++) {
                float x = (i - 13.5) * w / 28;
                V p{x, -.045, 1.529};
                slab(x, 0, 1.474, .091, .232, .171, SAND, .018, BRASS);
                ball(p - Y * .093, .034, BRASS, 7);
            }
        }
    }
    for (int s : {1, -1}) {
        for (int j : {1, -1}) {
            V a{s * (1.116f + .846f * sm(.12, 2.278, t)), j * 1.176f, .942f};
            Hold axle(a, rz(s * PI / 2));
            rod(O, Y * 1.09, .137, STEEL, 12);
            wheel(O, -s * turn, .828, TAN, 1);
        }
    }
    float z = deck + 1.742;
    courses(3.663, 4.233, z, .229, SAND, 3);
    float h = windup(.457, 3.275, t);
    {
        Hold cell(Z * (z + .222 - 2.027 * (1 - h)));
        slab(0, .171, 0, 2.096, 2.331, 2.021, TAN, .023, BRASS);
        for (int j = 0; j < 4; j++) {
            Hold v(O, rz(j * PI / 2));
            float off = j % 2 ? 1.071f : j == 0 ? 1.011f : 1.34f;
            slab(0, -off, 0, 1.219, .117, 1.786, BLACK, .039, DARKGOLD);
            xzpanel(0, -off - .036, 0, 1.441, 1.84, .117, SAND, .156);
            xzpanel(0, -off - .094, .09, 1.251, 1.62, .044, BRASS, .091);
            if (!j) {
                for (int k = 0; k < 3; k++)
                    xzpanel(0, -off - .157f - k * .034f, .126 + k * .054, 1.064 - .109 * k,
                            1.552 - .081 * k, .044, k % 2 ? SAND : DARKGOLD, .073);
                V cen{.0, -off - .248f, .889f};
                cyl(cen + Z * .117, .014, .662, BRONZE, 7);
                bezel(cen - Z * .108, .171, .057, BRASS, .014, GOLD, 18);
                orb(cen, V{.126, .126, .196}, AMBER, 12, 7);
                for (int i = 0; i < 8; i++)
                    cyl(cen + pol(i * PI * .25, .137, -.082), .009, .228, DARKGOLD, 5);
                ball(cen + Z * .173, .083, BRASS, 9);
            }
            if (j > 0) {
                Hold relief(-Y * (off + .218) + Z * .175, sca(2.364));
                carving(1, TAN);
            }
            for (int k : {-1, 1}) {
                V a{.821f * k, -off - .119f, 0};
                templePost(a, 2.011, 1);
                V b{1.419f * k, -1.667f, 0};
                if (j % 2)
                    b = V{1.667f * k, -1.419f, 0};
                if (j % 2 == 0) {
                    templePost(b, 2.011, 1, TAN);
                    Hold relief(b - Y * .215 + Z * .32, sca(1.736));
                    carving(1);
                }
            }
            for (int k = -4; k <= 4; k++)
                slab(k * .223, -off - .108, 1.811, .147, .227, .192, TAN, .016, BRASS);
        }
    }
    {
        Hold cap(Z * (z + .241 + 2.006 * h));
        courses(3.36, 3.813, 0, .324, TAN, 4);
        for (int j = 0; j < 4; j++) {
            Hold w(O, rz(PI / 2 * j));
            float width = j % 2 ? 3.823 : 3.361, off = j % 2 ? 1.704 : 1.934;
            for (int k = -9; k <= 9; k++) {
                float x = width * k / 19;
                slab(x, -off, .011, .133, .266, .226, SAND, .019, BRASS);
                V q{x, -off, .256f};
                bar(q, q + Z * .132 - Y * .274, .134, .078, TAN, .011);
            }
        }
        for (int j = 0; j < 3; j++)
            slab(0, 0, .337 + j * .089, 4.07 - .226 * j, 4.6 - .226 * j, .097, TAN, .023, BRASS);
        courses(3.032, 3.385, .594, .274, SAND, 4);
        for (int j = 0; j < 4; j++) {
            Hold edge(O, rz(j * PI / 2));
            float delta = j % 2 ? 1.428 : 1.634;
            for (int k = -4; k <= 4; k++) {
                V a{k * .317f, -delta, .86f};
                slab(a.x, a.y, a.z, .266, .223, .211, STONE, .021, TAN);
                {
                    Hold m(a + Z * .211, ry(PI / 2));
                    cyl(-Z * .132, .11, .264, TAN, 10, false);
                }
                {
                    Hold m(a - Y * .12 + Z * .093, rx(PI * .5));
                    star(O, .089, .049, 12, BRASS, SAND);
                }
            }
        }
        slab(0, 0, .839, 2.511, 2.821, .174, SAND, .041, BRASS);
        // Richly carved lotus on the capstone seen as the camera climbs
        {
            Hold emblem(Z * 1.012, rz(.57 * windup(2.116, 5.381, t)));
            bezel(O, 1.163, .041, STONE, .011, BRONZE, 72);
            for (int i = 0; i < 3; i++)
                ring(Z * .038, 1.081 - .081 * i, .034, .021, i % 2 ? BRONZE : BRASS, 78);
            petals(Z * .04, .176, .941, 24, .03, .87, .052, SAND, TAN, BRASS, true);
            bezel(Z * .087, .316, .077, BRONZE, .024, BRASS, 24);
            star(Z * .161, .293, .172, 24, IVORY, BRONZE);
            stud(Z * .173, .107, BRASS);
        }
    }
    for (int s : {-1, 1}) {
        V p{1.168f * s, -2.868f, .109f};
        slab(p.x, p.y, p.z, 1.137, 1.919, .181, SAND, .024);
        slab(p.x, p.y, p.z + .068, 1.171, 1.954, .053, BRONZE, .013, BRASS);
        for (int k = -3; k <= 3; k++) {
            V v{p.x + k * .151f, p.y - .987f, p.z + .107f};
            ball(v, .028, BRASS, 9);
        }
        tusk(p + Z * .177, 1.112);
    }
    for (int i = 0; i < 12; i++) {
        float q = windup(.492 + i * .096, 2.451 + .094 * i, t);
        slab(0, -2.146 - i * .166, .112, 1.183, .252, (12 - i) * .169 * q, STONE, .017, TAN);
    }
}
void boulder(V p, V r, float turn, int m, int seed) {
    Hold a(p, rz(turn) * scale(r.x, r.y, r.z));
    Rnd gen{unsigned(seed)};
    float phase = gen(0, 3.14);
    auto ringpoint = [&](int i, int j) {
        float t = j / 7.f * PI - PI / 2;
        float z = sinf(t);
        z = copysign(powf(abs(z), .757), z);
        float angle = i * tau / 10 + phase;
        return pol(angle,
                   powf(abs(cosf(t)), .61f) *
                       (.81f + .31f * noise2(cosf(angle) + seed * .541, sinf(angle) + j * .233)),
                   z) +
               X * .16 * sinf(t);
    };
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 7; j++)
            g.quad(ringpoint(i, j), ringpoint(i + 1, j), ringpoint(i + 1, j + 1), ringpoint(i, j + 1),
                   m);
}
void hall(V p, float a, int n, float s, int detail) {
    Hold h(p, rz(a) * sca(s));
    float w = 2.27 * n;
    courses(w, 4.911, -.41, 1.038, STONE, 6);
    for (int j = 0; j < n; j++)
        for (int k : {-1, 0, 1})
            templePost(V{(j - (n - 1) * .5f) * 2.27f, k * 1.734f, .612}, 3.692, detail || k == 1, TAN);
    courses(w, 4.963, 4.304, .414, TAN, 4);
    slab(0, 0, 4.706, w + .56, 5.461, .236, SAND, .041, BRASS);
    for (int i = 0; i < n * 3; i++) {
        float x = (i - (n * 3 - 1) * .5) * .757;
        slab(x, 0, 4.941, .746, 5.047, .191, STONE, .024, BRASS);
        for (int k : {-1, 1}) {
            V p{x, 2.292f * k, 5.127};
            slab(p.x, p.y, p.z, .593, .342, .214, TAN, .021, BRASS);
            if (i % 3 == 0) {
                Hold dome(p + Z * .206, ry(PI / 2));
                cyl(-Z * .289, .158, .572, TAN, 11, false);
            }
            if (i % 2 == 0) {
                cyl(V{x, 1.992f * k, 3.617f}, .021, .697, BRASS, 7);
                ball(V{x, 1.991f * k, 3.531f}, .086, AMBER, 8);
            }
        }
    }
}
void copperwork() {
    float tick = windup(-.71, 3.442, sec);
    // The foundation ring turns beneath the raising shrine.
    V center{0, -.612f, .128f};
    bezel(center - Z * .083, 3.872, .083, SAND, .017, BRONZE, 143);
    for (float r : {2.791f, 2.944f, 3.717f, 3.769f, 3.945f, 4.132f}) {
        ring(center, r, .032, .013, BRONZE, 181, .006, BRASS);
    }
    ring(center, 3.836, .143, .014, STONE, 184, .007, BRASS);
    for (int i = 0; i < 48; i++) {
        Hold spin(center, rz(PI * i / 24 - .23f * (1 - tick)));
        V q = X * 3.342 + Z * .016;
        rhomb(q, X * .324, Y * .19, .008, STONE, BRONZE);
        rhomb(q + Z * .01, X * .298, Y * .144, .011, TAN, STONE);
        rhomb(q + Z * .024, X * .175, Y * .066, .007, BRONZE, BRASS);
        ball(X * 3.859 + Z * .016, .023, BRASS, 6);
    }
    for (int i = 0; i < 4; i++) {
        Hold direction(center + Z * .016, rz(PI / 2 * i));
        for (int side : {-1, 1}) {
            V a{4.289f, side * .172f, 0};
            for (int k = 0; k < 14; k++) {
                V next = a + X * .118 + Y * (.056f * side * cosf(k * .176f));
                bar(a, next, .039, .011, DARKGOLD);
                a = next;
            }
        }
    }
    // Fragments of the fine red paving inlay and occasional gilded studs.
    for (int s : {-1, 1}) {
        for (int i = 0; i < 35; i++) {
            float f = i * .39f;
            V p{(1.703f + .063f * sinf(i * .871f)) * s, -4.512f - f, .137f};
            rhomb(p, X * .131, Y * .162, .013, SAND, STONE);
            if (i % 3 == 0)
                stud(p + Z * .008, .046, BRASS);
        }
        for (float x : {.024f, .188f})
            slab(s * (1.417f + x), -10.242, .137, .032, 12.354, .012, BRONZE);
    }
}
void distantGate(V pos, float scaleA, float angle) {
    Hold arch(pos, rz(angle) * sca(scaleA));
    Rnd seed{27591};
    for (int s : {-1, 1}) {
        V p{3.389f * s, 0, 0};
        Hold mass(p);
        courses(3.711, 5.693, -.271, 4.489, TAN, 14);
        for (int j = -1; j <= 1; j++) {
            Hold k(V{j * 1.19f, -2.814f, .413f}, sca(.89));
            templePost(O, 4.254, 1, STONE);
        }
    }
    courses(10.52, 6.131, 4.14, .987, STONE, 7);
    for (int level = 0; level < 5; level++) {
        float w = 10.246 - level * .865, d = 5.937 - .356 * level, z = 5.131 + 1.528 * level;
        for (int j = -6; j <= 6; j++) {
            if ((level == 4 && (j > 3 || j < -5 || abs(j) < 2)) || (level == 3 && j > 5))
                continue;
            float x = j * w / 13;
            int m = seed.pick(9) == 0 ? BRICK : TAN;
            colour(seed(90, 159));
            for (int k = 0; k < 6; k++)
                slab(x, 0, z + k * .25, w / 13 - .009, d - .127 * k, .242, m);
            V a{x, -d * .48f, z + .056f};
            slab(x, a.y, z + .231, .53, .293, .95, STONE);
            xzpanel(x, a.y - .14, z + .233, .647, 1.078, .067, SAND, .081);
            if (level <= 2 || j % 2 == 0) {
                Hold relief(a - Y * .262 + Z * .189, sca(1.478));
                carving(j % 2, TAN);
            }
            slab(x, 0, z + 1.395, w / 13 + .008, d + .31, .139, SAND, .017);
            for (int k = 0; k < 4; k++)
                slab(x + (k - 1.5) * .17, -d * .516, z + 1.325, .147, .381, .129, BRASS);
            if (level == 4 || level == 3)
                for (int k = 0; k < seed.pick(3); k++)
                    slab(x, 0, z + 1.455 + k * .226, .531, 2.261, .219, STONE, .027);
        }
    }
}
void setting() {
    Rnd r{56311};
    distantGate(V{5.281, 15.917, .016}, .817, -.088);
    distantGate(V{19.796, -3.483, -.276}, .728, -PI * .491);
    for (int s : {-1, 1}) {
        for (int j = 0; j < 24; j++) {
            V p{s * (2.783f + j * .294f), r(4.84, 5.34), .136f};
            if (j % 5 == 1)
                bezel(p, .123, .131, BRONZE, .014, BRASS, 9);
            if (j % 5 == 1)
                ball(p + Z * .184, .037, AMBER, 8);
            for (int k = 0; k < 4; k++) {
                V q = p + V{r(-.168, .126), r(-.861, .162), .023f};
                orb(q, V{.036, .032, .021}, j % 4 ? ORANGE : CREAM, 6, 3);
            }
        }
        for (int j = 0; j < 15; j++) {
            V a{s * r(5.354f, 15.867f), r(12.366, 14.836), -.011f};
            if (j % 3 == 0)
                palm(a, r(4.162, 6.819), MOSS);
            else
                vegetation(a, r(2.84, 5.626), MOSS, 1);
        }
        for (int j = 0; j < 13; j++) {
            float y = -6.052 + 1.137 * j;
            V a{9.583f * s, y, .11};
            bezel(a, .139, .087, BRONZE, .011, GOLD, 15);
            for (int l = 0; l < 4; l++)
                orb(a + pol(l * PI * .5, .086, .089), V{.031, .026, .041}, ORANGE, 7, 4);
            ball(a + Z * .133, .034, AMBER, 7);
            if (j % 5 == 0) {
                V v = a + X * (.28 * s);
                bezel(v, .266, .317, SAND, .017, BRONZE, 9);
                for (int k = 0; k < 12; k++) {
                    V q = v + Z * .264;
                    V dir = pol(k * 2.39996, r(.251, .447), r(.21, .581));
                    V b = norm(cross(dir, Z)) * .113;
                    g.quad(q, q + dir * .48 + b, q + dir, q + dir * .48 - b, k % 2 ? MOSS : GREEN);
                }
            }
        }
    }
    // Grounded doves lift in three small groups as the wheel turns.
    for (int i = 0; i < 22; i++) {
        float v = i < 8 ? -1 : 1;
        float t = max(0.f, sec - 1.81f - r(.0, 1.252));
        float u = sm(0, .263, t);
        float wing = t * 19 + r(0, PI);
        V p{r(3.636, 5.588) * v + v * (1.512f + .131f * (i % 6)) * t,
            r(-4.29, -1.519) + .526f * t + .316f * t * t, .284f + r(.916f, 1.628f) * t + .109f * sq(t)};
        float size = r(.134, .188);
        p.z += .12f + size * .525f - .284f;
        float head = sm(.38, .97, sinf(4.234f * sec + i * 1.474f)) * (1.f - u);
        Hold bird(p, rz((v > 0 ? .14f : 2.865f) + .14f * (i % 3 - 1)) * ry(-.315 * u) * sca(size));
        int feather = i % 4 ? SLATE : IVORY;
        orb(O, V{.697, .311, .298}, feather, 11, 6);
        {
            Hold nod(O, ry(.84 * head));
            ball(V{.479, 0, .377f - .212f * u}, .253, feather, 9);
            for (int l : {-1, 1})
                ball(V{.547f, .221f * l, .413f - .212f * u}, .043, BRONZE, 6);
            g.tri(V{.67f, -.081f, .316f - .189f * u}, V{.91f, 0, .216f - .193f * u},
                  V{.671f, .078f, .31f - .19f * u}, BRASS);
        }
        for (int s : {-1, 1}) {
            V arm{-.089f, s * (.223f + .792f * u), .016f + .891f * sinf(wing) * u};
            V tip{-.392f, s * (.272f + 1.716f * u),
                  .068f + .845f * sinf(wing) * u + u * .789f * sinf(wing - .731f)};
            g.quad(X * .324, arm, arm - X * .594, -X * .283, feather);
            g.tri(arm, arm - X * .593, tip, feather);
            if (u > .14)
                for (int f = 0; f < 4; f++) {
                    float a = f * .238f;
                    V pt = tip * (1 - a) + (arm - X * .839) * a - X * .109;
                    g.tri(arm - X * .21, pt, pt + X * .164f, feather);
                }
            g.tri(-X * .28, -X * .842 + Y * .233 * s, -X, feather);
            if (u < .642) {
                V base = Y * .172 * s - Z * .541 - X * (.361 * u);
                rod(Y * .137 * s - Z * .19, base, .042, BRASS, 5);
                rod(base, base + X * .166, .031, BRASS, 5);
            }
        }
    }
}

void ruins() {
    Rnd r{9246};
    slab(0, 0, -1.033, 121, 121, .842, MOSS);
    slab(0, 0, -.254, 34, 34, .324, BRONZE);
    for (int i = -16; i <= 16; i++)
        for (int j = -15; j <= 15; j++) {
            colour(r(94, 147));
            slab(i + .499 * (j % 2), j * 1.08, .07, .99, 1.067, r(.038, .064), i % 5 ? STONE : SAND,
                 .014, BRONZE);
        }
    colour(0);
    for (int s : {-1, 1}) {
        hall(V{12.614f * s, s < 0 ? 5.098f : -2.435f, 0}, PI / 2, s < 0 ? 6 : 13, .687, 0);
        hall(V{8.866f * s, 11.139f, 0}, 0, 5, .65, 0);
        for (int i = 0; i < 9; i++) {
            V q{(3.131f + i * .527f) * s, -.241f, .113};
            slab(q.x, q.y, .113, .539, 1.664, .038, BRONZE);
            for (int j : {-1, 1})
                slab(q.x, q.y + j * .694, .151, .549, .061, .036, BRASS);
            gear(q + Z * .024, .265, 16, .094, (i % 2 ? 1 : -1) * .481 * T, DARKGOLD, BRASS, 5, .28, 1);
        }
    }
    // Columns nearest the viewer
    for (int s : {-1, 1}) {
        if (s > 0)
            templePost(V{-.716f, -10.122f, .119}, 6.236, 1);
    }
    hall(V{-.195, 8.465, 0}, 0, 5, .823, 1);
    for (int j = 0; j < 8; j++)
        slab(0, 6.149 - j * .231, 0, 4.517, .277, .595 - .067 * j, STONE, .025, TAN);
    for (int i = 0; i < 73; i++) {
        V p{r(-26, 26), r(13, 25), -.064};
        if (i % 3 == 0)
            palm(p, r(4.79, 7.917), MOSS);
        else
            vegetation(p, r(2.61, 4.873), LEAF, i % 4 == 1);
    }
    for (int j = 0; j < 167; j++) {
        float x = r(-46, 46), y = r(17.6, 35);
        float h = .971 + 4.881 * fb(x * .168, y * .209, 7) + 3.17 * sinf(x * .291);
        V p{x, y, 0};
        for (int k = 0; k < max(1.f, h); k++) {
            colour(r(79, 149));
            V size{r(1.213, 3.717), r(1.111, 2.881), r(.731, 1.793)};
            boulder(p, size, r(0, PI), r() < .731 ? STONE : TAN, 73 * j + k);
            p += V{r(-1.081, 1.391), r(-.476, .921), 1.391f * size.z};
        }
    }
    colour(0);
    for (int i = 0; i < 127; i++) {
        V q{r(16, 26) * (i % 2 ? 1.f : -1.f), r(-16, 15), 0};
        if (q.x < 0 && q.y < 1)
            continue;
        boulder(q, V{r(.59, 2.72), r(.63, 2.46), r(.61, 3.87)}, r(0, PI), STONE, i * 31);
        if (i % 5 == 0)
            palm(q, r(4.8, 8.1), MOSS);
    }
}
void visit() {
    cut(1122, 1275);
    float t = sec, p = soft(frac);
    fr.haze = F{.195, .182, .219, .027};
    fr.tint = F{1, .59, .266, 1};
    fr.sky = F{.317, .536, .811, .947};
    fr.mix = F{.464, .743, .919, 1.418};
    fr.fx = F{.853, 1.192, 1.192, 1};
    float angle = ler(-11, -66, p) + 1.29 * sinf(PI * p);
    float d = ler(16.64, 26.31, p);
    orbit(V{ler(.217f, -.201f, p), ler(-2.128f, -1.455f, p), ler(1.498f, 2.669f, sm(.01, .427, p))}, d,
          angle, ler(1.56, 9.118, p) + 25 * sm(.713, 1, p), 42.86, .096 + .047 * p, -.335,
          3.71 - 7.78 * p + 7.2 * sm(.724, 1, p));
    fr.other.x = d * .887;
    fr.point = F{0.f, -2.558, 2.671, float(.422f * sm(.876, 3.171, t))};
    sun(141 + 44 * p, 17.171 + 4.19 * p, 2.067, .082);
    ruins();
    setting();
    copperwork();
    chariot(t);
    flock(V{4.3, 2.53, 5.94}, 1.286, t, -1.87, 11);
    titleCard(6, 1188, 1271, .236, .818, 1);
    motes(5213, 1.228);
}
} // namespace hampi
