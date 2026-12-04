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

    ScreenState currentScreen = HOME;

    // Home screen buttons
    Button startButton(110, 105, 100, 25, "Start!");
    Button statsButton(110, 135, 100, 25, "Stats");
    Button creditsButton(110, 165, 100, 25, "Credits");
    Button rulesButton(110, 195, 100, 25, "Rules");

    // Shared buttons
    Button backButton(10, 10, 70, 30, "Back");

    inline void displayHomeScreen() {
        LCD.Clear();
        LCD.SetBackgroundColor(BLACK);

        background.Draw(0, 0);

        LCD.SetFontColor(WHITE);

        utils::writeCentered("Welcome to the Game!", 160, 70, 1.0);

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
        LCD.Clear();
        LCD.SetFontColor(WHITE);

        utils::writeCentered("Instructions", 210, 20, 1.0);
        utils::writeCentered("you are a gardener and your plants grow super fast!",
                             160, 100, 0.5);
        utils::writeCentered("care for plants by watering and fertilizing them.",
                             160, 120, 0.5);
        utils::writeCentered("harvest them when they are ready to score points!",
                             160, 140, 0.5);
        utils::writeCentered("use WASD to move, q to water, e to plant,",
                             160, 160, 0.5);
        utils::writeCentered("r to fertilize, and f to harvest. Good luck!",
                             160, 180, 0.5);

        backButton.draw();
    }


    inline void displayStatsScreen() {
        int placeholder = 1000;

        LCD.Clear();
        LCD.SetFontColor(WHITE);

        utils::writeCentered("Stats", 210, 20, 1.0);

        std::string scoreText = "High Score: " + std::to_string(placeholder);
        utils::writeCentered(scoreText.c_str(), 160, 120, 0.5);

        backButton.draw();
    }


    inline void startGame() {
        LCD.Clear();
        GameState game = GameState();
        while (game.inGameTime.getTimeLeft() > 0) { // Replace condition with when the timer is up
            game.update();
            bool can_move = false;
            background.Draw(0, 0);

            renderer::drawBoard(game);
            renderer::drawCrops(game);
            // Draw timer
            char timerText[6];
            game.inGameTime.formatTime(game.inGameTime.getTimeLeft(), timerText);
            LCD.SetFontScale(0.5);
            LCD.WriteAt(timerText, 46, 10);
            LCD.SetFontScale(1);

            int oldx = game.player.getPosition().getXCoord();
            int oldy = game.player.getPosition().getYCoord();

            if (Keyboard.isPressed(KEY_Q)) {
                game.waterCrop();
            }

            if (Keyboard.isPressed(KEY_E)) {
                game.performAction();
            }

            if (Keyboard.isPressed(KEY_W)) {
                game.player.move(0,-1);
            } 
            
            if (Keyboard.isPressed(KEY_A)) {
                game.player.move(-1,0);
            } 
            
            if (Keyboard.isPressed(KEY_S)) {
                game.player.move(0,1);
            } 
            
            if (Keyboard.isPressed(KEY_D)) {
                game.player.move(1,0);
            } 

            if (game.player.getPosition().getXCoord() == oldx || game.player.getPosition().getYCoord() == oldy) {
                game.player.updateSprite(game.player.orientation);
                // ^ Every other action key will need to run this to draw the character
            }

            utils::writeCentered("Held item: " + items::itemToString(game.player.getHeldItem()), 160, 10, 0.5);

            renderer::drawShadows(game);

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