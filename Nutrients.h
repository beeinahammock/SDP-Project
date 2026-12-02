#pragma once

struct Nutrients {
    int protein;
    int carbs;
    int fiber;
    int fat;
    int vitamins;

    bool operator==(const Nutrients& other) const {
        return protein == other.protein &&
               carbs == other.carbs &&
               fiber == other.fiber &&
               fat == other.fat &&
               vitamins == other.vitamins;
    }

    bool operator>=(const Nutrients& other) const { // this >= other only is true if this has at least as much of all nutrients as other
    return protein >= other.protein &&
           carbs >= other.carbs &&
           fiber >= other.fiber &&
           fat >= other.fat &&
           vitamins >= other.vitamins;
}
};