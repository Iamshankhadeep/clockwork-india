#pragma once
#include "sanctuary.h"
#include "ashva.h"
namespace odisha {
void scroll(V center, float size, int n, int metal) {
    Hold a(center, sca(size));
    for (int j = 0; j < n; j++) {
        Hold b(O, rz(tau * j / n));
        vector<V> line;
        for (int i = 0; i <= 13; i++) {
            float t = i / 13.f;
            line.push_back(X * .593f + pol(t * PI * 2.39 + PI, .347f - .27f * t, .036));
        }
        tube(line, .047, metal, 4);
    }
}
void solarDial(V pos, float s, float a, bool close) {
    Hold q(pos, rx(PI / 2) * rz(a) * sca(s));
    int m = close ? TAN : STONE;
    gear(-Z * .154, 1.023, 96, .127, -a * 1.731, BRONZE, GOLD, 12, .177, 1);
    ring(-Z * .046, .942, .156, .196, m, 136, .021, BRASS);
    ring(Z * .146, .942, .104, .026, DARKGOLD, 132, .005, BRONZE);
    for (float r : {.865f, .892f, .989f, 1.016f})
        torus(Z * .176, r, .012, BRASS, 124, 5);
    int n = close ? 128 : 64;
    for (int i = 0; i < n; i++) {
        Hold b(O, rz(tau * i / n));
        V x{.941, 0, .18};
        if (i % 2 == 0) {
            ball(x, .027, m, close ? 10 : 6);
            if (close) {
                ring(x, .034, .009, .011, GOLD, 12);
                stud(x + Z * .024, .009, GOLD);
            }
        } else
            rhomb(x, X * .043, Y * .027, .029, IVORY, BRASS);
    }
    for (int j = 0; j < 16; j++) {
        Hold spoke(O, rz(PI * j / 8));
        {
            Hold shaft(X * .118 + Z * .063, ry(PI / 2));
            if (j % 2) {
                cyl(O, .024, .836, BRASS, 10);
                for (int i = 0; i < 5; i++) {
                    V p = Z * (.191 + .113 * i);
                    bezel(p, .037, .053, BRONZE, .011, GOLD, 10);
                    ball(p + Z * .036, .034, TAN, 7);
                }
            } else {
                lathe(O,
                      {{.051, 0},
                       {.103, .064},
                       {.114, .112},
                       {.078, .187},
                       {.056, .224},
                       {.066, .278},
                       {.106, .347},
                       {.113, .415},
                       {.073, .492},
                       {.054, .539},
                       {.072, .59},
                       {.104, .647},
                       {.133, .751},
                       {.112, .823}},
                      m, close ? 22 : 10);
                for (float z : {.084f, .143f, .212f, .271f, .498f, .553f, .619f, .669f, .712f})
                    bezel(Z * z, z > .634 ? .123 : z < .169 ? .112 : .079, .022, BRASS, .007, GOLD, 12);
            }
        }
        if (j % 2 == 0) {
            V p{.514, 0, .127};
            bezel(p, .137, .069, BRONZE, .014, GOLDLEAF, 36);
            bezel(p + Z * .062, .113, .047, TAN, .007, IVORY, 32);
            if (close) {
                torus(p + Z * .113, .101, .008, BRASS, 24, 6);
                Hold artist(p + Z * .109 - rz(-PI * j / 8) * Y * .082,
                            rz(-PI * j / 8) * rx(-PI / 2) * sca(.276));
                hampi::carving(j % 3, BRONZE);
            } else
                star(p + Z * .108, .097, .057, 12, BRASS, IVORY);
            if (close) {
                for (float x : {.36f, .68f}) {
                    V l{x, 0, .122};
                    star(l, .061, .031, 12, GOLD, BRASS);
                    stud(l + Z * .004, .014, RUBY);
                }
            }
        }
    }
    bezel(-Z * .101, .229, .351, m, .034, BRASS, 96);
    for (int i = 0; i < 3; i++)
        bezel(Z * (.221 + .044 * i), .206 - .021 * i, .051, i % 2 ? BRONZE : m, .009, GOLD, 80);
    bezel(Z * .338, .139, .092, BRASS, .018, BRONZE, 56);
    torus(Z * .43, .104, .012, GOLD, 64, 6);
    bezel(Z * .414, .097, .038, TEAL, .011, BRASS, 56);
    star(Z * .452, .089, .049, 16, GOLD, IVORY);
    orb(Z * .467, V{.045, .045, .029}, RUBY, 16, 8);
    if (close) {
        scroll(Z * .256, .199, 16, BRASS);
        for (int j = 0; j < 48; j++)
            ball(pol(j * tau / 48, .194, .273), .009, IVORY, 7);
    }
}
void platform(float t, bool close) {
    float r = .132 * t + 1.337 * sm(.56, 3.324, t);
    slab(0, 0, -.163, 11.967, 10.11, 2.331, STONE, .096, BRASS);
    for (int j = 0; j < 4; j++) {
        if (close && j > 0)
            break;
        float l = j % 2 ? 10.11 : 11.97, d = j % 2 ? 5.977 : 5.046;
        Hold a(O, rz(PI / 2 * j));
        Hold b(-Y * d);
        for (int k = 0; k < 14; k++) {
            float y = .079 + .061 * cosf(k * 2.614);
            slab(0, -y * .5, k * .16, l + .164, y + .147, .162, k % 4 ? STONE : BRONZE, .014,
                 k % 3 ? TAN : BRASS);
            if (k % 5 == 1) {
                for (int i = 0; i < 72; i++) {
                    float x = (i / 72.f - .5f) * l;
                    slab(x, -y - .128, .027 + k * .16, l / 132, .176, .117, BRONZE, .009, BRASS);
                }
            }
        }
        for (int i = 0; i < 34; i++) {
            float x = l * ((i + .5) / 34 - .5);
            Hold frieze(V{x, -.216, .697});
            slab(0, 0, 0, .306, .121, .882, TAN, .025, DARKGOLD);
            if (close && x < .947) {
                Hold relief(-Y * .116 + Z * .136, sca(.736));
                hampi::carving(i % 2, STONE);
                cyl(X * .149, .028, .893, BRASS, 7);
            } else {
                Hold rose(-Y * .061 + Z * .439, rx(PI / 2));
                star(O, .139, .042, 10, STONE, BRASS);
            }
        }
        for (int k = -3; k <= 3; k++) {
            if (!k && j % 2 == 0)
                continue;
            float x = j % 2 ? k * l / 7 : (k + (k < 0 ? .5 : -.5)) * l / 6;
            if (j == 0 && abs(k) == 1)
                continue;
            if (close && k >= 0)
                continue;
            float scale = j % 2 ? .662 : .924;
            solarDial(V{x, -.348f, 1.125}, scale, (k % 2 ? 1 : -1) * r, close && k == -2);
        }
    }
    for (int i = 0; i < 18; i++)
        slab(0, -5.09 - .164 * i, .037, 3.114, .271, (18 - i) * .122, TAN, .017, BRASS);
    for (int j : {-1, 1}) {
        for (int i = 0; i < 11; i++)
            slab(1.671 * j, -5.221 - .226 * i, .033, .421, .3, (13 - i) * .196, STONE, .026, BRASS);
    }
}
void porch(float t) {
    float u = windup(1.631, 4.846, t);
    Hold floor(Z * (2.201 - 3.076 * (1 - u)));
    hampi::courses(8.906, 8.879, .0, .419, STONE, 4);
    slab(0, 0, .411, 7.881, 7.92, 2.916, STONE);
    for (int j = 0; j < 4; j++) {
        Hold a(O, rz(j * PI / 2));
        for (int k : {-1, 1})
            for (int i = 0; i < 6; i++) {
                float x = k * (1.514 + .447 * i);
                float y = -3.931 - .543 * (1 - i / 6.f) - .142 * (i % 3 == 0);
                slab(x, y + .374, .287, .473, 1.037, 2.971, STONE);
                for (int n = 0; n < 3; n++) {
                    float z = .361 + n * .935;
                    slab(x, y - .121, z, .423, .071, .887, BRONZE, .024, TAN);
                    xzpanel(x, y - .178, z + .018, .393, .859, .041, TAN, .07);
                    if (j < 2) {
                        Hold sculpture(V{x, y - .196f, z + .104f}, sca(1.081));
                        hampi::carving(n % 2, STONE);
                    }
                    for (int l = 0; l < 3; l++)
                        slab(x, y - .133, z + .869 + l * .051, .456, .276, .047, l % 2 ? BRASS : TAN,
                             .009);
                }
            }
        slab(0, -4.137, .282, 2.611, .681, 2.996, STONE);
        for (int k = 0; k < 6; k++)
            xzpanel(0, -4.52 - k * .051, .298, 2.519 - .173 * k, 2.939 - .107 * k, .081,
                    k % 2 ? TAN : BRASS, .119);
        slab(0, -4.893, .14, 1.467, .075, 2.412, NIGHT, .021, BRONZE);
        for (int k : {-1, 1}) {
            float a = k * .791;
            for (int i = 0; i < 4; i++)
                slab(a + k * i * .123, -4.946, .32, .052, .086, 2.138, BRASS, .02, GOLD);
            V q{a, -5.009f, .092};
            cyl(q, .063, .838, BRASS, 10);
            for (int n = 0; n < 4; n++) {
                V v = q + Z * (.619 + n * .139);
                cone(v, .05, .11, .048, BRASS, 12);
                for (int j = 0; j < 5; j++)
                    ball(v + pol(tau * j / 5, .095, .051), .016, LAMP, 7);
            }
        }
        for (int k = 0; k < 13; k++)
            slab(0, -4.986, 2.619 + k * .049, 2.039 - .137 * k, .15, .044, k % 2 ? BRASS : STONE, .012);
        for (int i = 0; i < 8; i++)
            slab(0, -4.486, 3.231 + i * .143, 3.711 - .346 * i, .684, .129, TAN, .021, BRASS);
    }
    float h = 3.285;
    for (int j = 0; j < 3; j++) {
        int n = 6 - j;
        float portion = windup(3.03 + j * .671, 5.429 + j * .618, t);
        for (int k = 0; k < n; k++) {
            float w = 9.861f - j * 1.91f - .383f * k;
            h += .217 * portion;
            slab(0, 0, h, w, w, .058, BRONZE, .011, GOLD);
            slab(0, 0, h + .047, w - .086, w - .086, .088, STONE, .014, TAN);
            slab(0, 0, h + .113, w - .43, w - .43, .109, ROOF, .016, STONE);
            if (k == 0 || k == n - 1) {
                for (int l = 0; l < 4; l++) {
                    Hold face(O, rz(l * PI / 2));
                    for (int i = 0; i < 50; i++)
                        slab(w * ((i + .5) / 50 - .5), -.493 * w, h + .007, .081, .139, .119, TAN);
                }
            }
        }
        float w = 7.096 - j * 1.987;
        h += .219 * portion;
        slab(0, 0, h, w, w, .516, BRONZE, .038, TAN);
        for (int l = 0; l < 4; l++) {
            Hold face(O, rz(l * PI / 2));
            for (int i = 0; i < 14; i++) {
                V q{w * ((i + .5f) / 14 - .5f), -.501f * w, h};
                cyl(q, .071, .55, STONE, 8, false);
                if (i % 3 == 1) {
                    Hold v(q - Y * .156, sca(.923));
                    hampi::carving(1, TAN);
                }
            }
        }
        h += .486 * portion;
    }
    {
        Hold crown(Z * h);
        for (int i = 0; i < 5; i++)
            bezel(Z * (.16 * i), 2.396 - .241 * i, .174, i % 2 ? TAN : STONE, .027, BRASS, 64);
        for (int j = 0; j < 48; j++)
            orb(pol(tau * j / 48, 1.351, .597), V{.114, .119, .207}, STONE, 9, 6);
        cone(Z * .793, 1.069, .434, .536, STONE, 40, false);
        bezel(Z * 1.321, .528, .184, BRASS, .048, GOLD, 32);
        finial(Z * 1.475, .267);
        ring(Z * .037, 2.389, .051, .079, DARKGOLD, 96, .013, BRASS);
        ring(Z * .104, 2.364, .056, .043, BRASS, 96, .012, GOLD);
        for (int j = 0; j < 48; j++) {
            Hold flute(O, rz(tau * j / 48));
            for (int k = 1; k < 5; k++) {
                float r = 2.417 - .241 * k, z = .16 * k;
                V p{r, 0, z + .073f};
                orb(p, V{.129, .086, .08}, STONE, 9, 4);
                if (k == 2 && j % 2 == 0)
                    ball(p + X * .103, .051, BRASS, 7);
            }
            if (j % 2 == 0) {
                V a{1.073, 0, .816}, b{.464, 0, 1.339};
                rod(a, b, .043, BRONZE, 7);
                V c = ler(a, b, .48);
                ball(c + Z * .019, .046, BRASS, 7);
            }
        }
        torus(Z * 1.428, .508, .042, GOLD, 63, 6);
        // The gilded collar catches the sun after the last tier locks home.
        V q{.0, .0, 1.634f};
        for (int j = 0; j < 16; j++) {
            float a = j * PI / 8;
            V t = q + pol(a, .286, .099);
            rod(q, t, .024, BRASS, 6);
        }
        orb(q + Z * .369, V{.097, .097, .112}, AMBER, 9, 6);
    }
}
void courser(V p, float scaleA, float a, int j, float delay) {
    float f = (filmFrame - 1630) / 24.f, life = f + (.419f * j);
    float rise = windup(-.541f + delay, 1.237f + delay, f);
    float arrival = windup(-.556f + delay * .803f, .427f + delay * .731f, f);
    float step = (j == 1 ? 1 : arrival);
    float phase = life * 1.318f + j * 1.253f + 1.386f;
    {
        Hold mounting(V{p.x, p.y, .036f}, rz(-PI / 2 + a) * sca(scaleA));
        slab(.53, 0, -.013, 3.87, 1.972, .091, WALNUT, .031, BRONZE);
        slab(.53, 0, .078, 3.699, 1.798, .011, INK);
        float aperture = j == 1 ? 1 : sm(-.801f + delay * .782f, -.273f + delay * .776f, f);
        for (int k : {-1, 1}) {
            float w = .897f * (1 - aperture);
            if (w > .014f) {
                slab(.53, k * (.906f - .51f * w), .091, 3.696, w, .031, BRONZE, .011, BRASS);
                for (int i = -6; i <= 6; i++) {
                    slab(.531 + i * .277, k * (.906f - .503f * w), .12, .025, w, .016, DARKGOLD);
                    if (w > .448)
                        ball(V{.531f + i * .277f, .833f * k, .129f}, .029, BRASS, 7);
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            float l = i % 2 ? 1.856f : 3.818f;
            Hold trim(X * .53 + Z * .079, rz(i * PI / 2));
            slab(0, -(i % 2 ? 1.886 : .936), 0, l, .053, .062, DARKGOLD, .014, GOLD);
        }
    }
    p.z += -4.173f * (1 - step);
    Hold animal(p, rz(-PI / 2 + a) * sca(scaleA));
    // Fluted drum and engraved contour on each winding pivot
    gear(-Z * .167, 1.012, 41, .257, .671f * step + 1.147f * rise, BRONZE, GOLD, 11, .41, 1);
    bezel(Z * .064, .967, .077, STONE, .018, BRASS, 55);
    cyl(Z * .141, .881, .009, TEAL, 48);
    ring(Z * .149, .843, .024, .014, GOLD, 48);
    marks(Z * .149, .826, 35, .014, .013, BRASS, .102, .121 * rise, 5);
    {
        Hold winding(X * .537 + Z * .033, rz(.18 * (1 - step)));
        for (int k = 0; k < 5; k++)
            slab(.0, .0, -.059 - k * .099, 3.336 + k * .094, 1.551 + .069 * k, .107, k % 2 ? TAN : STONE,
                 .017, BRASS);
        for (int side : {-1, 1}) {
            for (int i = 0; i < 14; i++)
                slab((i - 6.5) * .219, .873 * side, -.246, .137, .114, .106, BRONZE, .017, BRASS);
            V v{side * 1.367f, 0, .041f};
            gear(v, .341, 23, .047, -.731f * step - .147f * rise, BRASS, BRONZE, 8, .369, 1);
            stud(v + Z * .05, .093, BRASS);
        }
    }
    float turn = j == 1   ? .997f
                 : j == 2 ? .845f
                 : j == 3 ? .967f
                 : j == 4 ? .944f
                 : j == 5 ? -.381f
                 : j == 6 ? -.179f
                          : -.256f;
    float sweep = turn * windup(1.037f + delay * .337f, 2.328f + delay * .561f, f);
    M orient = rz(.124f * (1 - rise) + sweep);
    Hold lift(orient * X * .636f + Z * .156, orient);
    ashva::horse(.156f + (.832f - .113f * ((j + 2) % 3)) * rise + .076 * sinf(life * 2.213f), phase, j,
                 j == 1);
}
void procession() {
    courser(V{3.133, -10.051, .37}, 1.094, .206f, 1, .08);
    courser(V{4.711, -7.314, .316}, .853, .157f, 2, .60);
    courser(V{6.89, -8.124, .324}, .91, .287f, 3, .983);
    courser(V{9.359, -6.721, .327}, .842, .466f, 4, 1.334);
    courser(V{-3.187, -9.056, .37}, 1.078, -.367f, 5, 1.72);
    courser(V{-5.219, -7.336, .341}, .939, -.524f, 6, 1.071);
    courser(V{-7.629, -7.781, .316}, .873, -.411f, 7, 1.329);
}

void natamandira() {
    Hold hall(V{0, -18.093, .032});
    for (int k = 0; k < 9; k++) {
        float w = 8.687 + ((k == 0 || k == 8) ? .33 : k % 2 ? .123 : .201);
        slab(0, 0, .143 * k, w, w, .141, k % 3 ? STONE : TAN, .022, k == 8 ? BRASS : STONE);
    }
    for (int j = 0; j < 4; j++) {
        Hold face(O, rz(j * PI / 2));
        for (int i = 0; i < 9; i++)
            slab(0, -4.354 - .249 * i, 0, 2.971, .271, 1.281 - .138 * i, TAN, .019, BRASS);
        for (int k : {-1, 1}) {
            for (int i = 0; i < 7; i++) {
                V pos{k * (1.817f + .374f * i), -4.417f, .286};
                slab(pos.x, pos.y, pos.z, .364, .061, .721, BRONZE);
                Hold relief(pos - Y * .121, sca(.976));
                hampi::carving(i % 2, STONE);
            }
        }
    }
    Rnd r{44577};
    for (int x = -2; x <= 2; x++)
        for (int y = -2; y <= 2; y++) {
            if (!x || !y)
                continue;
            V a{1.732f * x, 1.732f * y, 1.286};
            float h = (abs(x) == 1 && abs(y) == 1) ? 3.123f : r(1.513f, 2.371f);
            if (x == -2 && y == 1)
                h = .768;
            for (int j = 0; j < 4; j++)
                slab(a.x, a.y, a.z + .097 * j, .921 - .061 * j, .921 - .061 * j, .109,
                     j % 2 ? TAN : STONE, .021, BRASS);
            V base = a + Z * .384;
            {
                Hold relief(base);
                slab(0, 0, 0, .51, .556, h * .66, STONE, .031, TAN);
                for (int f = 0; f < 4; f++) {
                    Hold side(O, rz(f * PI / 2));
                    if (h > 1.06) {
                        xzpanel(0, -.281, .054, .504, h * .576, .033, TAN);
                        {
                            Hold figure(V{0, -.307f, .088f}, sca(min(1.24f, h * .729f)));
                            hampi::carving(x % 2, TAN);
                        }
                    }
                }
                for (int j = 0; j < 3; j++)
                    bezel(Z * (h * .631 + .079 * j), .423 - .021 * j, .091, j % 2 ? TAN : STONE, .017,
                          BRASS, 8);
                cone(Z * (h * .647 + .203), .321, .281, h * .221, STONE, 8, false);
                slab(0, 0, h * .872 + .167, .695, .708, .111, TAN, .032, STONE);
                if (abs(x) == 1 && abs(y) == 1) {
                    slab(0, 0, h * .875 + .277, 1.043, .987, .188, STONE, .021, TAN);
                    for (int k : {-1, 1})
                        slab(.226 * k, 0, h * .875 + .458, .317, .629, .151, TAN, .035, STONE);
                }
            }
        }
}
void relic(V pos, float facing, float size) {
    Hold gate(pos, rz(facing) * sca(size));
    for (int i = 0; i < 6; i++) {
        float d = i % 3 == 0 ? .225f : 0;
        slab(0, 0, .156 * i, 4.792 + d, 5.544 + d, .168, i % 2 ? TAN : STONE, .022, BRONZE);
    }
    for (int k : {-1, 1}) {
        for (int i = 0; i < 4; i++) {
            V a{1.716f * k, 1.276f * (i - 1.5f), .931};
            slab(a.x, a.y, a.z, 1.171, 1.251, 1.541, STONE, .026, TAN);
            for (int j = 0; j < 4; j++)
                slab(a.x, a.y, a.z + .231 * j, 1.381 - j * .041, 1.339, .094, TAN, .017, STONE);
            if (i == 0) {
                for (int j = -1; j <= 1; j++) {
                    V v = a + X * (j * .352) - Y * .666 + Z * .176f;
                    Hold art(v, sca(1.173));
                    hampi::carving(j % 2, TAN);
                }
            }
        }
        V v{.932f * k, -2.318, .893};
        hampi::templePost(v, 1.938f, 0, STONE);
    }
    for (int i = 0; i < 5; i++) {
        float w = 5.029 - .403 * i;
        slab(0, 0, 2.426 + .231 * i, w, w + .427, .188, i % 2 ? TAN : STONE, .021, BRASS);
        slab(0, 0, 2.602 + .231 * i, w - .412, w + .02, .094, BRONZE, .022, STONE);
    }
    for (int i = -3; i <= 3; i++)
        for (int j = -3; j <= 3; j++) {
            if (i + j > 1 || i == 2 || (i == -1 && j == -1))
                continue;
            slab(i * .462, j * .5, 3.47, .449, .48, .317 + .157 * (j % 2), STONE, .049, TAN);
        }
    for (int i = 0; i < 7; i++)
        slab(0, -2.802 - i * .178, 0, 1.68, .257, .935 - .13 * i, TAN, .021, BRASS);
}
void palmleaf(V p, float h, int id, int high = 0) {
    Hold tree(p, rz(id * 1.216f) * sca(h));
    Rnd r{unsigned(64750 + id * 819)};
    V a;
    float curl = r(.033f, .169f);
    for (int i = 0; i <= 13; i++) {
        float t = i / 13.f;
        V b{curl * sinf(t * 1.999f), .019f * sinf(t * 4.32f), .89f * t};
        if (i) {
            ashva::legSection(a, b, .028f - .014f * t, .026f - .013f * t, WALNUT, 7);
            if (high)
                rod(a, ler(a, b, .147), .028 - .013 * t, BRONZE, 7);
        }
        a = b;
    }
    for (int i = 0; i < 14; i++) {
        V v = pol(i * 2.399f), w = cross(v, Z);
        float lift = r(.141, .449), length = r(.31, .528);
        V q = a;
        for (int k = 1; k <= 10; k++) {
            float u = k / 10.f;
            V b = a + v * (length * u) +
                  Z * (lift * u - .336f * u * u + .009f * sinf(id + u * 3 + T * 2) * u * u) +
                  w * .061 * u * u;
            float width = .048f * powf(max(.004f, sinf(PI * u)), .68f);
            for (int s : {-1, 1}) {
                V mid = (s * w + v * .638f - Z * .52f) * width;
                g.quad(b, b + mid, q + mid, q, i % 3 ? LEAF : GREEN);
                if (high) {
                    V sharp = (s * w * .983f + v * 1.796f - Z) * width;
                    g.tri(q + mid * .71, ler(q, b, .847) + mid * .78, q + sharp,
                          (i + k) % 3 ? LEAF : GOLDLEAF);
                }
            }
            if (high)
                rod(q, b, .0027, GOLDLEAF, 4);
            q = b;
        }
    }
}
void screen() {
    Rnd r{123653};
    for (int j = 0; j < 3; j++)
        for (int i = 0; i < 29; i++) {
            V p{-28.f - j * 7.f + r(-2, 2), -47.f + i * 3.262f, -.127};
            if (i % 2)
                palm(p, r(4.396, 9.68), MOSS);
            else
                vegetation(p, r(3.786, 9.227), j % 3 ? MOSS : LEAF, i % 4 == 2);
        }
    // Fine green hammered metal moss between slabs
    for (int i = 0; i < 217; i++) {
        float x = r(-18, 18), y = r(-22, 16);
        if (abs(x) < 9.79f && y < 6.276 && y > -13.491)
            continue;
        if (abs(x) < 6.294f && y < -11.47)
            continue;
        if (abs(x) > 9.272 && abs(x) < 14.463 && abs(y) < 5.426)
            continue;
        V p{x, y, -.113};
        float h = r(.168, .977);
        for (int j = 0; j < 12; j++) {
            V d = pol(j * 2.39f, r(.17, .714) * h, r(.32, 1.108) * h);
            V w = norm(cross(d, Z)) * .164 * h;
            V u = p + d * .401f + Z * .177f * h;
            int c = (i + j) % 4 ? MOSS : LEAF;
            g.quad(p, u + w, p + d, u - w, c);
        }
    }
}

void precinct() {
    Rnd r{77219};
    slab(0, 0, -2.1, 183, 183, 1.942, MOSS);
    screen();
    slab(0, -1.164, -.241, 19.27, 24, .252, STONE);
    slab(0, -13.481, -.204, 11.463, 21.696, .214, STONE);
    for (int k : {-1, 1}) {
        slab(10.471 * k, 1.889, -.261, 8.813, 8.671, .272, STONE);
        slab(10.832 * k, -12.664, -.283, 4.311, 28.963, .237, LEAF);
    }
    // Flagstones are set individually around an asymmetric garden.
    for (int j = -20; j <= 13; j++)
        for (int i = -15; i <= 15; i++) {
            float x = 1.071f * i + .328f * (j % 2), y = 1.179f * j;
            if (abs(x) > 10.31 && (y < -4.13 || y > 8.614))
                continue;
            if (abs(x) > 5.87f && y < -12.66)
                continue;
            if (abs(x) < 5.52f && abs(y) < 4.51)
                continue;
            colour(r(103, 149));
            slab(x, y, -.008, 1.052, 1.158, r(.029, .045), r() < .937 ? STONE : TAN, .009, BRONZE);
        }
    colour(0);
    natamandira();
    relic(V{-11.706, 1.993, .041}, .381, .92);
    relic(V{11.807, 1.231, .041}, -.612, 1.163);
    for (int k : {-1, 1}) {
        for (int i = 0; i < 13; i++) {
            float x = k * 1.554f;
            float y = -8.15 - i * .659;
            slab(x, y, .033, .036, .666, .021, DARKGOLD);
            slab(x + .168 * k, y, .033, .046, .671, .017, BRASS);
            rhomb(V{x + .081f * k, y, .058}, X * .068, Y * .224, .019, BRASS, STONE);
            if (i % 4 == 1) {
                V p{x + .418f * k, y, .031f};
                bezel(p, .247, .182, STONE, .029, BRASS, 12);
                bezel(p + Z * .182, .159, .081, BRONZE, .024, GOLD, 12);
                ball(p + Z * .271, .044, AMBER, 8);
            }
        }
        for (int i = 0; i < 32; i++) {
            float t = i * .672f;
            float b = sinf(t);
            V p{k * (12.81f + 1.24f * b), -16.33f + i * .901f, .017};
            if (p.y > -3.56 && p.y < 6.69)
                continue;
            if (i % 4 == 1)
                vegetation(p, r(.51, 1.967), MOSS, 1);
            else
                hampi::boulder(p, V{r(.246, 1.021), r(.317, .966), r(.131, .819)}, r(.0, PI),
                               i % 3 ? STONE : MOSS, i * 7);
        }
        for (int i = 0; i < 102; i++) {
            float x = k * r(13.3f, 26), y = r(-23, 18);
            if (x > 12 && y < -3.811f) {
                if (i % 4)
                    continue;
                vegetation(V{x, y, -.214}, r(.41, 1.527), MOSS, 1);
                continue;
            }
            V q{x, y, -.181};
            if (i % 2 == 0)
                palmleaf(q, r(3.512, 7.306), i + 129 * k, i % 7 == 0);
            else if (i % 5 == 1)
                vegetation(q, r(.818, 3.612), MOSS, 1);
            else
                vegetation(q, r(.928, 2.686), LEAF, 1);
        }
        // Broken fragments of relief and low shrubs shaded by fan palms
        for (int i = 0; i < 21; i++) {
            V p{k * r(7.918, 14.11), r(-4.079, 9.461), .017};
            if (p.y > -2.684 && p.y < 4.034 && abs(p.x) > 8.914)
                continue;
            Hold garden(p, rz(r(0, PI)));
            if (i % 3 == 1) {
                slab(0, 0, 0, r(.461, 1.193), r(.281, .638), r(.149, .461), STONE, .043, TAN);
                for (int k = -2; k <= 2; k++)
                    slab(k * .099, -.211, .061, .061, .251, .109, TAN, .022);
            } else {
                for (int j = 0; j < 19; j++) {
                    V tip = pol(j * 2.399f, r(.143, .657), r(.317, 1.141));
                    V u = norm(cross(tip, Z)) * .128;
                    V q = tip * .512 + Z * .072;
                    g.quad(O, q + u, tip, q - u, j % 3 ? MOSS : LEAF);
                }
            }
        }
        palmleaf(V{8.481f * k, 4.733f, -.012}, 5.619, k * 37, 1);
        palmleaf(V{(k == 1 ? 9.614f : -10.686f), -2.214, -.012}, 4.481, 73 * k, 1);
    }
    for (int i = 0; i < 256; i++) {
        V p{r(-43, 38), r(7.684, 45), -.18f};
        if (i % 4)
            palm(p, r(3.167, 9.611), i % 5 ? MOSS : LEAF);
        else
            vegetation(p, r(1.27, 4.481), MOSS, i % 3 > 0);
    }
}

void visit() {
    cut(1529, 1732);
    float t = sec;
    bool close = filmFrame < 1630;
    float d;
    if (close) {
        float p = .223f + .777f * soft((filmFrame - 1580) / 50.f);
        d = ler(1.991, 6.311, p);
        V q{ler(-3.177, -2.976, p), -5.412f - .149f * (1 - p), ler(1.084, 1.168, p)};
        orbit(q, d, ler(-56, 13, p), ler(19, 1.67, p), 46.67, .029 + .031 * p, -.046, -16 + 19 * p);
        sun(ler(176, 295, p), ler(4.6, 13.3, p), 1.496, .058);
        fr.haze = F{.189, .152, .191, .039};
        fr.tint = F{1, .581, .261, 1};
        fr.sky = F{.223, .391, .666, .718};
        fr.mix = F{.415, .806, .941, .568};
        fr.fx = F{1.086, 1.103, 1.05, 1};
        fr.point = F{ler(-4.11, -1.99, p), -6.03f, 1.633f, .139f};
    } else {
        float p = soft((filmFrame - 1630) / 102.f);
        float s = (filmFrame - 1630) / 24.f;
        float open = sm(.049f, 1.869f, s);
        float height = sm(.413f, 4.21f, s);
        V rider{3.181, -10.113f, 2.331f + .196f * sm(-.25, .84, s)};
        d = ler(15.927, 50.671, open) + 10.36 * p;
        V target = ler(rider, V{.081f, -1.477f, 4.301f + 1.112f * height}, open);
        orbit(target, d, ler(78, 44, open) - 25.18 * p, ler(4.63, 15.987, open) + 9.38f * height, 41.76,
              .137 + .079 * p, -.18 - .77 * open, 5.31f - 8.629f * open + 4.53 * p);
        sun(159 - 43 * p, 15 + 14 * p, 2.21, .081);
        fr.haze = F{.213, .233, .252, .026};
        fr.tint = F{1, .641, .31, 1};
        fr.sky = F{.327, .576, .839, .966};
        fr.mix = F{.436, .813, 1.057, 1.639};
        fr.fx = F{.919, 1.169, 1.21, 1};
        titleCard(9, 1664, 1731, .168, .837, .998);
        precinct();
        porch(t);
        procession();
        fr.point = F{ler(5.412, .0, open), ler(-11.96, -6.824, open), ler(3.731, 3.711, open),
                     ler(2.071, 2.057, open)};
        flock(V{-8.6f, -.12f, 7.61f}, 2.72, t - 4.2, 1.53, 19);
    }
    fr.other.x = d * .851;
    platform(t, close);
    motes(5152, close ? .539 : 2.08);
}
} // namespace odisha
