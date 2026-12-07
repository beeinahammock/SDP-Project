#pragma once

#include "FEHLCD.h"
#include "FEHKeyboard.h"
#include "Utils.h"
#include "Button.h"
#include "Leaderboard.h"
#include <cctype>
#include <string>
#include "Character.h"
#include "Render.h"

namespace screens {

    /// @author Erin Kissick
    /// @brief Identifies which screen is active in the main loop.
    enum ScreenState {
        HOME,
        CREDITS,
        RULES,
        STATS,
        GAME,
        RESULTS
    };
    
    // background and panel images for the screens
    static FEHImage background{"Images/background.png"};
    static FEHImage welcomePanel{"Images/welcome_panel.png"};
    static FEHImage countdownPanel{"Images/countdown_panel.png"};
    static FEHImage scorePanel{"Images/score_panel.png"};

    /// @brief The current screen state, which determines what is drawn and how input is handled.
    ScreenState currentScreen = HOME;

    /// @brief The leaderboard, which was loaded from a local file gets updated with qualifying scores.
    Leaderboard leaderboard;
    /// @brief The highest score saved in the leaderboard, displayed on the results screen.
    int highScore = 0;
    // last round's final score, displayed on the results screen
    int finalScore = 0;
    // stores the initials entered in the results screen, which are saved to the leaderboard if valid
    std::string scoreInitials;
    /// True if the last attempt to save a score failed, which is displayed on the results screen.
    bool scoreSaveFailed = false;

    // Home screen buttons
    const unsigned int homeButtonGreen = 0x3C6545;
    Button startButton(110, 105, 100, 25, "Start!", 1.0, homeButtonGreen);
    Button statsButton(110, 135, 100, 25, "Scores", 1.0, homeButtonGreen);
    Button creditsButton(110, 165, 100, 25, "Credits", 1.0, homeButtonGreen);
    Button rulesButton(110, 195, 100, 25, "Rules", 1.0, homeButtonGreen);

    // Shared buttons
    Button backButton(10, 10, 58, 16, "Back", 0.5);
    Button gameBackButton(10, 4, 58, 16, "Back", 0.5);

    /// @author Erin Kissick
    /// @brief Draws the welcome panel and main menu buttons.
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

    /// @author Erin Kissick
    /// @brief Draws the developer credits and Back button.
    inline void displayCreditsScreen() {
        LCD.Clear();
        background.Draw(0, 0);

        LCD.SetFontColor(0x22372D);
        LCD.FillRectangle(210 - 50, 20 - 25/2 + 2, 100, 25);
        LCD.FillRectangle(160 - 300/2, 120 - 20/2 + 2, 300, 20);

        LCD.SetFontColor(Button::gold);

        LCD.DrawRectangle(210 - 50, 20 - 25/2 + 2, 100, 25);
        LCD.DrawRectangle(160 - 300/2, 120 - 20/2 + 2, 300, 20);
        utils::writeCentered("Credits", 210, 20, 1.0);
        utils::writeCentered("Game developed by: Erin Kissick and Mack Mirosh", 160, 120, 0.5);
        backButton.draw();
    }



    /// @author Erin Kissick
    /// @brief Draws the instructions sprite and Back button.
    inline void displayRulesScreen() {
        static FEHImage instructions{"Images/instructions.png"};
        LCD.Clear();
        instructions.Draw(0, 0);
        backButton.draw();
    }


