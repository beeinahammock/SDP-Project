#include "FEHLCD.h"
#include <iostream>
#include <chrono>
#include <cstring>
#include <string>

using namespace std;

void writeCentered(const char* text, int centerX, int centerY) {
    int width = strlen(text) * 12;
    int height = 17;

    LCD.WriteAt(text, centerX - width/2, centerY - height/2);
}

void writeCentered(const char* text, int centerX, int centerY,
                   float scale = 1.0) {
    LCD.SetFontScale(scale);

    int width = strlen(text) * 12 * scale;
    int height = 17 * scale;

    LCD.WriteAt(text, centerX - width/2, centerY - height/2);

    LCD.SetFontScale(1.0);
}

void createBackButton(int x, int y, int width, int height) {
    LCD.SetFontColor(WHITE);
    LCD.FillRectangle(x, y, width, height);
    LCD.SetFontColor(BLACK);
    LCD.SetFontScale(1.0);
    writeCentered("Back", x + width/2, y + height/2, 1.0);
}

void createBackButton() {
    createBackButton(10, 10, 70, 30);
}


void displayHomeScreen() {
    // LCD_HEIGHT // 240
    // LCD_WIDTH // 320
    int clickX=0,clickY=0,buttonX=320/2 - 100/2,buttonWidth=100,buttonHeight=25;
    int creditsY=(240/2 + 15) + 30;
    int rulesY=(240/2 + 45) + 30;
    int statsY=(240/2 - 15) + 30;
    int startY=(240/2 - 45) + 30;
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(1.0);
    LCD.WriteAt("Welcome to the Game!", 320/2 - 100/2 - 70, 240/2 - 50);

    LCD.SetBackgroundColor(BLACK); // Set background color to green

    // LCD.FillRectangle(320/2 - 100/2, 240/2 + 25, 100, 25);
    LCD.SetFontColor(WHITE);
    LCD.FillRectangle(buttonX, creditsY, buttonWidth, buttonHeight);
    LCD.FillRectangle(buttonX, rulesY, buttonWidth, buttonHeight); 
    LCD.FillRectangle(buttonX, statsY, buttonWidth, buttonHeight); 
    LCD.FillRectangle(buttonX, startY, buttonWidth, buttonHeight); 

    LCD.SetFontColor(BLACK);
    LCD.WriteAt("Credits", 320/2 - 100/2 + 25 - 15, (240/2 + 15) + 30 + 5);
    LCD.WriteAt("Rules", 320/2 - 100/2 + 20, (240/2 + 45) + 30 + 5);
    LCD.WriteAt("Stats", 320/2 - 100/2 + 30 - 10, (240/2 - 15) + 30 + 5);
    LCD.WriteAt("Start!", 320/2 - 100/2 + 30 - 13, (240/2 - 45) + 30 + 5);

    while (1) {
        if (LCD.Touch(&clickX, &clickY)) {
            // Credits
            if ((buttonX <= clickX && clickX <= (buttonX+buttonWidth)) && (creditsY <= clickY && clickY <= (creditsY+buttonHeight))) {

            }
            // Rules
            if ((buttonX <= clickX && clickX <= (buttonX+buttonWidth)) && (rulesY <= clickY && clickY <= (rulesY+buttonHeight))) {

            }
            // Stats
            if ((buttonX <= clickX && clickX <= (buttonX+buttonWidth)) && (statsY <= clickY && clickY <= (statsY+buttonHeight))) {
                
            }
            // Start
            if ((buttonX <= clickX && clickX <= (buttonX+buttonWidth)) && (startY <= clickY && clickY <= (startY+buttonHeight))) {
                //InGameTime();
            }
        }
    }
}

void displayCreditsScreen() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(1.0);
    writeCentered("Credits", 320/2 + 50, 20, 1.0);
    writeCentered("Game developed by: Erin Kissick and Mack Mirosh\n", 320/2, 240/2, 0.5);

    createBackButton();
}


void displayRulesScreen() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    writeCentered("Instructions", 320/2 + 50, 20, 1.0);
    writeCentered("you are a gardener and your plants grow super fast!\n", 320/2, 240/2 - 20, 0.5);
    writeCentered("care for plants by watering and fertilizing them.\n", 320/2, 240/2, 0.5);
    writeCentered("harvest them when they are ready to score points!\n", 320/2, 240/2 + 20, 0.5);
    writeCentered("use WASD to move, q to water, e to plant,\n", 320/2, 240/2 + 40, 0.5);
    writeCentered("r to fertilize, and f to harvest. Good luck!\n", 320/2, 240/2 + 60, 0.5);

    createBackButton();
}


void displayStatsScreen() {
    int placeholder = 1000;
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    writeCentered("Stats", 320/2 + 50, 20, 1.0);
    string scoreText = "High Score: " + to_string(placeholder) + "\n";
    writeCentered(scoreText.c_str(), 320/2, 240/2, 0.5);

    createBackButton();
}

void displayStartScreen() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteAt("Start", 320/2 - 100/2 + 50, 240/2 - 100);

    createBackButton();
}

int main() {
    while (1) {

        // displayHomeScreen();

        displayRulesScreen();

        LCD.Update();
        // Never end

    }
    return 0;
    cout << __cplusplus << endl;
}

