#pragma once
#include "Nutrients.h"

struct CropStats {
    double growTime;
    double reHarvestTime;
    double waterReq;
    int sunReq;
    int harvestAmt;
    Nutrients nutrients;
};

namespace cropData {
    // Grow time, re-harvest time, water requirement, sun, yield, nutrients
    constexpr CropStats KALE = {
        8.0, 6.0, 5.0, 0, 2, {1, 0, 2, 0, 5}
    };

    constexpr CropStats SOYBEANS = {
        12.0, 0.0, 12.0, 2, 3, {5, 1, 2, 2, 1}
    };

    constexpr CropStats POTATOES = {
        15.0, 0.0, 15.0, 1, 3, {1, 5, 1, 0, 1}
    };

    constexpr CropStats PUMPKINS = {
        22.0, 0.0, 11.0, 2, 1, {2, 1, 1, 5, 1}
    };

    constexpr CropStats RASPBERRIES = { // reharvestable
        25.0, 4.0, 12.5, 1, 2, {0, 2, 5, 0, 2}
    };
}