    /// @author Erin Kissick
    /// @brief Displays the saved leaderboard, from highest to lowest score.
    inline void displayStatsScreen() {
        background.Draw(0, 0);

        // Draw the leaderboard panel and title
        LCD.SetFontColor(0x22372D);
        LCD.FillRectangle(48, 38, 224, 164);
        LCD.SetFontColor(Button::gold);
        LCD.DrawRectangle(48, 38, 224, 164);
        utils::writeCentered("Leaderboard", 160, 56);
        LCD.DrawHorizontalLine(71, 59, 260);

        // Draw the leaderboard entries
        if (leaderboard.entryCount() == 0) {
            utils::writeCentered("No scores yet", 160, 118, 0.5);
        }
        for (int i = 0; i < leaderboard.entryCount(); ++i) {
            const ScoreEntry& score = leaderboard.entry(i);
            const int y = 87 + i * 23; // vertical spacing between entries
            LCD.SetFontColor(i == 0 ? Button::gold : 0xE2E8CC); // if first place, use gold, otherwise use light green
            utils::writeCentered(std::to_string(i + 1), 76, y, 0.5); // draw the rank
            utils::writeCentered(score.initials, 132, y); // draw the initials
            utils::writeCentered(std::to_string(score.points), 217, y); // draw the score
        }

        backButton.draw();
    }

    /// @author Erin Kissick
    /// @brief Displays the final score and accepts initials for a qualifying round.
    inline void displayResultsScreen() {
        static FEHImage results{"Images/results.png"};

        results.Draw(0, 0);
        LCD.SetFontColor(Button::gold);
        utils::writeCentered(std::to_string(finalScore), 225, 137);
        utils::writeCentered(std::to_string(highScore), 225, 174);

        if (leaderboard.qualifies(finalScore)) {
            const int key = std::toupper(static_cast<unsigned char>(Keyboard.lastChar())); // convert last input to uppercase

            if (key >= 'A' && key <= 'Z' && scoreInitials.size() < 3) {
                scoreInitials += static_cast<char>(key); // append the character if it's a letter and we have less than 3 initials currently
            } else if (key == '\b' && !scoreInitials.empty()) {
                scoreInitials.pop_back(); // remove last character if backspace is pressed
            } else if ((key == '\n' || key == '\r') && !scoreInitials.empty()) { // if Enter is pressed and we have at least one initial, save the score with initials
                if (leaderboard.saveScore(scoreInitials, finalScore)) { // attempt to save the score 
                    currentScreen = STATS;
                    return;
                } // if saving fails, set the flag to true to display an error message and dont end the screen yet
                scoreSaveFailed = true;
            }

            LCD.SetFontColor(0x22372D);
            LCD.FillRectangle(39, 209, 242, 24);
            LCD.SetFontColor(Button::gold);
            LCD.DrawRectangle(39, 209, 242, 24);

            // display what is currently typed, fill the remaining slots with underscores
            const std::string slots = scoreInitials + std::string(3 - scoreInitials.size(), '_');
            utils::writeCentered("Enter initials  " + slots, 160, 214, 0.5);
            utils::writeCentered(scoreSaveFailed ? "Save failed. Enter to retry." : "Enter to save", 160, 225, 0.5);
        }

        backButton.draw();
    }


    /// @author Erin Kissick and Mack Mirosh
    /// @brief Runs a round until time runs out or the player presses Back.
    inline void startGame() {
        LCD.Clear();
        GameState game = GameState();
        while (game.inGameTime.getTimeLeft() > 0) {
            int clickX = 0, clickY = 0;
            if (LCD.Touch(&clickX, &clickY, false) && gameBackButton.isClicked(clickX, clickY)) {
                currentScreen = HOME;
                return;
            }

            game.update();

            if (game.currentPoints > highScore) {
                highScore = game.currentPoints;
            }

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

            if (Keyboard.isPressed(KEY_Q) || Keyboard.isPressed(KEY_J)) {
                game.waterCrop();
            }

            if (Keyboard.isPressed(KEY_E) || Keyboard.isPressed(KEY_K)) {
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

            renderer::drawShadows(game);
            gameBackButton.draw();

            LCD.Update();
            
            Sleep(3);
        }

        finalScore = game.currentPoints;
        scoreInitials.clear();
        scoreSaveFailed = false;
        Keyboard.lastChar();
        currentScreen = RESULTS;
    }

    /// @author Erin Kissick
    /// @brief Handles navigation clicks outside the active round.
    /// @param clickX Horizontal click coordinate in screen pixels.
    /// @param clickY Vertical click coordinate in screen pixels.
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
