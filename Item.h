#pragma once

/// @author Erin Kissick
/// @brief Enumeration representing everything the player can hold, including crops, seeds, and an empty state.
enum class Item {
    NONE,

    KALE,
    SOYBEANS,
    POTATOES,
    PUMPKINS,
    RASPBERRIES,

    KALE_SEEDS,
    SOYBEAN_SEEDS,
    POTATO_SEEDS,
    PUMPKIN_SEEDS,
    RASPBERRY_SEEDS
};

/// @author Erin Kissick
namespace items {

    /// @return whether the given item is a seed (true) or not (false)
    inline bool isSeed(Item item) {
        return item >= Item::KALE_SEEDS &&
               item <= Item::RASPBERRY_SEEDS;
    }

    /// @return whether the given item is a crop (true) or not (false)
    inline bool isCrop(Item item) {
        return item >= Item::KALE &&
               item <= Item::RASPBERRIES;
    }

    /// @return whether the given item is empty (true) or not (false)
    inline bool isEmpty(Item item) {
        return item == Item::NONE;
    }

    /// @return the string representation of the given item
    inline std::string itemToString(Item item) {
        switch (item) {
            case Item::NONE: return "None";
            case Item::KALE: return "Kale";
            case Item::SOYBEANS: return "Soybeans";
            case Item::POTATOES: return "Potatoes";
            case Item::PUMPKINS: return "Pumpkins";
            case Item::RASPBERRIES: return "Raspberries";
            case Item::KALE_SEEDS: return "Kale Seeds";
            case Item::SOYBEAN_SEEDS: return "Soybean Seeds";
            case Item::POTATO_SEEDS: return "Potato Seeds";
            case Item::PUMPKIN_SEEDS: return "Pumpkin Seeds";
            case Item::RASPBERRY_SEEDS: return "Raspberry Seeds";
            default: return "Unknown Item";
        }
    }
}