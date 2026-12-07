#pragma once

/// @author Erin Kissick
/// @brief Holds amounts of protein, carbs, fiber, fat, and vitamins.
struct Nutrients {
    int protein;
    int carbs;
    int fiber;
    int fat;
    int vitamins;

    /// @author Erin Kissick
    /// @brief Overloaded equality operator for Nutrients struct
    /// @param other The other Nutrients struct to compare to
    /// @return True if the two structs are equal, false otherwise
    bool operator==(const Nutrients& other) const {
        return protein == other.protein &&
               carbs == other.carbs &&
               fiber == other.fiber &&
               fat == other.fat &&
               vitamins == other.vitamins;
    }
    
    /// @author Erin Kissick
    /// @brief Overloaded inequality operator for Nutrients struct
    /// @param other The other Nutrients struct to compare to
    /// @return True if the two structs are not equal, false otherwise
    bool operator!=(const Nutrients& other) const {
        return !(*this == other);
    }

    /// @author Erin Kissick
    /// @brief Overloaded greater than or equal operator for Nutrients struct
    /// @param other The other Nutrients struct to compare to
    /// @return True if this struct has at least as much of all nutrients as the other, false otherwise
    bool operator>=(const Nutrients& other) const { // this >= other only is true if this has at least as much of all nutrients as other
    return protein >= other.protein &&
           carbs >= other.carbs &&
           fiber >= other.fiber &&
           fat >= other.fat &&
           vitamins >= other.vitamins;
    }

    /// @author Erin Kissick
    /// @brief Overloaded addition assignment operator for Nutrients struct
    /// @param other The other Nutrients struct to add
    /// @return A reference to this struct after the addition
    Nutrients& operator+=(const Nutrients& other) {
        protein += other.protein;
        carbs += other.carbs;
        fiber += other.fiber;
        fat += other.fat;
        vitamins += other.vitamins;

        return *this; // this is a Nutrients* so defrerencing it gives a Nutrients
    }

    /// @author Erin Kissick
    /// @brief Overloaded addition operator for Nutrients struct
    /// @param other The other Nutrients struct to add
    /// @return A new Nutrients struct with the sum of the two structs
    Nutrients operator+(const Nutrients& other) const {
        Nutrients result = *this;
        result += other;
        return result;
    }
};
