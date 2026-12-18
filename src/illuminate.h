#pragma once
#include "basin.h"
namespace atlas {
void assamToken(V v, float t) {
    Hold b(v, rz(.27f * sm(-.12f, 1.671f, t) + .086f * t));
    float clock = t + .492f;
    float k = sm(.106, 2.882, clock);
    gear(Z * (-.032), .589, 34, .141, .123 * T, BRONZE, BRASS, 9, .36, 2);
    bezel(Z * .111, .496, .089, TEAL, .011, BRASS, 72);
    bezel(Z * .179, .449, .036, RIVER, .01, GOLD, 72);
    for (int i = 0; i < 6; i++) {
        V q{.131f * (i - 2.31f), -.183f - .037f * cosf(i * 1.793f), .217f};
        ring(q, .033, .059, .003, OXIDE, 19, .001, BRASS, 5.63, i);
        if (i % 3 == 1)
            orb(q + Z * .008, V{.023, .023, .014}, ROSE, 10, 7);
    }
    for (int i = 0; i < 11; i++)
        brahma::reeds(pol((i + 1) * PI / 12, .295, .216), .12 + .083 * sq(cosf(i)), 13, 19 + i, false);

    ring(Z * .192, .453, .021, .038, BRONZE, 88, .007, GOLD);
    marks(Z * .209, .478, 96, .006, .005, GOLD, .027, T * .06);
    for (int i = 0; i < 13; i++) {
        float a = PI * (i + 1) / 14;
        brahma::reeds(pol(a, .34, .217), .112 + .062f * sq(sinf(i * 2.7f)), 8, i * 1711, true);
    }
    float phase = 6.333f + 2.717f * sm(-.363f, 2.51f, t);
    float x = .047 + .167 * sm(-.26, 2.677, t);
    brahma::greatRhino(V{x, .0, .213}, 0, .121, phase);
    brahma::greatRhino(V{x - .323f, -.058f, .213}, .13, .0679, phase / .561f, true);
    for (int j = 0; j < 18; j++)
        ball(pol(tau * j / 18, .496, .198), .009, k > .62 ? LAMP : GOLD, 7);
}
float shadowLevel(V q) {
    return .34f + q.z * .51f + .151f * sinf(q.x * 2.066f + q.y * 1.721f) +
           .13f * cosf(.92f * q.x - 2.8f * q.y);
}
void lights(float frame) {
    auto &m = map();
    if (frame < 2211)
        return;
    float p = sm(2211, 2313, frame);
    Rnd r{9283};
    auto &v = m.rock;
    for (int i = 0; i < 6716; i++) {
        auto j = 3 * r.pick(int(v.size() / 3));
        V q = (v[j] + v[j + 1] + v[j + 2]) / 3.f;
        float delay = r(0, .162);
        float a = ler(-.143, 1.337, p) - (.52f - .0361f * q.y + .075f * sinf(q.x * .46f) + delay);
        if (q.z > .964)
            continue;
        float b = r(.15, 1.04);
        float shine = sm(-.041, .104, a);
        float h = shine * (.711f + .289f * sin(frame * .091 + b * 72.f));
        if (shadowLevel(q) > b)
            continue;
        if (h < .02)
            continue;
        float radius = .009 + .026 * sq(b);
        colour(int(199 * h));
        V o = q + Z * .028, d = Z * radius, l = Y * radius, u = X * radius;
        for (int k : {-1, 1}) {
            g.tri(o + d, o + l * k, o + u * k, i % 15 ? AMBER : LAMP);
            g.tri(o + d, o - l * k, o + u * k, AMBER);
            g.tri(o, o + l * k, o + u * k, AMBER);
            g.tri(o, o - l * k, o + u * k, AMBER);
        }
    }
    colour(0);
    for (int j = 0; j < 11; j++) {
        float u = sm(2211 + 6 * j, 2234 + 6 * j, frame);
        if (!u)
            continue;
        V w = m.markers[j] + Z * .169;
        float size = j == 3 ? .31f : .519f;
        ring(w, size + .11 * (1 - u), .023 * u, .014, AMBER, 56, .003, GOLD, tau * u, T * .33);
        for (int i = 0; i < 12; i++) {
            if (u > i / 12.f)
                ball(w + pol(i * PI / 6, size + .102, .031), .024, AMBER, 7);
        }
    }
}
} // namespace atlas
