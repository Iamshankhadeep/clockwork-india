#pragma once
#include "craft.h"
#include "howrah.h"
#include "street.h"
namespace bengal {
void crossing() {
    cut(1732, 1834);
    float hold = T;
    float p = soft(frac), mechanical = 1.87 + 5.29 * p + 1.122 * sm(.0, .48, p);
    T = 12 + mechanical;
    float r = sm(.61, 1.13, frac);
    float dist = ler(37.731, 29.076, p) - r * 12.46;
    orbit(V{ler(.266, -1.221, p) - 3.15f * r, 0, ler(1.54, 1.018, p) + .36f * r}, dist,
          ler(13, -31, p) - 8 * r, ler(24.3, 7.06, p) - 4.2 * r, 43, .352 - .166 * p, -.81 - .68 * r,
          2.193 - 5.736 * p);
    fr.other.x = dist * .924f;
    sun(34.f + 16.f * p, 16.f, 2.45, .056);
    fr.haze = F{.114, .21, .29, .022};
    fr.tint = F{1, .652, .337, 1};
    fr.mix = F{.52, .854f - .094f * (1 - p), .94, 1.3};
    fr.fx = F{.756, 1.13, 1, 1};
    fr.sky = F{.251, .497, .721, 1};
    slab(0, 0, -.65f, 120, 120, .65f, WATER);
    waterside(1);
    waterside(-1);
    citySkyline(39);
    howrah(mechanical);
    float x = mechanical;
    skiff(V{-4.8f + .198f * x, -3.52f, 0}, 1.06f, .133f, 1);
    skiff(V{2.56f, -5.27f + .127f * x, 0}, 1.15f, 1.63f, 2);
    skiff(V{3.1f + .16f * x, -5.89f, 0}, .91f, -.31f, 0);
    skiff(V{5.2f, -.75f + .227f * x, 0}, .7f, 1.71f, 1);
    skiff(V{-5.7f, 1.74f + .16f * x, 0}, .69f, 1.21f, 2);
    for (int i = 0; i < 6; i++)
        skiff(V{6.11f * sinf(i * 2.86f + 1.43f), 8.f + 2.37f * i + .08f * x, 0}, 1.21f, 1.9f, i % 3);
    T = hold;
    flock(V{6.9f, -2.226f, 2.423f}, 1.603, sec, -1.936, 11, 78);
    titleCard(10, 1743, 1824, .494, .855, 1.043);
    motes(829, 1.95);
}
void lane() {
    cut(1834, 1936);
    float hold = T;
    T = 22.57 + frac * 5.658;
    tramShot();
    T = hold;
    motes(829, .69);
}
} // namespace bengal
