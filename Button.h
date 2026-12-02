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
        Button(int x, int y, int width, int height, 
            const char* text = "", 
            double textSize = 1.0, 
            unsigned int backgroundColor = WHITE, 
            unsigned int fontColor = BLACK): 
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
            utils::writeCentered(text.c_str(), x + width / 2, y + height / 2, textSize);
        }

        bool isClicked(int clickX, int clickY) {
            return (clickX >= x && clickX <= x + width && clickY >= y && clickY <= y + height);
        }
};