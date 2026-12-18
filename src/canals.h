#pragma once
#include "tusker.h"
#include "hill.h"
#include "sanctuary.h"
namespace kerala {
void coconut(V pos, float height, int seed, int lod = 1) {
    Rnd rand{unsigned(seed + 271)};
    Hold q(pos, rz(rand(.0, tau)) * sca(height));
    V a = O;
    float lean = rand(-.201, .33);
    for (int i = 1; i <= 18; i++) {
        float u = i / 18.f;
        V b{lean * (1 - cosf(u * 2.3f)), .067f * sinf(u * 3.73f), .842f * u};
        float d = .027f - .013f * u;
        turned(a, b, d, d - .001, WOOD, 7);
        turned(a, ler(a, b, .177), d + .0007, d + .002, BRASS, 7);
        a = b;
    }
    for (int j = 0; j < 12; j++) {
        float ph = j * 2.39996f + rand(-.064, .091);
        V v = pol(ph), w = cross(v, Z);
        float d = rand(.236, .463), l = rand(.163, .451);
        V last = a;
        float phase = seed * .066 + j + T * 1.86f;
        for (int i = 1; i <= 14; i++) {
            float u = i / 14.f;
            float sag = (.006f * sinf(phase + u)) * u;
            V b = a + v * l * u + Z * (d * u - .389f * u * u + sag) + w * (.046f * u * u);
            float wing = .067f * powf(max(.001f, sinf(PI * u)), .663f);
            int m = (i + j) % 4 ? GREEN : LEAF;
            for (int s : {-1, 1}) {
                V leaf = w * wing * s - Z * wing * .634f + v * wing * .817f;
                g.quad(last, b, b + leaf, last + leaf * .824f, m);
                if (lod)
                    g.tri(last + leaf * .753f, last + .774f * (b - last) + leaf * .733f,
                          last + leaf * 1.331f, i % 4 ? LEAF : GOLDLEAF);
            }
            if (lod)
                rod(last, b, .0028, BRASS, 4);
            last = b;
        }
    }
    for (int k = 0; k < 5; k++)
        ball(a + pol(k * 1.18, .034, -.036), .023, BRONZE, 7);
}
void tilehouse(V q, float s, float rot) {
    Hold a(q, rz(rot) * sca(s));
    slab(0, 0, 0, 2.987, 2.149, .277, STONE, .042, BRASS);
    slab(0, .147, .258, 2.783, 1.728, 1.187, CREAM, .033, IVORY);
    for (int j = -2; j <= 2; j++) {
        slab(j * .514, -.741, .41, .347, .036, .683, j % 2 ? DIM : WOOD);
        xzpanel(j * .514, -.779, .373, .391, .754, .047, BRONZE, .079);
        for (int k = -1; k <= 1; k++)
            slab(j * .514 + k * .103, -.774, .441, .019, .037, .607, WALNUT);
    }
    for (int j = -3; j <= 3; j++)
        cyl(V{.471f * j, -1.012, .221}, .044, 1.211, WOOD, 7);
    for (int j : {0, 1})
        for (int k : {-1, 1}) {
            float h = j ? 1.809 : 1.286;
            float w = j ? 1.31 : 1.82, l = j ? .685 : 1.318;
            V v{.677, 0, h + .828f - j * .273f};
            V b{w, k * l, h}, c{-w, k * l, h}, e{-v.x, 0, v.z};
            g.quad(v, b, c, e, j ? BRICK : ROOF);
            g.tri(v, b, V{b.x, -b.y, h}, ROOF);
            rod(v, b, .053, BRASS);
            rod(b, c, .047, BRICK);
            for (int i = 1; i < 22; i++)
                rod(ler(b, c, i / 22.f), ler(v, e, i / 22.f), .021, BRICK, 5);
        }
}
M wateraxis(float rot, V org, float s) {
    return rz(rot) * sca(s) * ry(.023 * sinf(T * 2.1 + org.y));
}
const float lotusSize = .277;
V bowMotion() {
    // Outrigger lowers the travelling lamp into the water as the prow advances.
    float u = sm(3.044f, 3.947f, sec);
    float angle = ler(.468f, -.883f, u);
    float length = .281f + .809f * sm(3.064f, 3.921f, sec);
    V q{3.197f + length * cosf(angle) + .867f * sm(3.191f, 4.151f, sec), -.596f * u,
        .982f + length * sinf(angle) - .136f * u};
    float rock = .023 * sinf(T * 2.1 + (-.291f + .318f * sinf(.86f * sec)));
    float contact = sm(3.713, 3.957, sec);
    q.z = ler(q.z, (.0042f + q.x * sinf(rock)) / cosf(rock), contact);
    return q;
}
M alignLamp() {
    float rock = .023 * sinf(T * 2.1 + (-.291f + .318f * sinf(.86f * sec)));
    return ry(-rock * sm(3.713, 3.957, sec));
}
void slide(V base, V end) {
    V dir = end - base;
    Hold slide(base, basis(dir));
    for (int i = 0; i < 6; i++) {
        float u = i / 6.f;
        float d = .052f - .005f * i;
        bezel(Z * (len(dir) * u), d, len(dir) * .181, i % 2 ? BRONZE : BRASS, .005, GOLD, 10);
        ring(Z * (len(dir) * u), d, .014, .021, DARKGOLD, 13, .004, GOLD);
    }
    ball(O, .066, BRONZE, 11);
    rod(-X * .082, X * .082, .033, BRASS, 7);
}
void ornament(float s) {
    // Teak lattice, twin coir garlands, scalloped fringe over the windows.
    for (int side : {-1, 1}) {
        for (int i = 0; i < 56; i++) {
            float u = (i + .5f) / 56.f;
            V e{5.357f * u - 2.762f, .809f * side,
                1.192f + .228f * sinf(PI * u) + .097f * cosf(3 * PI * u)};
            orb(e, V{.054, .037, .068}, (i % 4 < 2 ? GOLD : WALNUT), 8, 4);
            if (i % 2 == 0) {
                ball(e - Z * .061, .019, BRASS, 6);
            }
        }
        for (int i = 0; i < 7; i++) {
            V a{.541f * i - 1.785f, side * .764f, 1.183f + .171f * sinf(PI * i / 8)};
            for (int k = 0; k <= 14; k++) {
                float f = k / 15.f;
                V p = a + X * .537 * f - Z * (.108 * sinf(PI * f)) + Z * (.049 * cosf(PI * i / 8) * f);
                orb(p, V{.026f, .022f, .027f},
                    k == 7 || k % 7 == 0 ? RED
                    : k < 4 || k > 10    ? CREAM
                                         : ORANGE,
                    6, 3);
                if (!k)
                    for (int j = 0; j < 4; j++)
                        ball(p - Z * (.027 + j * .035), .021, j % 3 ? YELLOW : RED, 6);
            }
        }
        for (int i = 0; i < 4; i++) {
            float x = -1.494 + .541 * i;
            cyl(V{x, .66f * side, .479}, .014, .758, BRASS, 6);
        }
        for (int i = 0; i < 6; i++) {
            float x = -1.745 + .535 * i;
            for (int k = -2; k <= 2; k++) {
                V b{x + .085f * k, .671f * side, .494};
                ball(b, .013, GOLD, 6);
            }
        }
        for (int j : {-1, 1}) {
            V top{2.59f, j * .433f, .927};
            bezel(top - Z * .027, .039, .057, GOLD, .006, BRASS, 9);
        }
        for (int i = 0; i < 8; i++) {
            float x = 1.416 + .153 * i;
            V p{x, .523f * side, .496};
            rod(p, p + X * .111 + Z * .34, .014, BRASS, 5);
            rod(p + X * .111, p + Z * .34, .014, BRASS, 5);
            ball(p + X * .055 + Z * .17, .023, GOLD, 6);
        }
    }
    for (int j = -4; j <= 4; j++)
        slab(2.705, j * .111, .499, .029, .081, .192, WALNUT, .014, BRASS);
    for (int k = -2; k <= 2; k++) {
        Hold shield(V{2.727f, k * .201f, .619}, ry(PI * .5));
        star(O, .083, .054, 8, BRASS, GOLD);
        orb(Z * .009, V{.023, .023, .012}, TEAL, 8, 4);
    }
    // A small lamp set on the prow is the same geometry as the full-scale lotus.
    if (s > .8) {
        V lotusSeat = bowMotion();
        float u = sm(3.893f, 4.182f, sec);
        rod(V{3.209f, -.146f, .851f}, V{3.209f, .146f, .851f}, .074, WALNUT, 13);
        for (int sign : {-1, 1}) {
            V point{3.209f, .138f * sign, .851f};
            Hold winch(point, rx(-sign * PI / 2));
            gear(O, .114, 16, .041, sign * sm(3.044, 3.947, sec) * PI, BRASS, WALNUT, 7, .281, 1);
            bezel(Z * .04, .072, .031, BRONZE, .009, GOLD, 14);
            stud(Z * .073, .047, GOLD);
        }
        for (int sign : {-1, 1}) {
            V p{3.209, .141f * sign, .851f};
            V dir = norm((p - lotusSeat) * V{1, 1, 0});
            V dir2 = norm(cross(dir, Z));
            V e = lotusSeat + dir * .382f + dir2 * (.098f * sign) - Z * .025;
            V q = ler(e, p, u * .971);
            slide(p, q);
            V v = q - dir * .092;
            rod(q, v, .024, BRONZE, 7);
            rod(q - dir2 * .035, q + dir2 * .035, .043, BRASS, 10);
            ball(q + dir2 * .039 * sign, .028, RUBY, 7);
            ball(v, .026, BRASS, 7);
        }
        Hold stabilize(lotusSeat, alignLamp());
        float water = sm(3.807f, 4.32f, sec);
        if (water > 0) {
            for (int i = 0; i < 4; i++) {
                float a = water - i * .143f;
                if (a < 0)
                    continue;
                ring(-Z * .0031, .349 + .569 * a, .007f * (1 - a), .002, i % 2 ? TEAL : BRONZE, 96);
            }
        }
        bezel(-Z * .057, .329, .066, WALNUT, .026, GOLD, 52);
        for (int k = 0; k < 14; k++) {
            V p = pol(k * PI / 7, .317, -.021);
            ball(p, .015, BRASS, 8);
        }
        Hold wick(O, sca(lotusSize));
        madurai::lotus(O, sec - 101.f / 24);
    }
}
void fishing(V p, float scaleA, float az, int color) {
    Hold boat(p + Z * (.007f * sinf(T * 3 + p.x)), rz(az) * rx(.031 * sinf(sec * 2.68)) * sca(scaleA));
    for (int s : {-1, 1}) {
        V a = O, b = O;
        for (int i = 0; i < 33; i++) {
            float u = (i - 16) / 16.f;
            V n{u * .79f, s * .133f * (1 - u * u), .106f + .167f * powf(abs(u), 4)};
            V l = n * V{.794, .42, .0} - Z * .072;
            if (i) {
                g.quad(a, b, l, n, s > 0 ? WALNUT : WOOD);
                rod(a, n, .014, BRASS, 6);
            }
            a = n;
            b = l;
        }
        for (int i = 0; i < 3; i++) {
            vector<V> ripple;
            for (int j = 0; j < 26; j++) {
                float u = j / 25.f;
                ripple.push_back(
                    V{.601f - u * (2.23f + .18f * i),
                      s * (.113f + .351f * sqrtf(u) + .121f * u * i + .016f * sinf(34 * u + T * 3)),
                      .005});
            }
            tube(ripple, .006, i % 2 ? TEAL : PLATINUM, 4);
        }
    }
    for (int j = -4; j <= 4; j++)
        slab(.134 * j, 0, .079, .045, .232 * (1 - j * j * .0311), .026, WOOD);
    for (int j = 0; j < 3; j++)
        bezel(V{.16f + .122f * j, (j % 2 ? 1 : -1) * .032f, .071}, .059, .096, TAN, .008, WINE, 9);
    ball(V{.571, 0, .181}, .026, AMBER, 7);
    float w = sec * 3.23 + az;
    V seat{-.247, 0, .112};
    V neck = seat + X * (.043 * cosf(w)) + Z * .223;
    cone(seat - Z * .027, .081, .052, .084, CREAM, 9);
    turned(seat + Z * .023, neck, .051, .087, color, 9);
    orb(neck + Z * .061, V{.071, .061, .073}, BRONZE, 9, 5);
    cone(neck + Z * .094, .109, .014, .05, TAN, 11);
    float v = .224f * cosf(w);
    V o = seat + V{.138f + v, .198f, .111f};
    V end = seat + V{.112f + 1.58f * v, .351f, -.158f + .093f * sinf(w)};
    rod(end, ler(end, o, 1.491), .011, GOLD, 6);
    turned(end, ler(end, o, .423), .041, .018, WOOD, 7);
    for (int j : {-1, 1}) {
        V shoulder = neck + Y * .058 * j;
        V palm = ler(end, o, 1.173 - .149 * j);
        V elbow = ler(shoulder, palm, .538) + Y * .044 * j - Z * .052;
        rod(shoulder, elbow, .024, color, 6);
        rod(elbow, palm, .02, BRASS, 6);
        ball(palm, .024, GOLD, 8);
    }
}
void pier(V loc, int side, Rnd &r) {
    Hold section(loc, rz(side > 0 ? 0 : PI));
    for (int i = -6; i <= 6; i++) {
        float dy = i * .175f;
        colour(r(84, 149));
        slab(0, dy, .324, .843, .166, .037, WOOD, .011, BRONZE);
        for (int s : {-1, 1}) {
            ball(V{.352f * s, dy, .362f}, .014, BRASS, 6);
            if (i % 4 == -1 || i % 4 == 2) {
                V v{.392f * s, dy, -.177f};
                cyl(v, .058, .673, WALNUT, 8);
                ring(v + Z * .523, .067, .018, .081, BRONZE, 9, .007, BRASS);
                ball(v + Z * .679, .059, DARKGOLD, 7);
            }
        }
    }
    colour(0);
    for (int j = 0; j < 3; j++) {
        V p{.215f - .099f * j, .057f + .163f * j, .354f};
        cone(p, .066, .087, .106, TAN, 9);
        for (int i = 0; i < 3; i++)
            ring(p + Z * (.017 + .036 * i), .078 + .007 * i, .013, .011, WOOD, 9);
        for (int i = 0; i < 5; i++)
            ball(p + pol(i * 1.24, .051, .113), .033, i % 3 ? ORANGE : LEAF, 7);
    }
}
void watergrass(float x, float y, float size, Rnd &r) {
    V p{x, y, -.024};
    for (int i = 0; i < 11; i++) {
        V v = pol(r(.0, tau), r(.081, .236) * size, r(.167, .548) * size);
        V base = p + v * V{.52, .52, .0};
        V crossleaf = norm(cross(Z, v)) * (.033f * size);
        V mid = base + v * .474 + Z * .071 * size;
        V tip = base + v + X * .043 * size * sinf(T * 2.71 + x * 1.25 + i);
        g.quad(base, mid + crossleaf, tip, mid - crossleaf, i % 3 ? GREEN : GOLDLEAF);
    }
}

void vallam(V org, float rot, float s) {
    Hold u(org, wateraxis(rot, org, s));
    ornament(s);
    auto hull = [](float t, float j, float s) {
        float d = 2 * t - 1;
        return V{d * (3.009f + .077f * j),
                 .694f * s * powf(max(0.f, sinf(t * PI)), .461f) * (.846f + .038f * j),
                 -.156f + .084f * j + .61f * powf(fabsf(d), 5)};
    };
    for (int i = 0; i < 56; i++)
        for (int side : {1, -1}) {
            for (int k = 0; k < 6; k++) {
                V a = hull(i / 56.f, k, side), b = hull((i + 1) / 56.f, k, side);
                V c = hull((i + 1) / 56.f, k + 1, side), d = hull(i / 56.f, k + 1, side);
                g.quad(a, b, c, d, k % 2 ? WALNUT : EBON);
                if (k == 4 || k == 2 || k == 5)
                    rod(c, d, k == 5 ? .029 : .008, k == 5 ? BRASS : BRONZE, 5);
                if (k == 5)
                    g.quad(c, d, d - Y * d.y, c - Y * c.y, WOOD);
            }
        }
    for (int k : {-1, 1}) {
        V p{k * 3.32f, 0, .814};
        V b{k * 3.53f, 0, 1.133};
        if (k > 0 && s > .8) {
            rod(p - Z * .209, b - Z * .243, .051, WALNUT);
            bezel(b - Z * .26, .063, .039, BRONZE, .009, BRASS, 12);
            ball(b - Z * .204, .042, BRASS, 8);
        } else {
            rod(p - Z * .209, b, .054, WALNUT);
            orb(b, V{.079, .077, .11}, BRASS);
            finial(b + Z * .04, .054);
        }
        for (int i = 0; i < 8; i++) {
            float j = i / 7.f;
            V z = hull(.217 + j * .592, 6, k);
            rod(z, z + Z * 1.068, .033, BRONZE);
            bezel(z + Z * .881, .045, .084, GOLD, .006, BRASS, 8);
            ball(z + Z * 1.019, .037, AMBER, 7);
        }
    }
    slab(-.302, 0, .376, 3.452, 1.247, .936, WOOD, .044, BRASS);
    for (int i = 0; i < 6; i++) {
        for (int k : {-1, 1}) {
            float x = -1.745 + .535 * i;
            slab(x, .628 * k, .641, .416, .023, .474, i % 2 ? AMBER : GLASS);
            xzpanel(x, .651 * k, .601, .487, .566, .041, BRASS, .042);
            for (int j = -2; j <= 2; j++)
                slab(x + .085 * j, .662 * k, .674, .012, .012, .405, WALNUT);
            for (int j = 0; j < 3; j++)
                slab(x, .678 * k, 1.081 + .046 * j, .462, .029, .023, TAN);
        }
    }
    for (int s : {-1, 1})
        for (int i = 0; i < 6; i++) {
            V a{1.319f + .238f * i, .501f * s, .487};
            cyl(a, .022, .413, BRASS, 7);
            if (i)
                rod(a + Z * .369, a - X * .236 + Z * .369, .021, WOOD, 5);
        }
    slab(1.663, 0, .421, .364, 1.023, .324, WOOD, .035, GOLD);
    slab(1.663, 0, .738, .394, 1.065, .117, WINE, .038, BRASS);
    slab(2.469, 0, .443, .456, 1.094, .287, TAN, .032, BRASS);
    for (int j : {1, -1}) {
        V a{2.592f, .433f * j, .742};
        cyl(a, .021, .547, BRONZE, 7);
        ball(a + Z * .514, .069, LAMP);
    }
    // Bamboo shell over coir-tied wooden ribs
    auto weave = [](float u, float t) {
        float x = 5.36 * u - 2.763;
        float l = powf(sat(sinf(3.141592f * u)), .26f);
        float up = .228f * sinf(u * PI) + .097f * cosf(u * PI * 3);
        return V{x, .812f * cosf(t), 1.224f + up + (.086f + .602f * l) * sinf(t)};
    };
    for (int j = 0; j < 89; j++) {
        V a, b;
        for (int k = 0; k <= 28; k++) {
            float angle = PI * k / 28;
            V c = weave((j + 1) / 89.f, angle), d = weave(j / 89.f, angle);
            if (k) {
                g.quad(a, b, c, d, (j + k) % 5 ? TAN : CREAM);
                rod(a, d, (j % 11 == 0) ? .031 : .009, (j % 11 == 0) ? DARKGOLD : WOOD, 5);
                if (k % 4 == 0)
                    rod(c, d, .012, BRASS, 4);
            }
            a = d;
            b = c;
        }
        for (float h : {0.f, PI})
            rod(weave(j / 89.f, h), weave((j + 1) / 89.f, h), .037, WOOD, 6);
    }
    for (int k : {-1, 1})
        for (int j = 0; j < 5; j++) {
            vector<V> line;
            for (int i = 0; i < 53; i++) {
                float u = i / 52.f;
                float y =
                    .19f + 1.014f * sqrtf(u) + .091f * j * u + .039f * sinf(18 * u + j + T * 1.643f);
                line.push_back(
                    V{3.11f - u * (8.39f + j * .621f), k * y, .014f + .031f * sinf(u * 31.f + j + T)});
            }
            tube(line, .017 - .001 * j, j % 2 ? TEAL : PLATINUM, 5);
        }
}
void coast() {
    Rnd r{634}, garden{4416};
    slab(0, 0, -1.2, 160, 160, 1.199, RIVER);
    for (int k : {-1, 1}) {
        auto shore = [k](float x) {
            return k * (6.21 + 1.818 * sin(.293 * x + .514 * k) + .646 * cos(.477 * x));
        };
        auto ramp = [&](float x, float y) {
            return -.27f + .596f * sm(-.33, .721, (y - shore(x)) * k) + .137f * fb(x * 1.162, y * 1.211);
        };
        terrain(204, 24, -39, 39, k * 2.017, k * 23, ramp,
                [](float, float, float z) { return z > .334 ? LEAF : STONE; });
        V a;
        for (int i = -126; i <= 126; i++) {
            float x = i * .251;
            V b{x, float(shore(x)), .118};
            if (i > -126) {
                bar(a - Z * .13, b - Z * .13, .118, .276, BRONZE);
                bar(a, b, .112, .039, GOLD);
            }
            a = b;
        }
        for (int i = 0; i < 111; i++) {
            float x = r(-30, 29), y = shore(x) + k * r(.5, 6.321);
            float sh = k < 0 ? 1.f - .591f * sm(-2.8f, 3.f, x) : 1.f;
            if (i % 3 == 0)
                coconut(V{x, y, .203}, sh * r(2.486, 5.324), i * 37 + (k + 1) * 41, (fabs(x) < 12));
            else
                palm(V{x, y, .263}, sh * r(1.618, 4.419), r() < .49 ? GREEN : LEAF);
        }
        for (int i = 0; i < 467; i++) {
            float x = r(-32, 33), y = shore(x) + k * r(.633, 14.617);
            vegetation(V{x, y, .29}, r(.43, 2.17), r() < .5 ? LEAF : MOSS, i % 7 == 0);
        }
        for (int i = -8; i <= 8; i++) {
            float x = i * 3.71;
            tilehouse(V{x, float(shore(x) + k * r(1.767, 4.409)), .413}, r(.639, 1.124),
                      r(-.62, .58) + (k > 0 ? 0 : PI));
            V q{x, float(shore(x) - .551 * k), .21};
            if (abs(i) < 6)
                pier(q - Z * .21, k, garden);
            slab(q.x, q.y, .167, .871, 2.286, .166, WOOD, .033, BRASS);
            for (int j : {-1, 1}) {
                V p = q + X * .384 * j - Y * k * 1.03;
                cyl(p - Z * .31, .072, .547, BRONZE, 8);
                ball(p + Z * .258, .061, LAMP, 8);
            }
        }
        for (int i = 0; i < 371; i++) {
            float x = garden(-21, 24);
            float y = shore(x) + k * garden(-.239, .411);
            watergrass(x, y, garden(.33, 1.381), garden);
        }
        for (int i = 0; i < 182; i++) {
            float x = r(-16, 16);
            V b{x, float(shore(x) - r(.312, 1.04) * k), .013};
            cyl(b, r(.041, .167), .012, LEAF, 9);
            if (i % 4 == 0) {
                petals(b + Z * .014, .006, .109, 8, .69, .96, .027, ROSE, IVORY, GOLD, false);
                ball(b + Z * .039, .021, YELLOW, 7);
            }
        }
    }
}
void travel() {
    cut(1275, 1376);
    float t = sec, p = soft(frac);
    V hero{-2.621f + 1.382f * t, -.291f + .318f * sinf(.86f * t), .0};
    fr.haze = F{.106, .239, .268, .022};
    fr.sky = F{.216, .466, .698, .857};
    fr.tint = F{1, .631, .303, 1};
    fr.mix = F{.431, .743, .917, 1.32};
    fr.fx = F{.779, 1.213, 1.096, 1};
    float d = ler(22.883, 12.462, p);
    float bow = .046 + .07 * cosf(t * .73);
    M wood = wateraxis(bow, hero, 1);
    V lamp = hero + wood * bowMotion();
    V pivot = lamp + Z * (.497f * lotusSize) - Y * .00277;
    float u = sm(3.013f, 101.f / 24, t);
    float sight = 1.f - powf(1 - u, 2.838f);
    float a = ler(-46, 58, p), e = ler(84, 15, p);
    d = d * powf(5.718f * lotusSize / d, u);
    orbit(ler(hero + Z * .661, pivot, sight), d, ler(a, 36 + bow * 57.296, u), ler(e, 27, u), 42.081,
          ler(.149 - .066 * p, .056 * lotusSize, sight), ler(-.179, -.143 * lotusSize, sight),
          ler(-8 + 12 * p, -5, u));
    fr.point = F{lamp.x, lamp.y, lamp.z + .89f * lotusSize, ler(.33, .566, u)};
    fr.other.x = d * ler(.912, .868, u);
    sun(107 + 62 * p, 32 - 16 * p, 1.898 - .481 * u, .078);
    fr.mix.y += .056f * sm(3.747f, 4.208f, t);
    fr.haze.w += .015f * sm(3.886f, 4.208f, t);
    coast();
    vallam(hero, .046 + .07 * cosf(t * .73), 1);
    vallam(V{3.541f - 1.999f * t, 1.896f + .078f * t, 0}, PI - .16, .616);
    fishing(V{-7.64f + .146f * t, 1.275f, 0}, 1.163, .2, WINE);
    fishing(V{5.022f - .347f * t, -2.321f, 0}, 1.079, PI, TEAL);
    flock(V{3.746, 1.067, 2.326}, .961, t, -1.781, 8);
    titleCard(7, 1286, 1361, .262, .838, .947);
    motes(3096, 1.389);
}
} // namespace kerala
