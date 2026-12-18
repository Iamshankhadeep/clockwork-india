#pragma once
#include "sun.h"
#include "globe.h"
namespace shipping {
void voyage() {
    cut(1529, 1580);
    float t = sec, p = soft(frac), n = filmFrame - 1529;
    auto &m = atlas::map();
    float send = sm(.22, 21.63, n);
    float depart = sm(1.761, 17.353, n);
    float ready = sm(28.92, 48.17, n);
    float arrive = sm(33.715, 51.193, n);
    float stop = 7.f + sm(.094, .854, frac);
    float u = .08f + .92f * soft(frac);
    V mid = ler(atlas::path(7, u), ler(m.markers[7], m.markers[8], p), .184f);
    float east = sm(.003, .39, frac) * sm(.86, .52, frac);
    mid += V{1.091, -.29, .12} * east + Z * (.26f + .133f * sm(.76, .99, p));
    float d = ler(14.927, 27.842, sm(.0, .474, p)) - 18.413 * sm(.548, 1.097, p);
    const float M = .0512f, W = .792f;
    V palace = m.markers[7] + Z * .223;
    V dial = m.markers[8] + Z * (.469f + .467f * ready);
    auto rotation = rz(1.551f) * rx(-1.207f * (1 - ready));
    V next = dial + rotation * V{-.1397, -.135, .0f - .023f} * W;
    mid = ler(ler(palace + V{.366, -.719, 4.391} * M, mid, depart), next, ready);
    d = ler(ler(40.82f * M, d, send), 2.971f * W, arrive);
    float yaw = ler(ler(-19, ler(13, 56, p), depart), 48.45, arrive);
    float elev = ler(ler(6, ler(62, 31, p), depart), 15.17, arrive);
    float aperture = ler(ler(.227f * M, .124 + .071 * east, send), .034f * W, arrive);
    float focal = ler(ler(42.08, 41, depart), 46.67, arrive);
    float bias = ler(.603f * M, -.046f * W, send);
    orbit(mid, d, yaw, elev, focal, aperture, bias,
          ler(ler(1, ler(-6, -18, p), depart), -11.76, arrive));
    fr.other.x = d * .92;
    fr.haze = F{.074, .114, .213, .352} * (1 - depart) + F{.079, .192, .239, .019} * depart;
    fr.sky = F{.184, .357, .687, 1.04} * (1 - depart) + F{.124, .392, .64, .723} * depart;
    fr.tint = F{1, .601, .311, 1};
    fr.mix = F{.431, .823, .981, ler(.111, 1.122, send) - .657f * arrive};
    fr.fx = F{.916, 1.127, 1.136, 1};
    sun(ler(ler(-26, 142 + 51 * p, depart), 291, ready), ler(ler(19, 23 + 4 * p, depart), 6.46, arrive),
        1.422, .087);
    atlas::astrolabe();
    atlas::mountains();
    atlas::railThread(stop, 3);
    {
        Hold temple(palace, sca(M));
        gear(-Z * 2.557, 16.311, 87, 1.27, -T * .16, BRONZE, GOLD, 19, .211, 1);
        bezel(-Z * 1.286, 15.77, 1.315, BRICK, .111, GOLD, 88);
        ring(Z * .041, 15.171, .167, .171, BRASS, 88);
        slab(0, -4.51, .042, 15.92, 10.732, .132, RIVER, .024);
        for (int k : {-1, 1}) {
            for (int i = 0; i < 7; i++) {
                V p{(8.2f - .02f * i) * k, 2.32f + i * .783f, .086};
                cyl(p, .127, 1.449, TAN, 8);
                ball(p + Z * 1.273, .176, AMBER, 8);
            }
            slab(8.2 * k, 4.9, 1.549, .988, 6.77, .223, BRICK, .042, GOLD);
            for (int i = 0; i < 9; i++) {
                V p{k * (3.112f + i * .579f), 2.312f, .042f};
                cyl(p, .127, 1.674, BRASS, 8);
                ball(p + Z * 1.417, .129, LAMP, 6);
            }
            slab(5.601 * k, 2.312, 1.7, 5.61, 1.231, .22, BRICK, .043, GOLD);
        }
        for (int i = 0; i < 6; i++)
            for (int s : {-1, 1}) {
                slab(0, -10.07 - .262 * i, .041, 16.783 + .44 * i, .337, .149 * i + .093, STONE, .044,
                     BRASS);
                slab(s * (8.176f + .22f * i), -4.861, .021, .286, 11.127 + .518 * i, .162 * i + .131,
                     IVORY, .024, BRASS);
                if (i == 4)
                    for (int v = -16; v <= 16; v++)
                        ball(V{s * 9.218f, -4.976f + v * .397f, .911f}, .075, LAMP, 7);
            }
        for (int k : {-1, 1})
            for (int j = 0; j < 17; j++) {
                V u{k * 8.563f, -1.272f - .497f * j, 1.016};
                hampi::templePost(u, 1.344, 0, IVORY);
                slab(u.x, u.y, 2.339, .962, .531, .196, BRICK, .031, GOLD);
                if (j % 2 == 1)
                    ball(u + Z * 1.621, .072, AMBER, 9);
            }
        for (int i = -16; i <= 16; i++) {
            float x = i * .501f;
            for (int j = 0; j < 3; j++) {
                slab(x, -1.198 - .393 * j, .086, .513, .428, .666 - .22 * j, j % 2 ? BRICK : TAN, .017,
                     GOLD);
                ball(V{x, -1.297f - .379f * j, .83f - .22f * j}, .061, LAMP, 7);
            }
        }
        {
            Hold lotus(V{0, -6.919, .141}, sca(1.31));
            madurai::lotus(O, 6.29);
        }
        for (int v = -22; v <= 22; v++)
            ball(V{v * .411f, -11.187f, .872f}, .076, LAMP, 6);
        madurai::gopuram(V{0, 2.112, .13}, 1, 6.375, 0, 9, 1);
        for (int s : {-1, 1}) {
            madurai::gopuram(V{s * 10.763f, 6.185f + s * 1.706f, .13}, .821f + .044f * s, 6.78,
                             -s * .386, 8, 0);
            madurai::gopuram(V{s * 12.311f, -4.339, .13}, .56, 6.41, PI / 2, 7, 0);
        }
    }
    {
        Hold timepiece(dial, rotation * sca(W));
        odisha::solarDial(O, 1, -.132f * t - 1.337f * sm(.56, 3.324, t), true);
    }
    V lamp = atlas::path(7, stop - 7) + Z * .237f;
    fr.point = F{lamp.x, lamp.y, lamp.z, 1.217f * send * (1 - ready)};
    if (send > .003)
        ball(lamp, .079 * send, GLOW, 11);
    motes(2363, 1.311);
}
} // namespace shipping
