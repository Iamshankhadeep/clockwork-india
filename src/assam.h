#pragma once
#include "basin.h"
#include "hill.h"
namespace brahma {
void floodplain() {
    cut(1936, 2088);
    float p = soft(frac), r = sm(.465, 1.084, frac), t = sec;
    float x = -2.164 + t * .67;
    V goal{x + .296f + 1.017f * (1 - sm(0, .416, p)) - .73f * r, .0f,
           1.02f - .078f * (1 - p) + .231f * r};
    float d = ler(5.416, 10.297, sm(-.163, .49, p)) + 12.211 * r;
    orbit(goal, d, ler(33, -31, p), 7.02 - 4.156 * sm(.01, .431, p) + 20.331 * r, 43, .063 + .077 * r,
          -.083, -2 + 3 * p);
    fr.other.x = d * .925;
    fr.haze = F{.161, .262, .317, .052};
    fr.tint = F{1, .688, .326, 1};
    fr.sky = F{.263, .516, .712, 1.173};
    fr.mix = F{.473, .958, .971, 1.394};
    fr.fx = F{.853, 1.123, 1.033, 1};
    sun(134 - 36 * p, 11 + 6 * p, 2.131, .107);
    fr.point = F{x + 1.18f, -1.31f, 1.828f, .29f};
    slab(0, 0, -1.25, 141, 104, 1.269, WATER);
    grassland(t);
    greatRhino(V{x, 0, -.057}, 0, 1, t);
    greatRhino(V{x - 2.671f, -.481f, -.047f}, .13, .561, t / .561f, true);
    titleCard(11, 1971, 2069, .708, .838, 1.014);
    motes(2968, .911);
}
} // namespace brahma
