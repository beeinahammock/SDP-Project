#pragma once
#include "FEHImages.h"
#include "GameState.h"
#include "Screens.h"
#include "Crop.h"
#include <cmath>
#include <iostream>
#include "FEHLCD.h"

namespace renderer {

    /// @author Erin Kissick
    /// @brief Draws the order card, countdown bar, and nutrient progress dots.
    /// @param order Active order displayed in the card.
    /// @param number Visible order number.
    /// @param x Left edge in screen pixels.
    /// @param y Top edge in screen pixels.
    inline void drawOrderCard(const Order& order, int number, int x, int y) {
        static FEHImage card{"Images/Orders/card.png"};
        static FEHImage lateCard{"Images/Orders/card_filled.png"};

        constexpr int nutrientCount = 5;
        // The sprites and counts use the same order: protein, carbs, fiber, fat, vitamins.
        static FEHImage filledDots[nutrientCount] = {
            "Images/Orders/protein_filled.png",
            "Images/Orders/carbs_filled.png",
            "Images/Orders/fiber_filled.png",
            "Images/Orders/fat_filled.png",
            "Images/Orders/vitamins_filled.png"
        };
        static FEHImage hollowDots[nutrientCount] = {
            "Images/Orders/protein_hollow.png",
            "Images/Orders/carbs_hollow.png",
            "Images/Orders/fiber_hollow.png",
            "Images/Orders/fat_hollow.png",
            "Images/Orders/vitamins_hollow.png"
        };

        // Draw the card background, using a different image if the order is late
        if (order.getTimeLeft() < 0) {
            lateCard.Draw(x, y);
        } else {
            card.Draw(x, y);
        }

        // Draw the order number and points owed above the timer bar.
        int headerY = 18;
        const float fontScale = LCD.GetFontScale();
        LCD.SetFontScale(0.5);
        LCD.SetFontColor(0xF8D56B);
        LCD.WriteAt("#" + std::to_string(number), x + 2, y + headerY);
        LCD.SetFontColor(0xC5D7B5);
        const std::string points = std::to_string(order.getPointsOwed()) + "pt";
        LCD.WriteAt(points, x + 70 - 2 - 6 * static_cast<int>(points.size()), y + headerY);

        // make the timer bar 64 pixels wide, and fill it based on the time fraction
        constexpr int barWidth = 64;
        const double timeFraction = order.getTimeFraction();
        const int fillWidth = static_cast<int>(std::ceil(barWidth * timeFraction));

        LCD.SetFontColor(0x15261E);
        LCD.FillRectangle(x + 4, y + 31, barWidth, 3);
        if (fillWidth > 0) {
            // choose color
            unsigned int barColor = 0xF8D56B;
            if (timeFraction <= 0.25) {
                barColor = 0xF87870; // red
            } else if (timeFraction <= 0.5) {
                barColor = 0xF8A45B; // orange
            }

            LCD.SetFontColor(barColor);
            LCD.FillRectangle(x + 4, y + 31, fillWidth, 3);
        }

        const Nutrients target = order.getNutrients();
        const Nutrients delivered = order.getCurrentNutrients();

        // arrays of num of required and filled dots for each nutrient type
        const int required[nutrientCount] = {
            target.protein, target.carbs, target.fiber, target.fat, target.vitamins
        };
        const int filled[nutrientCount] = {
            delivered.protein, delivered.carbs, delivered.fiber, delivered.fat, delivered.vitamins
        };


        int dotsPerLine = 15;
        // for each nutrient type
        for (int row = 0; row < nutrientCount; ++row) {
            // calculate the y position for this row of dots
            const int rowY = y + 35 + row * 6;
            // for each dot in this row
            for (int dotNum = 0; dotNum < required[row]; ++dotNum) {
                // x pos is the starting x pos + 4 for padding + the dot number mod dotsPerLine * 4 for spacing
                const int dotX = x + 4 + (dotNum % dotsPerLine) * 4;

                int innerRow = dotNum / dotsPerLine; // 0 if dotNum < dotsPerLine, 1 if dotNum >= dotsPerLine
                const int dotY = rowY + innerRow * 2;
                if (filled[row] > dotNum) {
                    filledDots[row].Draw(dotX, dotY);
                } else {
                    hollowDots[row].Draw(dotX, dotY);
                }
            }
        }

        LCD.SetFontScale(fontScale);
        LCD.SetFontColor(BLACK);
    }

    /// @author: Erin Kissick
    /// @brief Draws the grass, soil, seed-bin sidebar, and active order cards.
    /// @param gameState Active GameState object containing the current state of the game
    void drawBoard(GameState gameState) {
        static FEHImage grass{"Images/grass_board.png"};
        static FEHImage dirt{"Images/dirt.png"};
        static FEHImage info{"Images/info.png"};
        static FEHImage trashCan{"Images/trash_can.png"};
        static FEHImage nutrientLegend{"Images/nutrient_legend.png"};

        // Draw the grass, info panel, and dirt tiles
        grass.Draw(utils::gameBoardOffsetX, utils::gameBoardOffsetY);
        info.Draw(0, utils::gameBoardOffsetY);
        for (int y = 0; y < gameState.height; y++) {
            for (int x = 0; x < gameState.width; x++) {
                const int drawX = utils::gameBoardOffsetX + x * utils::tileWidth;
                const int drawY = utils::gameBoardOffsetY + y * utils::tileHeight;
                if (gameState.isDirt[y][x]) {
                    dirt.Draw(drawX, drawY);
                }
            }
        }

        // Draw the trash can and nutrient legend below the game board, and the order cards below that
        const int bottomTileY = utils::gameBoardOffsetY + utils::boardHeightPixels - utils::tileHeight;
        trashCan.Draw(utils::gameBoardOffsetX, bottomTileY);

        const int panelY = utils::gameBoardOffsetY + utils::boardHeightPixels + 2;
        nutrientLegend.Draw(4, panelY);

        // Draw the order cards, numbered 1-3, with their countdown bars and nutrient progress dots
        for (int i = 0; i < 3; i++) {
            const int firstTile = 1 + i * 3;
            const int x = utils::gameBoardOffsetX + firstTile * utils::tileWidth;
            drawOrderCard(gameState.activeOrders[i], i + 1, x, panelY);
        }
    }
    
