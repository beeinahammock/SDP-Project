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

    inline void writeCentered(const char* text, int centerX, int centerY,
                   float scale = 1.0) {
    LCD.SetFontScale(scale);

    int width = strlen(text) * 12 * scale;
    int height = 17 * scale;

    LCD.WriteAt(text, centerX - width/2, centerY - height/2);

    LCD.SetFontScale(1.0);
    }

    inline int randomInt(int min, int max) {
        return min + Random.RandInt() % (max - min + 1);
    }

    // double gameBoardOffsetX = 0.0;
    // double gameBoardOffsetY = 0.0;

}