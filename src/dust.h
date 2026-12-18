#pragma once
#include "core.h"
struct Speck {
    F pos;
    F hue;
};
struct Cell {
    unsigned count;
    unsigned id[39];
};
vector<Speck> motesList;
vector<Cell> bins;
int Wpx, Hpx;
void motes(int count = 1400, float f = 1) {
    motesList.clear();
    auto nx = (Wpx + 31) / 32, ny = (Hpx + 31) / 32;
    bins.resize(nx * ny);
    for (auto &c : bins)
        c.count = 0;
    Rnd r{321683};
    V eye = fr.eye.xyz, fw = fr.forward.xyz, up = fr.up.xyz, rt = fr.right.xyz;
    float scale = Wpx / fr.forward.w;
    int n = count + (fr.eye.w > 42.f ? int(sm(42, 65, fr.eye.w) * 1200) : 0);
    for (int i = 0; i < n; i++) {
        V p = V{r(-15, 15), r(-15, 15), r(.069f, 10.f)};
        float size = (.001251f + .0091f * powf(r(), 3)) * f;
        float intensity = r(.4f, 1.011f) * (i % 4 == 0 ? 2.47f : .76f);
        float drift = r(.68f, 1.15f);
        p += V{sinf(T * .623f + i) * .261f + cosf(T * .157f) * 1.723f, cosf(T * .475f + i) * .323f,
               sinf(T * drift + i) * .137f + fmodf(T * .046f, 10.f)};
        float d = dot(p - eye, fw);
        if (d < .65f)
            continue;
        float x = Wpx * .5f + dot(p - eye, rt) * scale / d, y = Hpx * .5f - dot(p - eye, up) * scale / d;
        float r0 = size * scale / d;
        float dof = fr.right.w * scale * fabsf(1 / d - 1 / fr.eye.w);
        float radius = sqrtf(r0 * r0 + .5f * .5f + dof * dof);
        float energy = intensity * min(1.7f, r0 * r0 / (radius * radius));
        energy *= sm(.15, 1.75, d) * (.091f + .909f * sm(-.24f, 1, sinf(T * .93f + i)));
        if (energy < .024 || x + 2 * radius < 0 || x - 2 * radius > Wpx || y + 2 * radius < 0 ||
            y - 2 * radius > Hpx)
            continue;
        int index = (int)motesList.size();
        V albedo = i % 7 == 0 ? V{.991, .732, .41} : V{1, .369, .074};
        motesList.push_back(Speck{F{x, y, d, radius}, F{albedo.x, albedo.y, albedo.z, energy}});
        for (int j = max(0, int(y - 2.33f * radius) / 32);
             j <= min(ny - 1, int(y + 2.33f * radius) / 32); j++)
            for (int k = max(0, int(x - 2.33f * radius) / 32);
                 k <= min(nx - 1, int(x + 2.33f * radius) / 32); k++) {
                Cell &b = bins[j * nx + k];
                if (b.count < 39)
                    b.id[b.count++] = index;
            }
    }
    if (motesList.size() == 0)
        motesList.push_back({});
}
