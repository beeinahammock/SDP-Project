#pragma once

enum class Item {
    KALE,
    SOYBEANS,
    POTATOES,
    PUMPKINS,
    RASPBERRIES,

    KALE_SEEDS,
    SOYBEAN_SEEDS,
    POTATO_SEEDS,
    PUMPKIN_SEEDS,
    RASPBERRY_SEEDS,

    NONE
};

namespace items {

    inline bool isSeed(Item item) {
        return item >= Item::KALE_SEEDS &&
               item <= Item::RASPBERRY_SEEDS;
    }

    inline bool isCrop(Item item) {
        return item >= Item::KALE &&
               item <= Item::RASPBERRIES;
    }

    inline bool isEmpty(Item item) {
        return item == Item::NONE;
    }
}