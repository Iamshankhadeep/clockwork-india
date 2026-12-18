#pragma once
#include "scenes.h"
namespace jacket {
void tapestry(V p, float r, int version) {
    Hold comp(p, rx(PI / 2) * sca(r / 3.65));
    bezel(-Z * .301, 3.708, .207, ENAMEL, .064, BRONZE, 228);
    ring(-Z * .113, 3.69, .137, .449, BRONZE, 248, .027, BRASS);
    torus(Z * .327, 3.757, .034, GOLD, 236, 7);
    for (int j = 0; j < 5; j++) {
        float R = 3.824 + j * .108;
        ring(-Z * .119, R, .096, .223, j % 2 ? DARKGOLD : ENAMEL, 240, .023, GOLD);
    }
    marks(Z * .112, 4.313, 452, .017, .041, BRASS, .32, 0, 14);
    for (int j = 0; j < 24; j++) {
        Hold a(O, rz(PI * j / 12));
        rhomb(V{4.02, 0, .141}, X * .344, Y * .151, .129, GOLD, BRONZE);
        rhomb(V{4.025, 0, .27}, X * .228, Y * .096, .137, JADE, GOLD);
        ball(V{4.03, 0, .377}, .044, LAMP, 8);
        for (int s : {-1, 1})
            for (int k = 0; k < 6; k++)
                stud(pol((k + 1) * .017 * s, 4.096, .135), .031, BRASS);
    }
    for (int j = 0; j < 24; j++) {
        V a = pol(j * tau / 24, 4.567, -.31);
        gear(a, .599, 24, .293, T * (j % 2 ? 1 : -1) * .037, BRONZE, GOLD, 6, .277, 2);
    }
    if (version == 2) {
        {
            Hold base(Z * .0, rz(.08));
            mayura::iris(0, 0, 1, -1);
        }
    } else {
        for (int i = 0; i < 24; i++) {
            Hold leaf(O, rz(i * PI / 12));
            mayura::plumage(i, 0);
        }
        float w = version == 1 ? 2.159 : 2.22;
        ring(Z * .207, w, .108, .133, BRASS, 164, .021, GOLD);
        ring(Z * .206, w - .108, .061, .141, BRONZE, 164, .019, GOLD);
        torus(Z * .361, w - .049, .014, AMBER, 192, 6);
        for (int j = 0; j < 72; j++)
            ball(pol(j * PI / 36, w + .086, .338), .022, j % 3 ? BRASS : IVORY, 7);
        bezel(Z * .091, w - .127, .213, ENAMEL, .043, BRONZE, 160);
        if (version == 1) {
            Hold geo(Z * .316, sca(.111));
            atlas::mountains();
            atlas::railThread(10.72, 4);
        } else {
            mayura::chakra(Z * .281, 1.501, .152, true, AMBER);
        }
    }
}
void locomotive(float y, float z, float size, float a) {
    Hold deck(V{float(Wpx > Hpx ? -9.983 : .777), y, z}, rz(a) * sca(size));
    auto start = g.vv.size();
    ghats::viaduct();
    if (Wpx > Hpx) {
        for (size_t i = start; i < g.vv.size(); i++) {
            auto &t = g.vv[i];
            if (t.x > -2.321)
                t.x = -2.321f + (t.x + 2.321f) * .171f;
        }
    }
    V q = g.pos(V{1.837f + 1.256f, 0, 2.298f});
    fr.ctl.y = 1.5 + size;
    fr.ctl.z = PI + a;
    fr.other.y = q.x;
    fr.other.z = q.y;
    fr.other.w = q.z;
    for (int j = 0; j < 4; j++) {
        Hold car(V{1.837f - 4.078f * j, 0, .021});
        if (!j)
            rail::loco(3.46, 1);
        else
            rail::wagon(3.46, 1, j);
    }
}
void forecourt() {
    const float z = .8545;
    Rnd r{2012};
    for (int i = -9; i <= 9; i++)
        for (int j = 0; j < 4; j++) {
            float x = i * .463f, y = -3.311f - j * .471f;
            colour(r(109, 134));
            slab(x, y, z, .459f, .467f, .006f, MARBLE);
        }
    colour(0);
    for (int s : {-1, 1}) {
        float x = s * .939f;
        slab(x, -4.076, z + .006, .032, 1.761, .004, DARKGOLD);
        slab(x + s * .052, -4.076, z + .006, .016, 1.761, .004, TEAL);
        slab(x + s * .946, -4.361, z + .006, 1.816, .012, .004, BRASS);
        // Low pots of marigolds line the outer ledge.
        for (int k = 0; k < 12; k++) {
            V p{(1.317f + .218f * k) * s, -4.68f, z + .011f};
            bezel(p, .078, .056, BRONZE, .009, GOLD, 10);
            cone(p + Z * .054, .082, .119, .086, TEAL, 12);
            cyl(p + Z * .127, .123, .027, BRASS, 14);
            gulab(p + Z * .14, r(.097, .151), 23, k % 3 == 1 ? ROSE : ORANGE, k + 55 + 12 * s);
            colour(0);
        }
        for (int k = 0; k < 3; k++) {
            float x = s * (1.217f + .572 * k + .203f * s), y = -3.989f + .271f * cosf(9.613f * k + s);
            seafront::walker(V{x, y, .868}, r(.216, .254), s > 0 ? 2.996f : .51f, k + 11 + 5 * s,
                             k + .431f, .77);
            if (k == 2 && s > 0)
                seafront::walker(V{x + .128f, y - .032f, .868f}, .169, 2.83, 6, 1.317, .736);
        }
        for (int i = 0; i < 3; i++) {
            V p{3.977f * s, -2.677f + i * .521f, z + .003f};
            seafront::walker(p, r(.19, .256), 1.087f * s, i + 19 + 4 * s, i * 4.353f, .69);
        }
        for (int i = 0; i < 7; i++) {
            V p{1.129f * s, -5.009f - .127f * i, .871f - .081f * i};
            ball(p + Z * .028, .023, i % 2 == 0 ? AMBER : BRASS, 8);
        }
    }
    for (int i = 0; i < 4; i++) {
        Hold motif(V{0.f, -3.344f - i * .441f, z + .008f}, rz(i * .147f));
        for (int k = 0; k < 8; k++) {
            Hold star(O, rz(k * PI / 4));
            rhomb(X * .126, X * .097, Y * .041, .004, TEAL);
            rhomb(X * .101 + Z * .004, X * .061, Y * .019, .003, BRASS);
        }
        cyl(O, .031, .012, RUBY, 12);
    }
}

void platforms() {
    gear(-Z * .184, 7.571, 148, .312, .732, BRONZE, GOLD, 15, .59, 2);
    bezel(-Z * .083, 7.139, .354, ENAMEL, .071, GOLD, 196);
    for (int j = 0; j < 5; j++) {
        ring(Z * .286, 6.692 + .103 * j, .098, .096, j % 2 ? BRASS : BRONZE, 184, .026, GOLD);
    }
    marks(Z * .386, 6.967, 271, .027, .036, IVORY, .218, .074, 7);
    for (int i = 0; i < 72; i++) {
        V p = pol(i * tau / 72, 6.814, .382);
        ball(p, .041, i % 3 ? GOLD : AMBER, 8);
    }
    bevelRect(Z * .263, 9.721, 9.722, .393, .472, MARBLE);
    bevelRect(Z * .635, 9.834, 9.829, .112, .517, GOLDLEAF);
    bevelRect(Z * .721, 9.978, 9.971, .133, .543, IVORY);
    for (int j = 0; j < 4; j++) {
        Hold a(O, rz(j * PI / 2));
        for (int k = -11; k <= 11; k++) {
            float x = k * .351;
            slab(x, -4.911, .299, .162, .148, .311, CREAM);
            slab(x, -4.981, .371, .083, .026, .147, AMBER);
        }
    }
    for (int k = 0; k < 9; k++)
        slab(0, -5.043 - k * .127, .084, 2.354, .213, .771 - .081 * k, MARBLE, .017, GOLD);
    for (int i : {-1, 1})
        for (int j : {-1, 1})
            minaret(i * 4.074, j * 4.074, 8.95);
    mamTaj(.846, 8.63);
    forecourt();
}
void faceplate(V p, float s) {
    Hold pose(p, rx(rad(76.421)) * sca(s));
    for (int k : {1, -1}) {
        V u{5.732f * k, .033, 0};
        gear(u, .952, 36, .269, k * .07, BRONZE, GOLD, 7, .301, 2);
        rosette(u + Z * .327, .751, TEAL, BRASS, RUBY, 12);
    }
    finale::tablet(2501, 1);
}
void set(int v) {
    int treatment = v / 3;
    v %= 3;
    T = 101.41;
    filmFrame = 2461;
    g.clear();
    fr = Frame{};
    bool wide = (Wpx > Hpx);
    fr.ctl = F{T, 0, 0, 0};
    fr.haze = F{.081, .23, .316, .0267};
    fr.tint = F{1, .701, .398, 1};
    fr.sky = F{.289, .514, .847, .971};
    fr.mix = F{.447, .703, 1.022, 1.442};
    fr.fx = F{1.013, 1.073, 1.134, 1};
    V eye{0, -38.11, 10.473}, point{0, 0, 2.595};
    camera(eye, point, wide ? 39.992 : 81.874, .026, 31.497, 0);
    fr.other.x = 32.016;
    fr.point = F{-1.341, -5.713, 5.894, 2.36};
    sun(177, 25.333, 2.431, .078);
    if (treatment == 1) {
        sun(142, 17.1, 2.487, .068);
        fr.point = F{3.46, -5.213, 4.471, 8.116};
        fr.mix.y = .789;
        fr.tint = F{1, .579, .284, 1};
    }
    if (treatment == 2) {
        sun(201, 23.156, 1.817, .059);
        fr.point = F{1.856, -6.313, 6.471, 2.132};
        fr.mix.y = .691;
        fr.haze.w = .022;
        fr.tint = F{1, .789, .497, 1};
    }
    if (treatment == 3) {
        sun(31, 18, 2.384, .067);
        fr.point = F{-2.11, -5.183, 6.177, 3.771};
        fr.mix.y = .744;
        fr.tint = F{1, .611, .336, 1};
    }

    if (treatment == 4) {
        sun(122.417, 14.78, 2.717, .081);
        fr.point = F{-3.51, -10.39, 7.79, 20.327};
        fr.mix.y = .799;
        fr.haze = F{.073, .161, .222, .016};
        fr.tint = F{1, .672, .337, 1};
        fr.sky.w = 1.167;
    }
    if (treatment == 5) {
        sun(221.96, 21.96, 2.207, .062);
        fr.point = F{3.151, -7.519, 6.120, 7.83};
        fr.mix.y = .755;
        fr.haze = F{.058, .146, .219, .0177};
        fr.tint = F{1, .652, .323, 1};
    }
    if (treatment == 6) {
        sun(50.852, 15.11, 2.116, .062);
        fr.point = F{-2.491, -10.33, 5.92, 23.47};
        fr.mix.y = .744;
        fr.haze = F{.063, .179, .239, .016};
        fr.tint = F{1, .714, .426, 1};
    }
    if (treatment == 7) {
        sun(212.75, 21.756, 1.944, .066);
        fr.point = F{4.331, -7.159, 5.713, 5.714};
        fr.mix.y = .699;
        fr.haze = F{.059, .161, .229, .019};
        fr.tint = F{1, .707, .407, 1};
    }
    if (treatment == 8) {
        sun(133.375, 16.71, 2.456, .081);
        fr.point = F{-3.7, -9.331, 6.185, 19.733};
        fr.mix.y = .8;
        fr.haze = F{.052, .143, .213, .023};
        fr.tint = F{1, .67, .347, 1};
    }
    if (treatment == 9) {
        sun(145.324, 24.184, 2.84, .07);
        fr.point = F{4.645, -7.783, 6.427, 10.83};
        fr.mix.y = .831;
        fr.haze = F{.089, .169, .235, .019};
        fr.tint = F{1, .702, .392, 1};
    }
    if (treatment == 10) {
        sun(212.483, 23.855, 2.677, .08);
        fr.point = F{-2.446, -7.892, 5.862, 4.163};
        fr.mix.y = .608;
        fr.haze = F{.083, .155, .213, .017};
        fr.tint = F{1, .676, .318, 1};
    }
    if (treatment == 11) {
        sun(132.161, 16.25, 2.641, .079);
        fr.point = F{-1.437, -9.274, 6.91, 18.617};
        fr.mix.y = .811;
        fr.haze = F{.058, .148, .216, .021};
        fr.tint = F{1, .67, .348, 1};
    }
    if (wide) {
        point.z = 2.314;
        camera(eye, point, 40.623, .027, 31.287, 0);
        fr.other.x = 33.682;
    }
    slab(0, 0, -3.61, 127, 121, 2.367, RIVER);
    Rnd rand{161417};
    for (int j = 0; j < 1140; j++) {
        float x = rand(-26, 29), y = rand(9.135, 36.24);
        float h = rand(.39, 2.79);
        vegetation(V{x, y, -.081f}, h, j % 4 ? MOSS : LEAF);
        if (j % 3 == 0)
            ball(V{x, y, h * .722f}, .047, AMBER, 7);
    }
    for (int i = -9; i <= 9; i++) {
        float x = i * 2.434;
        ladakh::chorten(V{x, 24.921f, -.091}, rand(2.28, 5.148));
    }
    terrain(262, 106, -91, 111, 21, 131, ladakh::summit, [](float, float, float) { return HIMALAYA; });
    float h = v == 1 ? 9.977 : v == 2 ? 5.271 : 7.32;
    if (wide) {
        float r = v == 1 ? 4.98 : 7.517;
        tapestry(V{0, 12.226f, float(v == 1 ? 9.213 : 5.661)}, r, v);
        for (int k : {1, -1}) {
            V l{15.67f * k, 7, 0};
            gear(l, 6.3, 108, .22, .222, BRONZE, GOLD, 12, .188, 1);
            bezel(l, 6.12, .218, SLATE, .069, BRASS, 122);
        }
        citySkyline(18.643);
        for (int i = -23; i <= 23; i++) {
            float x = i * 1.113;
            if (abs(x) < 7.f)
                continue;
            float y = rand(10.63, 12.69);
            float h = rand(2.83, 5.56);
            float w = rand(.694, 1.121);
            Hold building(V{x, y, .18f}, rz(rand(-.4, .37)));
            urbanBlock(O, w, 1.331, h, rand.pick(10), rand, 2);
            for (int k = 0; k <= 6; k++) {
                float z = (k + .5f) * h / 7;
                slab(0, -.687, z, w * 1.008, .082, .053, BRONZE);
                for (int j = -1; j <= 1; j++)
                    slab(w * j * .276, -.667, z + .114, .132, .023, .138, rand() < .21 ? AMBER : GLASS);
            }
            if (i % 4 == 0) {
                bezel(Z * h, .351, .166, STEEL, .031, GOLD);
                orb(Z * (h + .172), V{.331, .331, .358}, TEAL, 28, 13, 0, PI * .5);
                finial(Z * (h + .49), .435, GOLD, 14);
            }
        }
        for (int s : {1, -1}) {
            V p{s * 13.013f, 4.839f, -1.728f};
            bezel(p, 5.392, 1.788, BRONZE, .102, GOLD, 164);
            for (int k = 0; k < 3; k++)
                ring(p + Z * (1.142 + .171f * k), 5.43, .279, .128, k % 2 ? BRASS : TEAL, 192, .016,
                     GOLD);
            for (int k = 0; k < 43; k++) {
                V q = p + pol(tau * k / 43, 5.41, 1.461);
                bezel(q, .119, .447, BRASS, .024, GOLD, 13);
                ball(q + Z * .502, .067, LAMP, 9);
            }
            for (int i = 0; i < 24; i++) {
                float x = rand(9.311f, 14.636f) * s, y = rand(-1.19, 1.73);
                if (i % 4 == 1)
                    palm(V{x, y, .026f}, rand(1.53, 2.777), MOSS);
                else
                    vegetation(V{x, y, -.019f}, rand(.631, 1.554), GREEN, 1);
            }
        }
        harbour::ship(V{9.979, -8.493, -1.18}, .826, .411, 1);
        skiff(V{11.118, -4.407, -1.21}, 1.12, -.21, 0);
    } else
        tapestry(V{0, 12.226f, h}, v == 1 ? 7.136 : 8.529, v);
    {
        Hold p(O, rz(.014));
        platforms();
    }
    {
        Hold wings(V{-8.773, .971, .071}, rz(-.155) * sca(.877));
        pinkPalace(8.1);
    }
    madurai::gopuram(V{7.246f, .697f, -.051}, .702, 7.411, .416, 9, 1);
    {
        Hold east(V{12.321, 4.211, .211}, rz(.284) * sca(.887));
        harbour::gate(7.0);
    }
    for (int s : {-1, 1}) {
        V p{s * 8.41f, -.114f, -.294};
        bezel(p, 4.14, .501, ROOF, .077, GOLD, 97);
        gear(p + Z * .19, 4.427, 104, .24, .46, BRONZE, GOLD, 13, .677, 1);
        for (int j = 0; j < 12; j++) {
            V pA{s * rand(5.812f, 10.184f), rand(-4.713f, -2.573f), .09f};
            if (j % 3 == 0)
                palm(pA, rand(1.554, 3.146), GREEN);
            else
                vegetation(pA, rand(.63, 1.67), LEAF, 1);
        }
        for (int j = 0; j < 8; j++) {
            V v = pol(-PI / 2 + .121f * s * (j + 1), 6.354, .382);
            bulbLamp(v, .751, 1);
        }
    }
    flock(V{-3.721, -3.081, 7.839}, 1.487, .419, .451, 11, 8145);
    skiff(V{-4.472, -7.61, -1.231}, 1.298, -.24, 0);
    skiff(V{3.064, -8.33, -1.231}, 1.036, .941, 2);
    if (wide) {
        Rnd birds{518};
        for (int k = 0; k < 13; k++) {
            float x = -20.631f + k * .746f, y = birds(12.917, 21.36),
                  z = 7.721f + .147f * k + birds(-.683, .409);
            Hold glide(V{x, y, z}, rz(birds(-.692, -.143)) * rx(birds(.4, 1.556)));
            brahma::egret(O, birds(.632, .971), birds(-2.063, 1.545), true);
        }
        faceplate(V{0, -14.618f, 2.213f}, .893);
        locomotive(-11.194, .387, .649, -.067);
        for (int s : {1, -1}) {
            cyl(V{.582f * s, -13.581, -1.32}, 1.667, 1.671, DARKGOLD, 54);
            gear(V{.577f * s, -13.581, .018}, 1.882, 48, .297, .221, TEAL, GOLD, 9, .507, 2);
            for (int l = 0; l < 3; l++) {
                ring(V{.582f * s, -13.581, -.977f + .344f * l}, 1.719, .23, .088, BRONZE, 88, .024,
                     GOLD);
                ring(V{.582f * s, -13.581, -.867f + .344f * l}, 1.688, .165, .029, GOLDLEAF, 96);
            }
            for (int k = 0; k < 14; k++) {
                V p = V{.582f * s, -13.581, -1.24f} + pol(-PI / 2 + s * k * .163, 1.671, 0);
                bezel(p, .089, 1.266, BRONZE, .019, GOLD, 12);
                for (float l : {.129f, .732f, 1.088f})
                    ball(p + Z * l, .092, BRASS, 10);
            }
        }
    } else {
        faceplate(V{0, -11.37f, 1.007f}, .776);
        locomotive(-18.613, .099, .683, -.143);
    }
    for (int s : {-1, 1}) {
        V p{s * 7.445f, -21.198f, -.73};
        if (wide)
            p = V{8.421f * s, -16.977f, -1.171f};
        gear(p, 3.997, 84, .58, .14 * s, BRONZE, GOLD, 18, .277, 2);
        gear(V{3.981f * s, -22.188f, -.43f}, 1.709, 38, .553, .29 * s, TEAL, BRASS, 8, .411, 2);
    }
    for (int s : {-1, 1}) {
        for (int j = 0; j < 19; j++) {
            V q{(3.f + j * .083f) * s, -7.896f + .036f * j, -1.329f};
            float rad = .049 + .133f * sinf(PI * j / 18);
            cyl(q, rad, 1.524, WOOD, 7, false);
            ball(q + Z * 1.524, rad * .337, LAMP, 8);
        }
        for (int j = 0; j < 37; j++) {
            V q{rand(1.452, 6.39) * s, rand(-19.016, -14.36), -1.238f};
            ring(q, .084, .143, .012, OXIDE, 18, .004, BRASS, 5.637, rand(0, 5.22));
            if (j % 8 == 1) {
                orb(q + Z * .041, V{.081, .081, .067}, ROSE, 12, 6);
                ball(q + Z * .101, .019, LAMP, 8);
            }
        }
        V e{3.221f * s, -9.913f, -1.193f};
        if (!wide)
            skiff(e, .81, s == 1 ? -.37 : PI + .052, 1);
    }
    motes(6716, 1.714);
}
} // namespace jacket
