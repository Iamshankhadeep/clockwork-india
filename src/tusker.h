#pragma once
#include "craft.h"
// Miniature gilded marionette, +X forward.
void turned(V p, V q, float r, float R, int m, int n = 12) {
    Hold a(p, basis(q - p));
    cone(O, r, R, len(q - p), m, n);
}
void caparison(float phase, int cloth) {
    int skin = SLATE;
    float bob = .024 * cosf(2 * phase);
    for (int k : {-1, 1})
        for (int j : {-1, 1}) {
            float a = phase + (k == 1 ? 1.62f : 0) + (j == 1 ? PI : 0);
            float reach = .172f * sinf(a);
            float v = max(0.f, cosf(a));
            V foot{.373f * k + reach, j * .198f, .102f + .117f * v};
            V knee{.394f * k + .467f * reach - .093f * k * v, j * .207f, .431f + .029f * v};
            V hip{.379f * k, j * .184f, .793f + bob};
            turned(hip, knee, .157, .113, skin);
            ball(hip, .179, skin);
            ball(knee, .122, skin);
            turned(foot, knee, .116, .113, skin);
            orb(foot - Z * .017, V{.129, .121, .086}, skin);
            cyl(foot - Z * .084, .12, .032, BRONZE, 12);
            for (int i = -2; i <= 2; i++)
                orb(foot + pol(i * .488, .108, -.041), V{.019, .022, .027}, IVORY, 7, 4);
            for (int j = 0; j < 2; j++)
                turned(ler(foot, knee, .153 + j * .129), ler(foot, knee, .227 + j * .129), .122, .122,
                       GOLD);
            rod(knee, knee + Y * .123 * j, .056, BRASS, 10);
        }
    Hold move(Z * bob, rx(.024 * sinf(phase)));
    orb(V{-.059, 0, .832}, V{.732, .349, .469}, skin, 32, 17);
    orb(V{.326, 0, .874}, V{.361, .319, .429}, skin, 23, 13);
    for (int k : {-1, 1}) {
        Hold s(V{-.068f, .322f * k, .879f}, rx(-.062 * k));
        slab(0, 0, -.205, .804, .089, .508, cloth, .049, GOLD);
        xzpanel(0, k * .049, -.16, .736, .426, .022, IVORY);
        for (int i = -3; i <= 3; i++) {
            rod(V{.108f * i, .032f * k, -.186f}, V{.108f * i, .047f * k, -.252f}, .006, GOLD, 4);
            ball(V{.108f * i, .049f * k, -.262f}, .026, BRASS, 7);
        }
        for (int i = -1; i <= 1; i++) {
            Hold l(V{.237f * i, k * .057f, .053f}, rx(-k * PI / 2));
            rhomb(O, X * .127, Y * .182, .022, GOLD, BRASS);
            rhomb(Z * .022, X * .088, Y * .126, .021, TEAL, JADE);
            ball(Z * .044, .036, RUBY);
        }
    }
    slab(-.064, 0, 1.216, .875, .746, .113, cloth, .05, GOLD);
    for (int j : {-1, 1})
        for (int k : {-1, 1}) {
            V v{-.068f + j * .347f, k * .281f, 1.303};
            cyl(v, .023, .5, BRASS, 8);
            finial(v + Z * .442, .061, GOLD, 0);
        }
    slab(-.068, 0, 1.31, .753, .619, .137, BRONZE, .025, GOLD);
    slab(-.068, 0, 1.771, .871, .741, .054, BRASS, .018, IVORY);
    {
        Hold t(V{-.068, 0, 1.817}, scale(1, .81, 1));
        onion(O, .411, .339, cloth, 24, 9, 0, 0, 3);
        finial(Z * .308, .066);
    }
    for (int k : {-1, 1})
        for (int i = -3; i <= 3; i++)
            ball(V{-.068f + i * .106f, k * .34f, 1.751}, .027, IVORY, 7);
    // fine segmented tail
    vector<V> tail;
    for (int j = 0; j < 13; j++) {
        float u = j / 12.f;
        tail.push_back(V{-.721f - .146f * u, .081f * u * sinf(phase * 1.1f), .879f - .635f * u});
    }
    tube(tail, .018, CHAIN, 7);
    orb(tail.back(), V{.044, .036, .083}, WALNUT);
    {
        Hold head(V{.611, 0, 1.044}, ry(.031 * sinf(phase * 2)) * rz(.063 * cosf(phase)));
        orb(O, V{.356, .316, .322}, skin, 24, 14);
        for (int k : {-1, 1}) {
            Hold ear(V{.003f, k * .27f, .022}, rz(k * (.511 + .172 * sinf(phase * .87))) * ry(.199));
            orb(-X * .091, V{.244, .067, .282}, BRASS, 20, 11);
            orb(V{-.091f, .017f * k, 0}, V{.215, .063, .257}, skin, 20, 11);
            for (int i = -3; i < 4; i++)
                rod(V{.039f, .066f * k, 0},
                    V{-.146f - .097f * cosf(i * .55f), .073f * k, .205f * sinf(.5f * i)}, .007, BRONZE,
                    5);
            ball(V{-.147f, .057f * k, -.279f}, .034, GOLD);
        }
        for (int k : {-1, 1}) {
            V a{.223f, .221f * k, .038};
            ball(a, .053, BRASS, 10);
            ball(a + X * .017 + Y * .012 * k, .039, BLACK, 10);
            ball(a + Y * .034 * k + X * .04 + Z * .015, .011, IVORY, 7);
            V base{.169f, k * .134f, -.146};
            for (int j = 0; j < 11; j++) {
                float u = (j + 1) / 11.f;
                V next =
                    V{.169f + .532f * u, k * (.134f + .076f * u), -.146f - .28f * u + .327f * u * u};
                turned(base, next, .052 * (1 - u + .091), .052 * (1 - u), j < 3 ? BRASS : PEARL, 10);
                base = next;
            }
        }
        {
            Hold a(V{.28, 0, .143}, ry(1.166));
            orb(O, V{.205, .211, .061}, BRASS, 20, 12);
            orb(Z * .023, V{.179, .184, .062}, cloth, 20, 12);
            petals(Z * .078, .013, .128, 9, 0, 1, .019, GOLD, IVORY, GOLD, false);
            ball(Z * .092, .038, JADE);
        }
        V b = V{.268, 0, -.013};
        for (int j = 0; j < 28; j++) {
            float u = (j + 1) / 28.f;
            V c = V{.268f + .168f * sinf(u * 3.11f) + .057f * sinf(phase) * u + .356f * u * u,
                    .057f * sinf(phase) * u, -.013f - .774f * sinf(u * 2.013f)};
            float a = .051 + .094 * sq(1 - u);
            turned(b, c, a + .005, a, j % 6 ? skin : BRASS, 16);
            ball(c, a, skin, 10);
            b = c;
        }
    }
}
