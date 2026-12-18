#pragma once
#include "title.h"
#include "mayura.h"
#include "monastery.h"
#include "coast.h"
#include "assam.h"
#include "east.h"
#include "sun.h"
#include "sanctuary.h"
#include "canals.h"
#include "hampi.h"
#include "harbour.h"
#include "ghats.h"
#include "craft.h"
#include "pink.h"
#include "globe.h"
void create() {
    g.clear();
    fr = Frame{};
    filmFrame = T * 24;
    fr.ctl = F{T, 0, 0, 0};
    fr.haze = F{.17, .263, .335, .009};
    fr.tint = F{1.0, .693, .394, 1};
    fr.sky = F{.315, .59, .84, 1};
    fr.fx = F{.91, .995, 1, 1};
    fr.mix = F{.336, 1.07, .918, 1};
    // The continuous shot clock includes the fractional exposure time.
    if (filmFrame < 106)
        return mayura::intro();
    if (filmFrame < 207)
        return atlas::voyage(0);
    if (filmFrame < 360)
        return ladakh::pass();
    if (filmFrame < 766) {
        if (filmFrame < 614)
            agra();
        else
            jaipur();
        return crossKite(filmFrame);
    }
    if (filmFrame < 868)
        return atlas::voyage(1);
    if (filmFrame < 970)
        return ghats::express();
    if (filmFrame < 1122)
        return harbour::bombay();
    if (filmFrame < 1275)
        return hampi::visit();
    if (filmFrame < 1376)
        return kerala::travel();
    if (filmFrame < 1529)
        return madurai::visit();
    if (filmFrame < 1580)
        return shipping::voyage();
    if (filmFrame < 1732)
        return odisha::visit();
    if (filmFrame < 1834)
        return bengal::crossing();
    if (filmFrame < 1936)
        return bengal::lane();
    if (filmFrame < 2088)
        return brahma::floodplain();
    if (filmFrame < 2240)
        return atlas::voyage(2);
    finale::end();
}
