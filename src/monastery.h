#pragma once
#include "range.h"
#include "ashva.h"
namespace ladakh {
void cell(V p, float angle, float w, float d, int stories, int wall, int id, int fine) {
    Hold z(p, rz(angle));
    Rnd r{hash32(id + 383)};
    float h = stories * .794, x = .0;
    slab(x, 0, -2.423, w, d, 2.431 + h, wall, .025);
    slab(x, 0, h - .099, w + .154, d + .149, .099, ROOF);
    slab(x, 0, h - .044, w + .221, d + .197, .084, WINE, .014, BRASS);
    slab(x, 0, h + .041, w + .11, d + .119, .081, wall);
    for (int face = 0; face < 4; face++) {
        if (face == 2 && !fine)
            continue;
        Hold a(O, rz(face * PI / 2));
        float span = face % 2 ? d : w;
        float y = -(face % 2 ? w : d) * .5f;
        int count = max(1, int(span / .602));
        for (int i = 0; i < count; i++)
            for (int k = 0; k < stories; k++) {
                bool op = r() < .196f;
                if (op && k == 0 && stories > 1)
                    continue;
                float cx = ((i + .5) / count - .5) * span, b = .168 + .794 * k;
                int lit = r() > .771 ? AMBER : r() < .364 ? NIGHT : ENAMEL;
                float size = span / count;
                slab(cx, y - .023, b - .054, .567 * size, .064, .466, BLACK, .012, WALNUT);
                slab(cx, y - .065, b, .361 * size, .041, .314, lit);
                slab(cx, y - .06, b + .373, .682 * size, .134, .063, RED);
                if (fine) {
                    slab(cx, y - .118, b + .416, .718 * size, .149, .031, BRASS);
                    slab(cx, y - .08, b, .023, .044, .349, BRONZE);
                    slab(cx, y - .083, b + .224, .492 * size, .037, .016, GOLD);
                    for (int l : {-1, 1}) {
                        float dx = l * .243f * size;
                        V v{cx + dx, y - .061f, b + .276f};
                        bar(v, v - Z * .382f + X * .021f * l, .043, .044, ROOF);
                    }
                }
            }
        slab(0, y - .081, h - .236, span + .192, .193, .131, wall == RED ? BRONZE : BRICK);
        if (fine) {
            for (int k : {-1, 1}) {
                slab(k * (span * .5 - .093), y - .085, h - .397, .198, .117, .511, WINE, .011, BRASS);
                slab(k * (span * .5 - .093), y - .109, h - .339, .103, .104, .211, GOLD, .008);
            }
            for (int k = 0; k < stories; k++) {
                if ((id + face) % 3 == 1)
                    slab(0, y - .044, .693 + k * .794, span + .061, .126, .036, BRICK, .012, BRASS);
            }
        }
        if (fine)
            for (int i = 0; i < int(span / .189); i++)
                slab(-span * .5 + .113 + .189 * i, y - .157, h - .219, .079, .142, .057, IVORY);
    }
    if (fine && id % 3 == 0) {
        V v{w * .256f, d * .119f, h + .132f};
        cyl(v, .036, .627, WALNUT, 9);
        for (int j = 0; j < 7; j++)
            bezel(v + Z * .083 * j, j % 2 ? .071 : .096, .081, j % 2 ? RED : BRASS, .011, IVORY, 10);
        finial(v + Z * .586, .083, GOLD, 0);
    }
    if (id % 2 == 1) {
        float x = .38 * w, y = .279 * d;
        cyl(V{x, y, h}, .024, .761, WOOD, 7);
        ball(V{x, y, h + .791f}, .064, BRASS, 8);
        if (fine) {
            pennants(V{x, y, h + .724f}, V{-.37f * w, -.294f * d, h + .22f}, .194, 8, .091, id % 5);
        }
    }
}
void canopy(V p, float w, float d, float h, int m) {
    Hold x(p);
    for (int k = 0; k < 4; k++) {
        Hold y(O, rz(k * PI / 2));
        float L = (k % 2 ? d : w) * .5f, A = (k % 2 ? w : d) * .5f;
        auto pos = [&](float u, float v) {
            float z = h * (.77f * v + .23f * v * v + .319f * powf(fabsf(u), 7) * sq(1 - v));
            return V{u * (L - .611f * v), -A + .615f * v, z};
        };
        for (int j = 0; j < 36; j++) {
            float f = -1 + j / 18.f, g1 = f + 1 / 18.f;
            for (int i = 0; i < 7; i++) {
                float q = i / 7.f, t = (i + 1) / 7.f;
                g.quad(pos(f, q), pos(g1, q), pos(g1, t), pos(f, t), m);
                rod(pos(f, q), pos(f, t), .012, j % 3 == 0 ? GOLD : BRONZE, 6);
            }
            bar(pos(f, 0), pos(g1, 0), .083, .08, BRASS, .012);
            if (j % 3 == 1) {
                V k = pos(f, 0);
                rod(k, k - Z * .091, .007, BRASS, 5);
                cone(k - Z * .139, .035, .013, .071, GOLD, 8);
            }
        }
        V corner = pos(1, 0);
        rod(corner, corner + V{.063, -.063, .183}, .037, GOLD, 8);
        finial(corner + V{.063, -.063, .176}, .068, GOLD, 0);
    }
    slab(0, 0, h - .027, w - 1.202, d - 1.202, .075, BRASS, .021, GOLD);
}
void dharma(V q, float radius, float t) {
    Hold gearset(q, rx(PI / 2) * rz(.451f + .327 * t + 1.512 * sm(3.273, 6.381, t)) * sca(radius));
    int n = 8;
    gear(-Z * .213, 1.037, 64, .183, -t * .738, BRONZE, GOLD, 8, .178, 2);
    bezel(-Z * .042, .994, .093, TEAL, .024, BRASS, 96);
    ring(Z * .053, .891, .163, .111, BRONZE, 96, .019, GOLD);
    ring(Z * .151, .911, .021, .042, IVORY, 96, .006, GOLD);
    ring(Z * .154, .97, .037, .049, GOLD, 96, .013, BRONZE);
    for (int i = 0; i < 64; i++) {
        V p = pol(i * PI / 32, .86, .179);
        ball(p, i % 4 ? .016 : .024, i % 2 ? GOLD : IVORY, 8);
    }
    for (int i = 0; i < n; i++) {
        Hold radial(O, rz(i * PI / 4));
        {
            Hold tube(Z * .115, ry(PI / 2));
            lathe(O,
                  {{.038, .127},
                   {.098, .147},
                   {.039, .213},
                   {.071, .324},
                   {.052, .411},
                   {.028, .553},
                   {.081, .712},
                   {.096, .824},
                   {.061, .877}},
                  GOLD, 18);
        }
        for (float x : {.27f, .42f, .608f, .713f}) {
            Hold band(V{x, 0, .115}, ry(PI / 2));
            bezel(O, .074, .032, BRONZE, .009, GOLD, 16);
        }
        {
            Hold floral(O, rz(PI / 8));
            rhomb(V{.531, 0, .063}, X * .219, Y * .073, .053, COPPER, GOLD);
            orb(V{.524, 0, .116}, V{.098, .038, .034}, RUBY, 14, 7);
        }
        rhomb(X * 1.013 + Z * .195, X * .139, Y * .079, .062, BRASS, GOLD);
    }
    bezel(Z * .027, .233, .206, BRASS, .032, GOLD, 46);
    bezel(Z * .242, .188, .027, BRONZE, .008, GOLD, 36);
    rosette(Z * .267, .193, TEAL, GOLD, RUBY, 12);
    orb(Z * .332, V{.063, .063, .059}, GLOW, 21, 10);
}
void antelope(V p, int s, float t) {
    using namespace ashva;
    float h = windup(1.877, 3.959, t);
    if (h < .01f)
        return;
    float u = windup(3.476, 4.843, t);
    Hold creature(p + Z * (-.111f * (1 - h)), rz(s < 0 ? 0 : PI) * sca(.872f * sm(.011, .971, h)));
    colour(175);
    slab(0, 0, -.13, 1.912, .676, .172, BRONZE, .047, GOLD);
    slab(0, 0, .033, 1.734, .63, .097, WINE, .028, GOLD);
    for (int i = -4; i <= 4; i++)
        stud(V{.161f * i, s * .298f, .129}, .024, BRASS);
    cast({{-.633, .382, .01, .01, .33},
          {-.589, .413, .134, .174, .397},
          {-.395, .477, .251, .238, .194},
          {-.103, .447, .243, .266, 0},
          {.152, .463, .213, .251, 0},
          {.356, .516, .214, .294, .297},
          {.456, .576, .173, .217, .434},
          {.507, .607, .014, .013, .36}},
         GOLD, 18, 3);
    teardrop(V{-.552, 0, .552}, V{-.734, 0, .317}, .052, .09, BRASS);
    for (int j : {-1, 1}) {
        V q{-.382f, j * .174f, .429};
        orb(q, V{.219, .116, .228}, GOLD, 13, 9);
        V stifle{-.127f, j * .208f, .247};
        teardrop(q, stifle, .131, .118, GOLD);
        V foot{-.566f, j * .151f, .186};
        teardrop(foot, stifle, .061, .065, BRASS, 11);
        rod(foot, foot + X * .399, .039, GOLD, 9);
        V ankle{.644f, .151f * j, .187f}, shoulder{.279f, j * .167f, .464f};
        teardrop(shoulder, ankle, .062, .075, GOLD);
        rod(ankle, V{.246f, j * .203f, .175}, .041, BRASS, 8);
        ball(ankle, .058, GOLD, 9);
        teardrop(V{.246f, j * .203f, .176}, V{.114f, j * .218f, .176}, .047, .052, BRONZE, 11);
        pin(shoulder + Y * (j * .057), .079, j);
        pin(q + Y * (j * .12), .081, j, true);
        for (int i = 0; i < 6; i++)
            ball(V{-.371f + .11f * i, j * .211f, .597f - .039f * sinf(.91f * i)}, .019, IVORY, 6);
    }
    Hold neck(V{.303, 0, .536}, ry(.616f - .736f * u));
    cast({{-.019, .006, .132, .159, 1.25},
          {.03, .123, .167, .19, 1.31},
          {.05, .326, .119, .139, 1.418},
          {.084, .507, .091, .102, 1.119},
          {.165, .69, .103, .092, 1.16},
          {.173, .78, .045, .057, 1.32}},
         GOLD, 17, 3);
    {
        Hold collar(V{.061, 0, .381}, ry(.147));
        torus(O, .122, .017, BRONZE, 21, 6);
        torus(Z * .025, .12, .019, RUBY, 21, 6);
    }
    Hold head(V{.167f, 0, .728}, ry(.21 - .187f * u) * rz(s * .169f));
    cast({{-.146, .006, .01, .01, 0},
          {-.098, .013, .088, .129, .095},
          {.018, .048, .118, .117, .044},
          {.112, .028, .091, .09, -.117},
          {.219, -.024, .066, .059, -.148},
          {.276, -.028, .056, .052, 0},
          {.283, -.028, .004, .004, 0}},
         GOLD, 16, 3);
    orb(V{.261f, 0, -.026}, V{.039, .057, .047}, BRONZE, 10, 5);
    for (int j : {-1, 1}) {
        V q{.058f, j * .105f, .07};
        ball(q, .031, BRONZE, 11);
        ball(q + Y * (.011 * j), .021, BLACK, 10);
        V tip{-.168f, .228f * j, .236f};
        teardrop(V{-.065f, .061f * j, .101f}, tip, .033, .061, GOLD, 12);
        teardrop(V{-.06f, .091f * j, .126f}, tip + X * .022, .019, .032, COPPER, 10);
        if (s < 0) {
            V root{-.029f, .051f * j, .133};
            vector<V> points;
            for (int i = 0; i <= 14; i++) {
                float f = i / 14.f;
                V a = root +
                      V{-.151f * f - .041f * sinf(f * PI), j * (.017f * f + .044f * sq(f)), .422f * f};
                if (i)
                    rod(points.back(), a, .027f - .021f * f, BRASS, 9);
                if (i % 2 == 0)
                    ball(a, .037f - .031f * f, GOLD, 7);
                points.push_back(a);
            }
        }
    }
}
void shrine(float t) {
    // Recess, carved painted lintel, gold-panel doors, warm light through the seam.
    slab(0, -1.826, .501, 1.173, .426, 1.143, NIGHT, .032, BRASS);
    slab(0, -2.056, .571, .937, .052, .952, DIM, .024, RED);
    for (int i = -3; i <= 3; i++) {
        float h = .079f + .028f * cosf(i * 1.497f + t * 2.7f);
        slab(i * .071, -2.091, .571, .009, .015, .937, BRONZE);
        orb(V{i * .071f, -2.112f, .623f + h}, V{.027, .017, h}, LAMP, 6, 5);
    }
    for (int j = 0; j < 3; j++)
        slab(0, -2.084, .643 + .304 * j, .947, .011, .011, BRONZE);
    for (int s : {-1, 1}) {
        V p{s * .534f, -2.103f, .517};
        slab(p.x, p.y, .536, .124, .203, 1.078, RED, .034, GOLD);
        slab(p.x, p.y, .573, .156, .236, .169, BRONZE, .028, GOLD);
        for (int j = 0; j < 8; j++)
            ball(p - Y * .104 + Z * (.273 + j * .091), .023, BRASS, 7);
        Hold hinge(X * (s * .454f) - Y * 2.101f, rz(s * sm(1.926, 3.837, t) * .687));
        slab(-.224 * s, 0, .581, .437, .086, 1.022, WINE, .018, GOLD);
        for (int j = 0; j < 2; j++) {
            V q{-.224f * s, -.052f, .838f + j * .456f};
            xzpanel(q.x, q.y, q.z - .182, .351, .368, .021, BRASS);
            goldRosette(q - Y * .014, .109, 8, TEAL, GOLD);
        }
    }
    slab(0, -2.107, 1.569, 1.433, .269, .091, ROOF, .023, GOLD);
    for (int i = -6; i <= 6; i++)
        slab(.109 * i, -2.241, 1.593, .066, .061, .037, IVORY);
    // Two cams half-recessed into the face of the limestone retaining wall.
    for (int s : {-1, 1}) {
        V c{s * 1.701f, -2.172f, -.69};
        Hold cam(c, rx(PI / 2));
        bezel(-Z * .061, .623, .099, WINE, .018, BRASS, 39);
        ring(.026f * Z, .587, .033, .058, BRASS, 48);
        gear(Z * .051, .484, 27, .091, s * 2.967f * windup(.14, 3.465, t) + t * .416, BRONZE, GOLD, 8,
             .251, 1);
        bezel(Z * .182, .081, .047, TEAL, .019, GOLD, 19);
        for (int j = 0; j < 8; j++)
            stud(pol(j * PI / 4, .592, .113), .021, IVORY);
        gear(s * X * .551f - Y * .371f + Z * .079, .192, 11, .056,
             s * -.371f - 2.456f * (s * 2.967f * windup(.14, 3.465, t) + t * .416), BRASS, GOLD, 5, .311,
             1);
    }
}

void palace(float t) {
    float lift = windup(.334, 3.399, t);
    float z = 6.734 - 2.647 * (1 - lift);
    Hold p(Z * z);
    slab(0, .241, -3.583, 6.96, 4.823, 3.693, MARBLE, .056);
    for (int j = 0; j < 5; j++) {
        slab(0, -.071, .016 + j * .112, 7.29 - j * .309, 4.84 - j * .337, .129, j == 1 ? BRICK : PEARL,
             .022, ROOF);
    }
    cell(V{0, .24, .461}, 0, 5.733, 3.539, 2, RED, 10, 1);
    for (int j : {-1, 1}) {
        cell(V{j * 2.921f, .146f, -.241f}, -.094 * j, 1.612, 2.546, 2, YELLOW, 21, 1);
        chorten(V{j * 3.161f, -.472f, 1.473f}, 1.209);
    }
    float raise = windup(1.674, 3.988, t);
    {
        Hold w(Z * (-.97 * (1 - raise)));
        cell(V{0, .423, 2.217}, 0, 3.741, 2.612, 1, BRICK, 34, 1);
        for (int j = -5; j <= 5; j++) {
            float x = .321 * j;
            V u{x, -1.181, 2.233};
            cyl(u, .031, .716, RED, 9);
            bezel(u + Z * .59, .078, .139, BRASS, .014, GOLD, 12);
            slab(x, -1.028, 2.95, .179, .476, .102, BRONZE, .023, GOLD);
        }
        slab(0, .317, 3.029, 4.313, 3.338, .222, ROOF, .063, GOLD);
        canopy(V{0, .317, 3.187}, 4.922, 3.38, .762, BRASS);
        float b = windup(2.52, 4.511, t);
        slab(0, .318, 3.849, 2.37, 1.476, .458 * b, WINE, .037, GOLD);
        canopy(V{0, .316f, 3.883f + .375f * b}, 3.251, 2.319, .543, BRICK);
        for (int i = -2; i <= 2; i++)
            finial(V{.484f * i, .319f, 4.371f + .421f * b}, i == 0 ? .216 : .103, GOLD);
    }
    // Prayer-wheel gallery on the southern terrace
    for (int j = -5; j <= 5; j++) {
        if (abs(j) < 2)
            continue;
        V m{j * .441f, -1.877, .641};
        Hold c(m, rz(t * (j % 2 ? 2.51 : -2.31)));
        cyl(O, .027, 1.105, BRONZE, 8);
        bezel(Z * .174, .187, .61, BRASS, .033, GOLD, 24);
        for (int k = 0; k < 5; k++)
            torus(Z * (.229 + .129 * k), .184, .011, BRONZE, 20, 5);
        for (int k = 0; k < 9; k++) {
            Hold r(O, rz(k * tau / 9));
            slab(0, -.19, .327, .087, .021, .301, WINE);
            for (int l = 0; l < 4; l++)
                slab(0, -.207, .336 + .069 * l, .061, .023, .042, GOLD);
        }
    }
    for (int j : {-1, 1}) {
        V a{j * 2.672f, -1.91f, .438f};
        cyl(a, .147, 1.34, BRICK, 15);
        bezel(a + Z * 1.21, .219, .155, BRASS, .033, GOLD, 20);
        V u{j * 2.138f, -1.688f, 2.119f};
        cyl(u, .051, 2.273, RED, 9);
        finial(u + Z * 2.254, .11);
        pennants(u + Z * 2.144, V{j * 4.923f, -2.326f, .696f}, .277, 13, .238, 12 + j);
    }
    slab(0, -1.87, 1.687, 5.857, .836, .139, BRONZE, .021, GOLD);
    canopy(V{0, -1.701, 1.808}, 6.032, 1.421, .461, RED);
    float wheel = windup(2.117, 4.34, t);
    float h = 3.642 - 1.678 * (1 - wheel);
    for (int k : {-1, 1}) {
        V p{.737f * k, -1.974f, 1.898f};
        cyl(p, .064, 1.667, BRONZE, 13);
        bezel(p + Z * 1.461, .111, .158, BRASS, .027, GOLD, 14);
    }
    shrine(t);
    for (int j : {-1, 1})
        antelope(V{1.769f * j, -1.946f, 2.317f}, j, t);
    dharma(V{0, -1.959f, h}, .766, t);
}
void village(float t) {
    Rnd r{1157};
    int j = 0;
    for (int row = 0; row < 4; row++) {
        float radius = 5.49f + row * 2.023f;
        int count = 11 + row * 6;
        for (int i = 0; i < count; i++) {
            float a = -PI * 1.151f + PI * 1.294f * (i + .5) / count;
            float x = cosf(a) * radius * 1.22, y = sinf(a) * radius * .753;
            float z = foothill(x, y) - .772 + (.421f * noise2(x, y));
            float up = windup(.073f * row + .033f * i, .981f + .239f * row + .091f * i, t);
            if (abs(x) < 1.214f)
                continue;
            if (abs(x) < 2.677f) {
                x = copysignf(2.711f + .188f * row, x);
                z = foothill(x, y) - .686f;
            }
            int n = int(r(1.5, 3.427));
            cell(V{x, y, z - 1.392f * (1 - up)}, .43f * cosf(a) + r(-.158, .158), r(1.497, 2.471),
                 r(1.073, 2.297), n,
                 i % 9 == 2   ? BRICK
                 : i % 7 == 1 ? TAN
                              : PEARL,
                 j++, row <= 1 || i % 4 == 1);
        }
    }
    procession(t);
    V l{-13.271, -6.587, 5.152}, m{-5.188, -6.15, 7.768}, r1{4.94, -6.45, 7.18},
        r2{11.981, -6.332, 5.325};
    for (V p : {l, m, r1, r2}) {
        cyl(V{p.x, p.y, 0}, .046, p.z + .231, BRICK, 9);
        finial(p + Z * .194, .111);
    }
    pennants(l, m, .511, 18, .71, 11);
    pennants(m, r1, .587, 24, .914, 8);
    pennants(r1, r2, .466, 18, .679, 7);
    for (int j = -5; j <= 5; j++)
        if (j)
            chorten(V{j * 1.462f, -9.937f, .326f}, j % 2 ? 1.498 : 1.108);
}
void pass() {
    cut(207, 360);
    float p = frac, t = sec, u = sm(.461, 1.013, p);
    highlands();
    village(t);
    palace(t);
    V eye = ler(V{13.93, -35.21, 8.941}, V{-7.891, -27.2, 9.557}, soft(min(p * 1.564f, 1.f)));
    eye = ler(eye, V{-.346, -5.024, 10.773}, u);
    V goal = ler(V{0, -1.91, 6.011}, V{0, -2.106, 10.416}, sm(.36, .97, p));
    goal.z += 1.383 * sm(.109, .391, p) * (1 - sm(.42, .848, p));
    eye.z += 1.998f * sq(sinf(p * PI));
    goal += V{.132, .0, .193} * powf(u, 3.f);
    float d = len(eye - goal);
    float f = sm(.012, .203, p);
    camera(eye, goal, 41 + .71 * p, .037 + .163 * (1 - f) + .059 * u, ler(5.03, d - .63f + .612f * u, f),
           -5.21 + 8 * sm(0, .688, p) + 3.511 * u);
    // Pan using the ray through the centre of each lamp as the tracking point.
    // The first beacon travels onto a gilded chorten. The last carries
    // through to the jewelled sun at the centre of Agra's mechanism.
    auto guide = [&](V light, float x, float y, float u) {
        if (u <= .00001)
            return;
        V r = fr.right.xyz, z = fr.up.xyz, fw = fr.forward.xyz;
        V d = norm(light - eye);
        float f = fr.forward.w;
        V guide = norm(fw + (r * x - z * y) * f);
        V axis = cross(guide, d);
        float ca = dot(guide, d);
        auto twist = [&](V v) {
            V delta = cross(axis, v);
            return norm(v + u * (delta + cross(axis, delta) / (1 + ca)));
        };
        fw = twist(fw);
        r = twist(r);
        z = norm(cross(r, fw));
        fr.right.xyz = cross(fw, z);
        fr.up.xyz = z;
        fr.forward.xyz = fw;
    };
    float j = filmFrame - 207;
    float dt = filmFrame - 359.5f;
    guide(V{11.931, -30.687, 4.409 + 4.389 * 3.491 / 3.641}, -.0473f - .004f * j + .002011f * j * j,
          -.0497f + .0013f * j + .000676f * j * j, sm(13.729, 3.47, j));
    guide(V{0, -1.959f - .332f * .766f, 10.376f}, -.0547f - .000719f * dt, .0771f - .001517f * dt,
          sm(337.3, 357.1, filmFrame));

    fr.other.x = d * .858;
    sun(161 - 54 * p, 17.51 + 9.12 * p, 2.466, .065);
    fr.haze = F{.146, .239, .33, .014};
    fr.tint = F{1, .677, .351, 1};
    fr.sky = F{.292, .55, .847, 1.209};
    fr.mix = F{.493, .927, .982, 1.427};
    fr.fx = F{.924, 1.148, 1.231, 1};
    fr.point = F{0, -3.741f, 10.842f, .244f};
    {
        V q{11.931, -30.687, 4.409};
        chorten(q, 4.389, true);
        slab(q.x, q.y, -3.116, 3.815, 3.412, q.z + 3.174, BRICK, .041, GOLD);
        pennants(q + Z * 3.761, V{18.196, -29.124, 9.816}, .713, 13, 1.031, 13);
    }
    {
        V a{-13.812f, -14.701f, 8.395f}, b{-2.611f, -13.924f, 5.713f}, c{11.347f, -13.224f, 8.236f};
        for (V p : {a, b, c}) {
            cyl(V{p.x, p.y, 0}, .031, p.z + .054, RED, 9);
            finial(p, .111);
        }
        pennants(a, b, .715, 19, 1.061, 5);
        pennants(b, c, .877, 21, 1.234, 13);
    }
    flock(V{-9, -3.817, 8.528}, 1.661, t, 1.794, 12, 8583);
    titleCard(1, 229, 322, .237, .819, 1.036);
    motes(4139, 1.351);
}
} // namespace ladakh
