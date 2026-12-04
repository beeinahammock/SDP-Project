#pragma once
#include "FEHImages.h"
#include "GameState.h"
#include "Screens.h"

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