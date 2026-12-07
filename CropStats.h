#pragma once
#include "Nutrients.h"
#include "Item.h"

/// @author Erin Kissick
/// @brief Contains statistics for a crop, including grow time, re-harvest time, water requirement, sun multipliers, and nutrient content.
/// @brief sunMultipliers is an array of three doubles representing the growth multiplier for shaded, partial sun, and full sun conditions.
/// @brief nutrients is a Nutrients struct containing protein, carbs, fiber, fat, and vitamins.
struct CropStats {
    double growTime;
    double reHarvestTime;
    double waterReq;
    double sunMultipliers[3];
    Nutrients nutrients;
};

/// @author Erin Kissick
/// @brief Contains Nutrients for each crop type, including protein, carbs, fiber, fat, and vitamins.
namespace nutrientData {

    constexpr Nutrients KALE =          {1, 0, 2, 0, 5};
    constexpr Nutrients SOYBEANS =      {5, 1, 2, 2, 1};
    constexpr Nutrients POTATOES =      {1, 5, 1, 0, 1};
    constexpr Nutrients PUMPKINS =      {2, 1, 1, 5, 1};
    constexpr Nutrients RASPBERRIES =   {0, 2, 5, 0, 2};

    /// @author Erin Kissick
    /// @brief Returns the Nutrients struct corresponding to the given crop item.
    /// @param item The crop item for which to retrieve the nutrients.
    /// @return The Nutrients for the specified crop item.
    inline Nutrients getNutrients(Item item) {
        switch (item) {
            case Item::KALE:        return KALE;
            case Item::SOYBEANS:    return SOYBEANS;
            case Item::POTATOES:    return POTATOES;
            case Item::PUMPKINS:    return PUMPKINS;
            case Item::RASPBERRIES: return RASPBERRIES;
            default:                return {0, 0, 0, 0, 0};
        }
    }
}

/// @author Erin Kissick
/// @brief Contains CropStats for each crop type, including grow time, re-harvest time, water requirement, sun multipliers, and nutrient content.
namespace cropData {

    constexpr CropStats KALE = {
        8.0, 8.0, 5.0,
        {1.0, 0.5, 0.0},
        nutrientData::KALE
    };

    constexpr CropStats SOYBEANS = {
        12.0, 0.0, 8.0,
        {0.0, 0.0, 1.0},
        nutrientData::SOYBEANS
    };

    constexpr CropStats POTATOES = {
        12.0, 0.0, 8.0,
        {0.5, 1.0, 1.0},
        nutrientData::POTATOES
    };

    constexpr CropStats PUMPKINS = {
        16.0, 0.0, 9.0,
        {0.0, 0.0, 1.0},
        nutrientData::PUMPKINS
    };

    constexpr CropStats RASPBERRIES = {
        25.0, 8.0, 12.5,
        {0.5, 1.0, 1.0},
        nutrientData::RASPBERRIES
    };
}
