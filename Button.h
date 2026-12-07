#pragma once
#include "Utils.h"

/// @author Erin Kissick
/// @brief A rectangular menu control with a centered label and a click area.
class Button {
    private:
        int x, y, width, height;
        std::string text;
        double textSize;
        unsigned int backgroundColor;
        unsigned int fontColor;
    public:
        static constexpr unsigned int gold = 0xF8D56B;

        /// @author Erin Kissick
        /// @brief Creates a button with the supplied bounds and style.
        /// @param x Left edge in screen pixels.
        /// @param y Top edge in screen pixels.
        /// @param width Button width in pixels.
        /// @param height Button height in pixels.
        /// @param text Button label.
        /// @param textSize Font scale for the label.
        /// @param backgroundColor Fill color.
        /// @param fontColor Color for the label and border.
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

        /// @author Erin Kissick
        /// @brief Draws the fill, border, and centered label.
        void draw() {
            LCD.SetFontColor(backgroundColor);
            LCD.FillRectangle(x, y, width, height);
            LCD.SetFontColor(fontColor);
            LCD.DrawRectangle(x, y, width, height);
            // LCD text has extra padding above the visible glyphs.
            utils::writeCentered(text.c_str(), x + width / 2, y + height / 2 - 2, textSize);
        }

        /// @author Mack Mirosh
        /// @param clickX Horizontal mouse or touch coordinate in screen pixels.
        /// @param clickY Vertical mouse or touch coordinate in screen pixels.
        /// @return True if the coordinates fall inside the button bounds.
        bool isClicked(int clickX, int clickY) {
            return (clickX >= x && clickX <= x + width && clickY >= y && clickY <= y + height);
        }
};
