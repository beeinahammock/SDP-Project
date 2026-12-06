#pragma once

#include "FEHLCD.h"
#include "FEHKeyboard.h"
#include "Utils.h"
#include "Button.h"
#include <string>
#include "Character.h"
#include "Render.h"

namespace screens {

    enum ScreenState {
        HOME,
        CREDITS,
        RULES,
        STATS,
        GAME
    };
    
    static FEHImage background{"Images/background.png"};
    static FEHImage welcomePanel{"Images/welcome_panel.png"};
    static FEHImage countdownPanel{"Images/countdown_panel.png"};
    static FEHImage scorePanel{"Images/score_panel.png"};

    ScreenState currentScreen = HOME;

    int highScore = 0;

    // Home screen buttons
    constexpr unsigned int homeButtonGreen = 0x3C6545;
    Button startButton(110, 105, 100, 25, "Start!", 1.0, homeButtonGreen);
    Button statsButton(110, 135, 100, 25, "Stats", 1.0, homeButtonGreen);
    Button creditsButton(110, 165, 100, 25, "Credits", 1.0, homeButtonGreen);
    Button rulesButton(110, 195, 100, 25, "Rules", 1.0, homeButtonGreen);

    // Shared buttons
    Button backButton(10, 10, 58, 16, "Back", 0.5);
    Button gameBackButton(10, 4, 58, 16, "Back", 0.5);

    inline void displayHomeScreen() {
        LCD.Clear();
        LCD.SetBackgroundColor(BLACK);

        background.Draw(0, 0);
        welcomePanel.Draw(22, 51);

        LCD.SetFontColor(Button::gold);

        utils::writeCentered("Welcome to Overgrown!", 160, 70, 1.0);

        startButton.draw();
        statsButton.draw();
        creditsButton.draw();
        rulesButton.draw();
    }


    inline void displayCreditsScreen() {
        LCD.Clear();
        LCD.SetFontColor(WHITE);

        utils::writeCentered("Credits", 210, 20, 1.0);
        utils::writeCentered("Game developed by: Erin Kissick and Mack Mirosh",
                             160, 120, 0.5);

        backButton.draw();
    }


    inline void displayRulesScreen() {
        static FEHImage instructions{"Images/instructions.png"};
        LCD.Clear();
        instructions.Draw(0, 0);
        backButton.draw();
    }


    inline void displayStatsScreen() {
        LCD.Clear();
        LCD.SetFontColor(WHITE);

        utils::writeCentered("Stats", 210, 20, 1.0);

        std::string scoreText = "High Score: " + std::to_string(highScore);
        utils::writeCentered(scoreText.c_str(), 160, 120, 0.5);

        backButton.draw();
    }


    inline void startGame() {
        LCD.Clear();
        GameState game = GameState();
        while (game.inGameTime.getTimeLeft() > 0) { // Replace condition with when the timer is up
            int clickX = 0, clickY = 0;
            if (LCD.Touch(&clickX, &clickY, false) && gameBackButton.isClicked(clickX, clickY)) {
                break;
            }

            game.update();

            if (game.currentPoints > highScore) {
                highScore = game.currentPoints;
            }

            bool can_move = false;
            background.Draw(0, 0);

            renderer::drawBoard(game);
            renderer::drawCrops(game);
            
            // draw the countdown and score backdrop panels
            countdownPanel.Draw(utils::gameBoardOffsetX + 50 - 16, 4);
            scorePanel.Draw(252, 4);

            // Set font color and scale for the timer and score
            LCD.SetFontColor(0xF8D56B);
            LCD.SetFontScale(0.5);

            // Draw timer
            char timerText[6];
            game.inGameTime.formatTime(game.inGameTime.getTimeLeft(), timerText);
            LCD.WriteAt(timerText, utils::gameBoardOffsetX + 50, 6);

            // Draw score
            LCD.WriteAt(game.currentPoints, 272, 6);

            // reset font color and scale
            LCD.SetFontColor(BLACK);
            LCD.SetFontScale(1);

            int oldx = game.player.getPosition().getXCoord();
            int oldy = game.player.getPosition().getYCoord();

            if (Keyboard.isPressed(KEY_Q)) {
                game.waterCrop();
            }

            if (Keyboard.isPressed(KEY_E)) {
                game.performAction();
            }

            game.player.checkForMovement(Keyboard.isPressed(KEY_W),
            Keyboard.isPressed(KEY_A),
            Keyboard.isPressed(KEY_S),
            Keyboard.isPressed(KEY_D),
            Keyboard.isPressed({KEY_W, KEY_A}),
            Keyboard.isPressed({KEY_W, KEY_D}),
            Keyboard.isPressed({KEY_S, KEY_A}),
            Keyboard.isPressed({KEY_S, KEY_D}));

            // Draws the character sprite from last frame if player does not move
            if (game.player.getPosition().getXCoord() == oldx && game.player.getPosition().getYCoord() == oldy && !Keyboard.areAnyPressed()) {
                game.player.updateSprite(game.player.orientation);
            }

            utils::writeCentered("Held item: " + items::itemToString(game.player.getHeldItem()), 168, 10, 0.5);
            
            renderer::drawShadows(game);
            gameBackButton.draw();

            LCD.Update();
            
            Sleep(10);
        }

        currentScreen = HOME;
    }

    inline void handleClick(int clickX, int clickY) {
    if (currentScreen == HOME) {
        if (startButton.isClicked(clickX, clickY)) {
            currentScreen = GAME;
        } else if (statsButton.isClicked(clickX, clickY)) {
            currentScreen = STATS;
        } else if (creditsButton.isClicked(clickX, clickY)) {
            currentScreen = CREDITS;
        } else if (rulesButton.isClicked(clickX, clickY)) {
            currentScreen = RULES;
        }
    } else {
        if (backButton.isClicked(clickX, clickY)) {
            currentScreen = HOME;
        }
    }
}

}
