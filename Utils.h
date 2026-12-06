#pragma once
#include "FEHLCD.h"
#include "FEHRandom.h"
#include <cstring>

namespace utils {

    inline double clamp(double value, double min, double max) {
        if (value > max)
            return max;
        if (value < min)
            return min;

        return value;
    }

    inline int clamp(int value, int min, int max) {
        if (value > max)
            return max;
        if (value < min)
            return min;

        return value;
    }

    inline void writeCentered(const char* text, int centerX, int centerY, float scale = 1.0) {
        LCD.SetFontScale(scale);

        int width = strlen(text) * 12 * scale;
        int height = 17 * scale;

        LCD.WriteAt(text, centerX - width/2, centerY - height/2);

        LCD.SetFontScale(1.0);
    }

    inline void writeCentered(const std::string& text, int centerX, int centerY, float scale = 1.0) {
        writeCentered(text.c_str(), centerX, centerY, scale);
    }

    inline int randomInt(int min, int max) {
        return min + Random.RandInt() % (max - min + 1);
    }

    const int gameBoardOffsetX = 56;
    const int gameBoardOffsetY = 24;

    const int tileWidth = 24;
    const int tileHeight = 24;

    const int boardWidthTiles = 11;
    const int boardHeightTiles = 6;

    const int boardWidthPixels = boardWidthTiles * tileWidth; // 264
    const int boardHeightPixels = boardHeightTiles * tileHeight; // 144

    constexpr int firstOrderTile = 1;
    constexpr int orderWidthTiles = 3;
    constexpr int orderCount = 3;

    const double gameDurationSeconds = 180.0; // 3 minutes
}
