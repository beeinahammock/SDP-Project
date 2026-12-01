#include "FEHLCD.h"
#include <iostream>
#include <chrono>

using namespace std;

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
    LCD.WriteLine("Welcome to the Game!");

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

int main() {
    while (1) {

        displayHomeScreen();

        LCD.Update();
        // Never end

    }
    return 0;
    cout << __cplusplus << endl;
}