#pragma once
#include "Utils.h"

class Button {
    private:
        int x, y, width, height;
        std::string text;
        double textSize;
        unsigned int backgroundColor;
        unsigned int fontColor;
    public:
        static constexpr unsigned int gold = 0xF8D56B;

        Button(int x, int y, int width, int height, 
            const char* text = "", 
            double textSize = 1.0, 
            unsigned int backgroundColor = 0x324A38,
            unsigned int fontColor = gold):
                x(x), y(y), width(width), height(height), 
                text(text), 
                textSize(textSize), 
                backgroundColor(backgroundColor), 
                fontColor(fontColor) 
        {}

        void draw() {
            LCD.SetFontColor(backgroundColor);
            LCD.FillRectangle(x, y, width, height);
            LCD.SetFontColor(fontColor);
            LCD.DrawRectangle(x, y, width, height);
            // LCD text has extra padding above the visible glyphs.
            utils::writeCentered(text.c_str(), x + width / 2, y + height / 2 - 2, textSize);
        }

        /// @author Mack Mirosh
        bool isClicked(int clickX, int clickY) {
            return (clickX >= x && clickX <= x + width && clickY >= y && clickY <= y + height);
        }
};
