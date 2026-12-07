#pragma once
#include "FEHLCD.h"
#include "FEHRandom.h"
#include <cstring>

namespace utils {

    /// @author Erin Kissick
    /// @brief Limits a floating-point value to the given bounds.
    /// @param value Value to limit.
    /// @param min Lower bound.
    /// @param max Upper bound.
    /// @return The value within the bounds.
    inline double clamp(double value, double min, double max) {
        if (value > max)
            return max;
        if (value < min)
            return min;

        return value;
    }

    /// @author Erin Kissick
    /// @brief Limits an integer value to the given bounds.
    /// @param value Value to limit.
    /// @param min Lower bound.
    /// @param max Upper bound.
    /// @return The value within the bounds.
    inline int clamp(int value, int min, int max) {
        if (value > max)
            return max;
        if (value < min)
            return min;

        return value;
    }

    /// @author Erin Kissick
    /// @brief Draws centered text on a screen position.
    /// @param text Text to draw.
    /// @param centerX Horizontal center in screen pixels.
    /// @param centerY Vertical center in screen pixels.
    /// @param scale Font scale.
    inline void writeCentered(const char* text, int centerX, int centerY, float scale = 1.0) {
        LCD.SetFontScale(scale);

        int width = strlen(text) * 12 * scale;
        int height = 17 * scale;

        LCD.WriteAt(text, centerX - width/2, centerY - height/2);

        LCD.SetFontScale(1.0);
    }

    /// @author Erin Kissick
    /// @brief Draws a string centered on a screen position.
    /// @param text Text to draw.
    /// @param centerX Horizontal center in screen pixels.
    /// @param centerY Vertical center in screen pixels.
    /// @param scale Font scale.
    inline void writeCentered(const std::string& text, int centerX, int centerY, float scale = 1.0) {
        writeCentered(text.c_str(), centerX, centerY, scale);
    }

    /// @author Erin Kissick
    /// @brief Returns a random integer within an inclusive range.
    /// @param min Smallest possible result.
    /// @param max Largest possible result.
    inline int randomInt(int min, int max) {
        return min + Random.RandInt() % (max - min + 1);
    }

    /// @author Erin Kissick
    /// @brief Constants for the game board layout and dimensions.
    const int gameBoardOffsetX = 56;
    const int gameBoardOffsetY = 24;

    const int tileWidth = 24;
    const int tileHeight = 24;

    const int boardWidthTiles = 11;
    const int boardHeightTiles = 6;

    const int boardWidthPixels = boardWidthTiles * tileWidth; // 264
    const int boardHeightPixels = boardHeightTiles * tileHeight; // 144

    const double gameDurationSeconds = 180.0; // 3 minutes
}
