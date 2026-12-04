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

        grass.Draw(46, 24);
        for (int y = 0; y < gameState.height; y++) {
            for (int x = 0; x < gameState.width; x++) {
                if (gameState.isDirt[y][x]) {
                    dirt.Draw(46 + x * 24, 24 + y * 24);
                }
            }
        }
    }
    
    /// @author: Erin Kissick
    /// @brief Draws the game board
    /// @param gameState Active GameState object containing the current state of the game
    void drawCrops(GameState gameState) {
        static FEHImage kale{"Images/kale.png"};
        static FEHImage soybeans{"Images/soybeans.png"};
        static FEHImage potatoes{"Images/potatoes.png"};
        static FEHImage pumpkins{"Images/pumpkins.png"};
        static FEHImage raspberries{"Images/raspberries.png"};
        static FEHImage sprout{"Images/plantSprout.png"};


        for (int y = 0; y < gameState.height; y++) {
            for (int x = 0; x < gameState.width; x++) {
                Crop* crop = gameState.getCrop(x, y);
                if (crop != nullptr) {
                    if (crop->getGrowth() < 1.0) {
                        sprout.Draw(46 + x * 24, 24 + y * 24);
                        LCD.FillRectangle(46 + x * 24, 24 + y * 24 + 20, 24 * crop->getGrowth(), 4);
                    } else {
                        switch (crop->getItem()) {
                            case Item::KALE:
                                kale.Draw(46 + x * 24, 24 + y * 24);
                                break;
                            case Item::SOYBEANS:
                                soybeans.Draw(46 + x * 24, 24 + y * 24);
                                break;
                            case Item::POTATOES:
                                potatoes.Draw(46 + x * 24, 24 + y * 24);
                                break;
                            case Item::PUMPKINS:
                                pumpkins.Draw(46 + x * 24, 24 + y * 24);
                                break;
                            case Item::RASPBERRIES:
                                raspberries.Draw(46 + x * 24, 24 + y * 24);
                                break;
                            default:
                                break;
                        }
                    }
                } else {
                    std::cout << "No crop at position\n";
                }
            }
        }

        for (int i = 0; i < 5; i++) {
            switch (gameState.seedBins[i][0]) {
                case Item::KALE_SEEDS:
                    kale.Draw(46 + 0 * 24, 24 + i * 24);
                    break;
                case Item::SOYBEAN_SEEDS:
                    soybeans.Draw(46 + 0 * 24, 24 + i * 24);
                    break;
                case Item::POTATO_SEEDS:
                    potatoes.Draw(46 + 0 * 24, 24 + i * 24);
                    break;
                case Item::PUMPKIN_SEEDS:
                    pumpkins.Draw(46 + 0 * 24, 24 + i * 24);
                    break;
                case Item::RASPBERRY_SEEDS:
                    raspberries.Draw(46 + 0 * 24, 24 + i * 24);
                    break;
                default:
                    std::cout << "Drawing nothin\n";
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
                if (gameState.sunLevels[y][x] < 2) {
                    shadow.Draw(46 + x * 24, 24 + y * 24);
                }
                if (gameState.sunLevels[y][x] < 1) {
                    shadow.Draw(46 + x * 24, 24 + y * 24);
                }
            }
        }
    }

}