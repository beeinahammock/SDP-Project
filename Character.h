#pragma once
#include "FEHLCD.h"
#include "FEHKeyboard.h"
#include "FEHUtility.h"
#include "Utils.h"

class Character {
    private:
        int x=126, y=70;
        const int size=28, speed= 5; // Speed in pixels per s
        // Edges of map
        const int mapLeft = 20;
        const int mapTop = 10;
        const int mapRight = 300;
        const int mapBottom = 178;

    public:
        Character() {
            LCD.SetFontColor(RED);
            LCD.FillRectangle(x, y, size, size);
        }

        // Returns true if the position has changed, false if not (to avoid updating the LCD unncessarily)
        bool move(int dx, int dy) {
            // Character's new position does not go outside the map
            int newX = utils::clamp(x + dx*speed, mapLeft, mapRight - size);
            int newY = utils::clamp(y + dy*speed, mapTop, mapBottom - size);

            if ((newX == x) && (newY == y)) {
                return false;
            }

            //Erase old location
            LCD.SetFontColor(BLACK);
            LCD.FillRectangle(x, y, size, size);
            //Update coordinates and draw new
            x = newX;
            y = newY;
            LCD.SetFontColor(RED);
            LCD.FillRectangle(x, y, size, size);

            return true;
        }
};