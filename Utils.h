#pragma once

namespace utils {

    double clamp(double value, double min, double max) {
        if (value > max)
            return max;
        if (value < min)
            return min;

        return value;
    }

    double gameBoardOffsetX = 0.0;
    double gameBoardOffsetY = 0.0;

}