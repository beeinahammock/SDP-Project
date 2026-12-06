#pragma once
#include "FEHImages.h"
#include "GameState.h"
#include "Screens.h"
#include "Crop.h"
#include <iostream>
#include "FEHLCD.h"

namespace renderer {

    inline void drawOrderCard(const Order& order, int number, int x, int y) {
        static FEHImage card{"Images/Orders/card.png"};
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

        constexpr int headerY = 22;
        card.Draw(x, y);

        // draw the order number, time left, and points owed
        const float fontScale = LCD.GetFontScale();
        LCD.SetFontScale(0.5);
        LCD.SetFontColor(0xF8D56B);
        LCD.WriteAt("#" + std::to_string(number), x + 2, y + headerY);
        const int seconds = static_cast<int>(order.getTimeLeft());
        const std::string timer = std::to_string(seconds > 0 ? seconds : 0) + "s";
        LCD.WriteAt(timer, x + 24 + 3 - 3 * static_cast<int>(timer.size()), y + headerY);
        LCD.SetFontColor(0xC5D7B5);
        const std::string points = std::to_string(order.getPointsOwed()) + "pt";
        LCD.WriteAt(points, x + 70 - 2 - 6 * static_cast<int>(points.size()), y + headerY);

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
    /// @brief Draws the game board
    /// @param gameState Active GameState object containing the current state of the game
    void drawBoard(GameState gameState) {
        static FEHImage grass{"Images/grass_board.png"};
        static FEHImage dirt{"Images/dirt.png"};
        static FEHImage info{"Images/info.png"};
        static FEHImage trashCan{"Images/trash_can.png"};
        static FEHImage nutrientLegend{"Images/nutrient_legend.png"};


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

        const int bottomTileY = utils::gameBoardOffsetY + utils::boardHeightPixels - utils::tileHeight;
        trashCan.Draw(utils::gameBoardOffsetX, bottomTileY);

        const int panelY = utils::gameBoardOffsetY + utils::boardHeightPixels + 2;
        nutrientLegend.Draw(4, panelY);

        for (int i = 0; i < utils::orderCount; i++) {
            const int firstTile = utils::firstOrderTile + i * utils::orderWidthTiles;
            const int x = utils::gameBoardOffsetX + firstTile * utils::tileWidth;
            drawOrderCard(gameState.activeOrders[i], i + 1, x, panelY);
        }
    }
    
    /// @author: Erin Kissick
    /// @brief Draws the game board
    /// @param gameState Active GameState object containing the current state of the game
    void drawCrops(GameState gameState) {
        static FEHImage kale{"Images/kale_plant.png"};
        static FEHImage soybeans{"Images/soybeans_plant.png"};
        static FEHImage potatoes{"Images/potatoes_plant.png"};
        static FEHImage pumpkins{"Images/pumpkins_plant.png"};
        static FEHImage raspberries{"Images/raspberries_plant.png"};
        static FEHImage sprout{"Images/plantSprout.png"};

        static FEHImage kaleBin{"Images/kale_seed_bin.png"};
        static FEHImage soybeansBin{"Images/soybeans_seed_bin.png"};
        static FEHImage potatoesBin{"Images/potatoes_seed_bin.png"};
        static FEHImage pumpkinsBin{"Images/pumpkins_seed_bin.png"};
        static FEHImage raspberriesBin{"Images/raspberries_seed_bin.png"};

        for (int y = 0; y < gameState.height; y++) {
            for (int x = 0; x < gameState.width; x++) {
                const int drawX = utils::gameBoardOffsetX + x * utils::tileWidth;
                const int drawY = utils::gameBoardOffsetY + y * utils::tileHeight;
                Crop* crop = gameState.getCrop(x, y);
                if (crop != nullptr) {
                    if (crop->getGrowth() < 1.0) {
                        sprout.Draw(drawX, drawY);
                        LCD.SetFontColor(WHITE);
                        LCD.FillRectangle(drawX, drawY + 20, utils::tileWidth * crop->getGrowth(), 4);
                        LCD.SetFontColor(BLUE);
                        const int waterWidth = utils::tileWidth * crop->getWaterFraction(gameState.inGameTime.getNow());
                        LCD.FillRectangle(drawX, drawY + 18, waterWidth, 2);
                        LCD.SetFontColor(BLACK);
                    } else {
                        switch (crop->getItem()) {
                            case Item::KALE:
                                kale.Draw(drawX, drawY);
                                break;
                            case Item::SOYBEANS:
                                soybeans.Draw(drawX, drawY);
                                break;
                            case Item::POTATOES:
                                potatoes.Draw(drawX, drawY);
                                break;
                            case Item::PUMPKINS:
                                pumpkins.Draw(drawX, drawY);
                                break;
                            case Item::RASPBERRIES:
                                raspberries.Draw(drawX, drawY);
                                break;
                            default:
                                break;
                        }
                    }
                }
            }
        }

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