    /// @author: Erin Kissick
    /// @brief Draws planted crops, their growth and moisture bars, and the seed bins.
    /// @param gameState Active GameState object containing the current state of the game
    void drawCrops(GameState gameState) {
        static FEHImage kale{"Images/kale_plant.png"};
        static FEHImage soybeans{"Images/soybeans_plant.png"};
        static FEHImage potatoes{"Images/potatoes_plant.png"};
        static FEHImage pumpkins{"Images/pumpkins_plant.png"};
        static FEHImage raspberries{"Images/raspberries_plant.png"};
        static FEHImage kaleSprout{"Images/kale_sprout.png"};
        static FEHImage soybeansSprout{"Images/soybeans_sprout.png"};
        static FEHImage potatoesSprout{"Images/potatoes_sprout.png"};
        static FEHImage pumpkinsSprout{"Images/pumpkins_sprout.png"};
        static FEHImage raspberriesSprout{"Images/raspberries_sprout.png"};

        static FEHImage kaleBin{"Images/kale_seed_bin.png"};
        static FEHImage soybeansBin{"Images/soybeans_seed_bin.png"};
        static FEHImage potatoesBin{"Images/potatoes_seed_bin.png"};
        static FEHImage pumpkinsBin{"Images/pumpkins_seed_bin.png"};
        static FEHImage raspberriesBin{"Images/raspberries_seed_bin.png"};

        // for each tile on the game board, draw the crop if there is one, and draw its growth and water bars if it is growing
        for (int y = 0; y < gameState.height; y++) {
            for (int x = 0; x < gameState.width; x++) {
                const int drawX = utils::gameBoardOffsetX + x * utils::tileWidth;
                const int drawY = utils::gameBoardOffsetY + y * utils::tileHeight;
                Crop* crop = gameState.getCrop(x, y);
                if (crop == nullptr) {
                    continue; // no crop planted on this tile move on to the next tile
                }

                const bool growing = crop->getGrowth() < 1.0;
                switch (crop->getItem()) {
                    case Item::KALE:
                        (growing ? kaleSprout : kale).Draw(drawX, drawY);
                        break;
                    case Item::SOYBEANS:
                        (growing ? soybeansSprout : soybeans).Draw(drawX, drawY);
                        break;
                    case Item::POTATOES:
                        (growing ? potatoesSprout : potatoes).Draw(drawX, drawY);
                        break;
                    case Item::PUMPKINS:
                        (growing ? pumpkinsSprout : pumpkins).Draw(drawX, drawY);
                        break;
                    case Item::RASPBERRIES:
                        (growing ? raspberriesSprout : raspberries).Draw(drawX, drawY);
                        break;
                    default:
                        break;
                }

                if (growing) {
                    LCD.SetFontColor(0xF8D56B);
                    LCD.FillRectangle(drawX, drawY + 20, utils::tileWidth * crop->getGrowth(), 4);
                    LCD.SetFontColor(0x76B7DD);
                    const int waterWidth = utils::tileWidth * crop->getWaterFraction(gameState.inGameTime.getNow());
                    LCD.FillRectangle(drawX, drawY + 18, waterWidth, 2);
                    LCD.SetFontColor(BLACK);
                }
            }
        }

        // Draw the seed bins on the left side of the game board, using the item in each bin to determine which sprite to draw
        for (int i = 0; i < 5; i++) {
            switch (gameState.seedBins[i][0]) {
                case Item::KALE_SEEDS:
                    kaleBin.Draw(utils::gameBoardOffsetX, utils::gameBoardOffsetY + i * utils::tileHeight);
                    break;
                case Item::SOYBEAN_SEEDS:
                    soybeansBin.Draw(utils::gameBoardOffsetX, utils::gameBoardOffsetY + i * utils::tileHeight);
                    break;
                case Item::POTATO_SEEDS:
                    potatoesBin.Draw(utils::gameBoardOffsetX, utils::gameBoardOffsetY + i * utils::tileHeight);
                    break;
                case Item::PUMPKIN_SEEDS:
                    pumpkinsBin.Draw(utils::gameBoardOffsetX, utils::gameBoardOffsetY + i * utils::tileHeight);
                    break;
                case Item::RASPBERRY_SEEDS:
                    raspberriesBin.Draw(utils::gameBoardOffsetX, utils::gameBoardOffsetY + i * utils::tileHeight);
                    break;
                default:
                    break;
            }

        }
    }


    /// @author: Erin Kissick
    /// @brief Draws the shadows on the game board. Shadows are semi transparent so they can be drawn on top of everything else
    /// @param gameState Active GameState object containing the current state of the game
    void drawShadows(GameState gameState) {
        static FEHImage shadow{"Images/shadow.png"};
        for (int y = 0; y < gameState.height; y++) {
            for (int x = 0; x < gameState.width; x++) {
                const int drawX = utils::gameBoardOffsetX + x * utils::tileWidth;
                const int drawY = utils::gameBoardOffsetY + y * utils::tileHeight;
                if (gameState.sunLevels[y][x] < 2) {
                    shadow.Draw(drawX, drawY);
                }
                if (gameState.sunLevels[y][x] < 1) {
                    shadow.Draw(drawX, drawY);
                }
            }
        }
    }

}
