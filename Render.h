#pragma once
#include "FEHImages.h"
#include "GameState.h"
#include "Screens.h"
#include "Crop.h"
#include <iostream>
#include "FEHLCD.h"

namespace renderer {

    /// @author: Erin Kissick
    /// @brief Draws the game board
    /// @param gameState Active GameState object containing the current state of the game
    void drawBoard(GameState gameState) {
        static FEHImage grass{"Images/grass_board.png"};
        static FEHImage dirt{"Images/dirt.png"};
        static FEHImage info{"Images/info.png"};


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

        for (int i = 0; i < 3; i++) {
            Order order = gameState.activeOrders[i];
            int y = utils::gameBoardOffsetY + utils::boardHeightPixels;
            int x = utils::gameBoardOffsetX + (1 + i * 3) * utils::tileWidth;
            LCD.SetFontColor(WHITE);
            LCD.FillRectangle(x, y, 24*3, 24*2);
            LCD.SetFontColor(BLACK);
            LCD.DrawRectangle(x, y, 24 * 3, 24 * 2);
            LCD.SetFontScale(0.5);
            LCD.WriteAt("Order " + std::to_string(i + 1), x + 2, y + 2);
            LCD.WriteAt("Time: " + std::to_string((int)order.getTimeLeft()), x + 2, y + 12);
            LCD.WriteAt("Points: " + std::to_string(order.getPointsOwed()), x + 2, y + 22);
            LCD.WriteAt("" + std::to_string(order.getCurrentNutrients().protein) + "/" + std::to_string(order.getNutrients().protein) + " " +
                std::to_string(order.getCurrentNutrients().carbs) + "/" + std::to_string(order.getNutrients().carbs) + " " +
                std::to_string(order.getCurrentNutrients().fiber) + "/" + std::to_string(order.getNutrients().fiber) + " ", x + 2, y + 32);
            LCD.WriteAt("" + std::to_string(order.getCurrentNutrients().fat) + "/" + std::to_string(order.getNutrients().fat) + " " +
                std::to_string(order.getCurrentNutrients().vitamins) + "/" + std::to_string(order.getNutrients().vitamins) + " ",
                x + 2, y + 32 + 20);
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
                } else {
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
