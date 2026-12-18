#pragma once
#include "agra.h"
#include "tusker.h"
#include "hill.h"
void patang(V q, M frame, float w, float flutter, int c = RED, int back = TEAL, bool ornate = false) {
    Hold t(q, frame * sca(w));
    auto point = [&](float u, float v) {
        return V{u, v,
                 .137f * (1 - u * u) - .072f * v * v +
                     .034f * sinf(u * 5 + flutter) * cosf(v * 7 + flutter * .83f)};
    };
    for (int s : {-1, 1}) {
        int m = ornate ? 24 : 4;
        for (int j = 0; j < m; j++) {
            float a = j * 1.f / m, b = (j + 1) * 1.f / m;
            V u = point(a * s, 0), v = point(b * s, 0), k = point(a * s, 1 - a), l = point(b * s, 1 - b),
              c1 = point(a * s, a - 1), c2 = point(b * s, b - 1);
            g.quad(u, v, l, k, c);
            g.quad(u, v, c2, c1, j * 5 < m ? back : c);
            g.quad(k + Z * .009, l + Z * .009, ler(l, v, .18) + Z * .009, ler(k, u, .18) + Z * .009,
                   BRASS);
            g.quad(c1 + Z * .01, c2 + Z * .01, ler(c2, v, .09) + Z * .01, ler(c1, u, .09) + Z * .01,
                   IVORY);
            if (ornate) {
                rod(k, l, .008, GOLD, 5);
                rod(c1, c2, .007, GOLD, 5);
                rod(u + Z * .008, v + Z * .008, .009, BRONZE, 5);
                float y = .43 * (1 - a * a);
                rod(point(a * s, y) + Z * .014, point(b * s, .43 * (1 - b * b)) + Z * .014, .012, IVORY,
                    5);
            }
        }
        g.tri(point(0, -.792) + Z * .019, point(.386 * s, -1.162), point(0, -1.053), back);
    }
    if (ornate) {
        for (int j = -10; j < 10; j++)
            rod(point(0, j * .1) + Z * .008, point(0, (j + 1) * .1) + Z * .008, .011, GOLD, 5);
        V a = point(0, 0) + Z * .039;
        bezel(a, .315, .013, BRONZE, .004, GOLD, 48);
        ring(a + Z * .015, .296, .025, .007, GOLD, 48);
        petals(a + Z * .022, .018, .279, 12, 0, .88, .034, IVORY, GOLD, RUBY, false);
        ball(a + Z * .055, .049, GOLD, 9);
    }
    vector<V> line;
    for (int k = 0; k <= 20; k++) {
        float a = k * .05;
        line.push_back(point(.276 * a * sinf(flutter + 6 * a), -1 - 1.56 * a) -
                       Z * (.36 * a + (.258 * a * sinf(flutter * .81f + a * 11))));
    }
    tube(line, ornate ? .006 : .013, IVORY, 4);
    for (int j = 2; j < 21; j += 3) {
        Hold knot(line[j], rz(.37 * sinf(j + flutter * .76f)) * ry(.624 * sinf(j + flutter)));
        for (int s : {-1, 1})
            g.tri(O, V{.122f * s, .061, .018}, V{.128f * s, -.077, .039}, j % 2 ? GOLD : c);
    }
}
void crossKite(float f) {
    if (f < 587 || f > 674)
        return;
    float p = (f - 614) / 24.f;
    float proximity = .396f + .604f * sm(.389f, 1.157f, p);
    float d = ler(8.39, 10.34, sm(.0, 1.82, p)) * proximity;
    float x = -.712f * sm(.079, -1.052, p) + .694f * sm(-.06, 2.1, p);
    float y = .131 * sm(-.06, -.87, p) + .071 * sinf(4 * p);
    float size = .075f + 1.09f * exp(-sq(p / .123f)) + .092f * exp(-sq(p / .351f));
    float k = pulse(-.78, -.348, .559, 1.214, p);
    fr.eye.w = ler(fr.eye.w, d * (1 - .054f * size), k);
    fr.right.w = ler(fr.right.w, .058 * proximity, k);
    V u = fr.right.xyz, v = fr.up.xyz, n = fr.forward.xyz;
    float field = d * fr.forward.w;
    V q = fr.eye.xyz + d * n + field * (x * u + y * v);
    Hold silk;
    g.tone |= 65536;
    patang(q, M{u, v, -n} * rz(p * .996 + .38) * ry(.23 * cosf(p * 3.91)), size * field, T * 3.18, RED,
           TEAL, true);
}
void jaali(float x, float y, float z, float w, float h, int light, int pattern) {
    Hold hld(V{x, y, z});
    slab(0, .009, 0, w, .024, h, light);
    xzpanel(0, -.009, 0, w, h, .016, IVORY, .026);
    if (pattern) {
        for (int i = -3; i <= 3; i++)
            for (int j : {-1, 1}) {
                float a = i * .22;
                V v{max(-.5f, a - .49f) * w, -.016f, h * (.5f + j * max(-.49f, -.5f - a))},
                    b{min(.5f, a + .49f) * w, -.016f, h * (.5f + j * min(.49f, .5f - a))};
                strip(v, b, .009, DARKGOLD);
            }
    } else {
        for (int i = -1; i <= 1; i++)
            slab(i * .216 * w, -.021, 0, .011, .019, h, BRONZE);
        slab(0, -.022, h * .42, w, .02, .013, IVORY);
    }
}
void rajCanopy(V pos, float w, float h, int m, int rings = 12) {
    Hold t(pos, scale(w, w, h));
    int count = rings;
    auto pt = [&](float x, float y) {
        float k = .91f * (1 - y) * (1 - y) + .301f * (1 - y) + .11f + .043f * cosf(7 * x * PI);
        return V{x * .5f * k, -.5f * k * (1 - .67f * x * x), 1 - (1 - y) * (1 - y)};
    };
    for (int j = 0; j < count; j++) {
        float x = -1 + 2.f * j / count, X1 = x + 2.f / count;
        V a = pt(x, 0), b = pt(X1, 0);
        for (int i = 1; i <= 6; i++) {
            float y = i / 6.f;
            V c = pt(X1, y), d = pt(x, y);
            g.quad(a, b, c, d, j % 4 ? m : ROSE);
            if (j % 3 == 0)
                rod(a, d, .013, CREAM, 4);
            if (i == 1)
                rod(a, b, .041, IVORY, 5);
            a = d;
            b = c;
        }
    }
}
void jharokha(int i, int j, float t) {
    float c = windup(.42 + j * .491f + .104f * abs(i), 1.69 + j * .501 + .094 * abs(i), t);
    int pink = (i + j) % 4 ? BRICK : ROSE;
    Hold front(-Y * (.038 + .172 * c), rx((c - 1) * .411));
    // Carved sill, pierced opening, three pairs of shutters
    slab(0, .082, 0, .638, .547, .121, BRICK, .018, CREAM);
    slab(0, .046, .102, .67, .614, .068, ROSE, .013, IVORY);
    for (int s : {-1, 1}) {
        Hold side(V{.227f * s, .078f, .17f}, rz(s * 1.09));
        slab(0, .036, .006, .381, .17, .636, BRICK);
        jaali(0, -.052, .066, .197, .361, (i + j) % 4 ? GLASS : DIM, 0);
        xzpanel(0, -.07, .035, .252, .422, .017, CREAM);
        slab(0, -.041, .512, .258, .053, .046, IVORY);
    }
    slab(0, -.083, .153, .436, .19, .616, BRICK);
    slab(0, -.111, .165, .474, .17, .08, ROSE, .012, IVORY);
    for (int k = -1; k <= 1; k++) {
        float x = k * .139;
        Hold q(V{x, -.198, .236});
        int col = hash32(765 * i + 212 * j + 71 * k + 121) % 11;
        jaali(0, 0, 0, .133, .266, col < 3 ? AMBER : col < 7 ? DIM : GLASS, j < 3);
        {
            Hold pane(Z * .252);
            iwan(.138, .144, .09, .121, .021, BRICK, IVORY, col % 2 ? NIGHT : DIM, 5);
        }
        // projecting shutter on side of each window
        if (k) {
            Hold s(X * (k * .061f) - Y * .022, rz(-k * (.17f + c * 1.21)));
            slab(k * .026, 0, 0, .053, .012, .267, TEAL);
            for (int l = 0; l < 5; l++)
                slab(k * .026, -.008, .034 + .045 * l, .056, .014, .007, BRASS);
        }
    }
    xzpanel(0, -.183, .21, .435, .458, .021, CREAM, .049);
    slab(0, -.069, .626, .544, .437, .051, ROSE, .009, IVORY);
    for (int s : {-1, 1}) {
        V a{.215f * s, -.179, .151};
        cyl(a, .023, .53, IVORY, 8);
        bezel(a + Z * .393, .035, .074, GOLD, .007, BRASS, 8);
    }
    for (int k = -3; k <= 3; k++)
        slab(.083 * k, -.223, .711, .032, .077, .114, IVORY);
    {
        Hold h(V{0, -.015, .727}, rx((1 - c) * 1.266));
        rajCanopy(O, .63, .304, pink);
        finial(Z * .981 * .304, .037);
    }
    for (int k = -2; k <= 2; k++) {
        V a{.107f * k, -.242f, .083};
        ball(a, .022, IVORY, 6);
    }
}
void bazaar(float x, float y, float z, int n, float w, float h, int seed) {
    Rnd r{unsigned(seed)};
    Hold hld(V{x, y, z});
    for (int i = 0; i < n; i++) {
        float a = (i - (n - 1) * .5f) * w;
        colour(r(89, 171));
        slab(a, .755, 0, w, 1.146, h, BRICK);
        float ht = .716;
        {
            Hold j(V{a, -.027, 0});
            iwan(w, ht, w * .78, ht * .916, .231, BRICK, CREAM, NIGHT, 7);
        }
        slab(a, .167, 0, w * .63, .039, .39, i % 2 ? DIM : WALNUT);
        for (int j = -1; j <= 1; j++) {
            jaali(a + j * w * .283, .137, ht + .157, w * .196, h * .326, i % 3 ? NIGHT : AMBER, 0);
            xzpanel(a + j * w * .283, .112, ht + .142, w * .221, h * .35, .017, CREAM);
        }
        slab(a, .012, ht, w, .467, .102, ROSE, .014, IVORY);
        slab(a, .517, h, w, 1.732, .081, CREAM, .014, GOLD);
        for (int j = -3; j <= 3; j++)
            slab(a + .14 * j * w, -.214, h + .069, w * .097, .14, .137, BRICK);
        if (i % 4 == 0)
            kiosk(V{a, .19f, h + .083f}, .271, ROSE, BRICK, 8, 0);
        if (i % 5 != 1) {
            Hold s(V{a, -.072f, .574f}, rx(.331f));
            for (int j = -3; j <= 3; j++)
                slab(a * 0 + j * w * .126, -.241, 0, w * .123, .48, .027,
                     j % 2   ? TAN
                     : i % 2 ? TEAL
                             : WINE);
            for (int k : {-1, 1})
                rod(V{k * w * .414f, -.483f, .004}, V{k * w * .414f, -.606f, -.404}, .013, BRASS, 5);
        }
        slab(a, -.264, 0, w * .82, .319, .179, WOOD);
        for (int j = -2; j <= 2; j++)
            orb(V{a + j * w * .156f, -.31f, .195f}, V{w * .079f, .068, .052}, r() < .5 ? ORANGE : LEAF,
                6, 4);
    }
}
void pinkPalace(float t) {
    for (int i = -8; i <= 8; i++) {
        float p = abs(i);
        int levels = 5 - (p >= 4) - (p >= 6) - (p >= 7);
        float x = .706 * i;
        float y = .0126 * i * i + (p >= 7 ? .162 : 0) + (i % 2 ? .143 : 0);
        float h = levels * 1.022f;
        float lift = windup(.13f + .132 * p, 3.044f + .17 * p, t);
        Hold a(V{x, y, .55f - h * (1 - lift)},
               rz(.033 * i) * scale(1, 1, 1.f + .019f * (i % 2 == 0) + .052f * (i == 0)));
        slab(0, .575, 0, .756, .973, h, BRICK);
        for (int j = 0; j < levels; j++) {
            Hold b(Z * (j * 1.022f));
            slab(0, .063, .034, .72, .11, .976, BRICK);
            xzpanel(0, -.011, .018, .665, .943, .022, IVORY, .044);
            slab(0, .022, .91, .762, .288, .105, ROSE, .018, CREAM);
            if ((i % 2 == 0 && j > 0) || j == 0 || abs(i) > 5)
                jharokha(i, j, t);
            else {
                for (int s : {-1, 1}) {
                    float x = s * .151;
                    Hold q(V{x, -.091, .036});
                    jaali(0, 0, .081, .235, .377, (i + j) % 2 ? TEAL : DIM, 1);
                    {
                        Hold u(Z * .445);
                        iwan(.297, .304, .215, .236, .064, BRICK, IVORY, GLASS, 9);
                    }
                    xzpanel(0, -.029, .045, .271, .735, .021, IVORY);
                    slab(0, 0, .778, .294, .336, .053, CREAM);
                    for (int l = -1; l <= 1; l++)
                        cone(V{l * .082f, -.134f, .831f}, .036, .01, .096, ROSE, 6, false);
                }
            }
        }
        slab(0, .422, h - .053, .764, 1.412, .087, BRICK, .016, CREAM);
        for (int k = -3; k <= 3; k++)
            cone(V{.095f * k, -.223f, h + .032f}, .042, .014, .114, IVORY, 5, false);
        if (p < 4 || p >= 7 || p == 5) {
            float r = i == 0 ? .329 : p == 7 ? .33 : i % 2 ? .147 : .246;
            V q{0, .105f, h + .03f};
            bezel(q, r, .169, BRICK, .019, IVORY, 16);
            onion(q + Z * .141, r, r * 1.329, BRICK, 24, 8, 0, 0, 3);
            finial(q + Z * (.141f + r * 1.265), r * .31);
        }
    }
    slab(0, .24, 0, 12.418, 1.28, .634, BRICK);
    for (int i = -8; i <= 8; i++) {
        Hold v(V{.707f * i, -.428f, .046f});
        iwan(.706, .488, .464, .442, .088, BRICK, CREAM, i % 3 ? WALNUT : AMBER, 8);
        for (int k = -2; k <= 2; k++)
            slab(.082 * k, .046, .014, .022, .027, .341, TEAL);
    }
    for (int j = 0; j < 6; j++)
        slab(0, -.47 - .087 * j, .059, 12.71, .293, .048 * (6 - j), ROSE, .016, IVORY);
    for (int s : {-1, 1}) {
        bazaar(s * 10.28, 0, 0, 9, .915, 1.804, 172 + s);
        for (int i = 0; i < 3; i++) {
            Hold h(V{s * (5.87f + 1.656f * i), 1.57f, 0});
            slab(0, .48, 0, 1.706, 2.244, 2.371, ROSE);
            kiosk(Z * 2.36, .446, BRICK, BRICK, 8);
        }
    }
}
void festoon(V a, V b, float amp, int seed) {
    V v = a;
    Rnd r{unsigned(seed)};
    for (int i = 1; i <= 32; i++) {
        float x = i / 32.f;
        V u = ler(a, b, x) - Z * amp * 4 * x * (1 - x);
        rod(v, u, .006, BRASS, 4);
        V q = ler(v, u, .5);
        if (i % 4 == 0)
            ball(q - Z * .042, .034, LAMP, 8);
        else
            g.tri(v, u, q - Z * r(.14, .25) + Y * .083f * sinf(5 * T + i),
                  i % 3 == 0 ? ORANGE : (i % 2 ? CREAM : TEAL));
        v = u;
    }
}
void jaipurCity(float t) {
    Rnd r{215719};
    slab(0, 0, -.996, 120, 120, 1.03, SAND);
    for (int i = -36; i < 37; i++)
        for (int j = 0; j < 9; j++) {
            slab((i + (j % 2) * .5) * .592, -.48 - .53 * j, .034, .582, .521, .024,
                 (i * 17 + j) % 7 == 0 ? TAN : CHALK, .004);
        }
    for (int i = -13; i <= 13; i++) {
        gear(V{i * .982f, .366f, .059}, .49, 26, .093, i % 2 ? -T * .54 : T * .54, BRONZE, GOLD, 7, .35,
             1);
    }
    for (int j : {-1, 1}) {
        slab(0, -2.64 + j * .387, .063, 54, .091, .02, BRASS, .008, GOLD);
        slab(0, -2.64 + j * .318, .063, 54, .024, .02, BRONZE);
        for (int k = -18; k <= 18; k++)
            stud(V{k * .743f, -2.64f + j * .387f, .089f}, .024, GOLD);
    }
    {
        Hold h(V{0, -5.694f, .048f}, rz(PI));
        bazaar(0, 0, 0, 32, .91, 1.367, 539);
    }
    for (int i = -3; i <= 3; i++) {
        V a{i * 3.841f + .045f, -4.88f, .11};
        cyl(a, .061, 1.972, BRONZE, 10);
        cyl(a, .111, .216, BRASS, 8);
        for (int j : {1, -1}) {
            rod(a + Z * 1.68, a + Z * 1.89 + X * j * .239, .028, GOLD, 6);
            bezel(a + Z * 1.891 + X * j * .239, .103, .126, LAMP, .027, IVORY, 8);
            cone(a + Z * 2.01 + X * j * .239, .147, .026, .094, BRONZE, 9);
        }
        if (i < 3)
            festoon(a + Z * 1.732, a + Z * 1.732 + X * 3.841, .411, i + 5);
    }
    for (int i = 0; i < 12; i++) {
        V a{-10.8f + 1.85f * i + r(-.37, .37), r(-1.897, -1.231), .078};
        Hold v(a, rz(r(-.4, .41) + PI * r.pick(2)));
        for (int j : {-1, 1}) {
            Hold h(V{.061f, .146f * j, .117f}, rx(PI * .5) * rz(.167 * T));
            ring(O, .105, .024, .024, BRASS, 12);
            for (int k = 0; k < 5; k++)
                strip(O, pol(tau * k / 5, .104), .012, BRONZE);
        }
        slab(0, 0, .166, .456, .288, .076, WOOD);
        for (int k = -1; k <= 1; k++)
            ball(V{k * .13f, 0, .241f}, .066, r.pick(2) ? ORANGE : GREEN, 7);
        for (int j : {-1, 1})
            rod(V{0, .096f * j, .158}, V{.526f, .127f * j, .219}, .012, BRONZE, 6);
    }
    for (int i = -19; i <= 19; i++)
        for (int j = -18; j <= 22; j++) {
            if ((j >= -7 && j <= 1) || i % 8 == 0 || j % 6 == 0)
                continue;
            V a{i * 1.182f, .914f * j, 0};
            if (r() < .17) {
                vegetation(a, r(1.05, 2.37), MOSS, r() < .18);
                continue;
            }
            float h = r(.44, 2.038);
            urbanBlock(a, 1.096, .903, h, r() < .61 ? 3 : 4, r, j < 8 ? 1 : 0);
            if (r() < .132)
                kiosk(a + Z * h, .236, ROSE, BRICK, 6, 0);
            if (r() < .24)
                cyl(a + Z * h, .16, .28, OXIDE, 10);
        }
    for (int i = -1; i <= 1; i++) {
        Hold ele(V{2.4f * i - 1.6f + .52f * t, -3.084f + .147f * i, .085f}, sca(.697));
        caparison(i * 1.631 + 3.35 * t, i == 0 ? WINE : i == 1 ? TEAL : BRICK);
    }
    aravalli();
    for (int i = 0; i < 31; i++) {
        V q{r(-18, 18), r(3, 19), r(4.33, 9.398)};
        float z = r(0, 6) + t;
        q += V{.579f * sinf(z), .493f * sinf(z * .447f), .303f * cosf(z * 1.453f)};
        patang(q, rx(1.14) * ry(.58 * cosf(z)) * rz(.44 * sinf(.863 * z)), r(.127, .494), 2 * z,
               i % 2 ? ORANGE : TEAL, IVORY);
        rod(q, q - Z * 3.84 + X * 1.08, .003, IVORY, 4);
    }
}
void jaipur() {
    cut(614, 766);
    float p = soft(frac), t = sec;
    fr.haze = F{.209, .266, .329, .024};
    fr.tint = F{1, .702, .386, 1};
    fr.sky = F{.282, .523, .756, .931};
    fr.fx = F{.747, 1.071, .86, 1};
    fr.mix = F{.374, .743, .946, 1.448};
    float d = ler(12.61f, 27.668f, sm(.103, .682, p));
    orbit(V{ler(.591f, -.18f, p), ler(-2.764f, -.414f, sm(.027, .529, p)),
            ler(.816f, 3.128f, sm(.11, .65, p))},
          d, ler(43, -13, p), ler(27, 8.5, sm(.03, .874, p)), 44.51, .119 + .107 * p, -.41,
          -11 + 14 * p);
    fr.other.x = d * .79;
    sun(335 - 8 * p, 26, 1.574, .074);
    pinkPalace(t);
    jaipurCity(t);
    titleCard(3, 689, 765, .5, .863, 1.01);
    motes(3672, 1.47);
}
