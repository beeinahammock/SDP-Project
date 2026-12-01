#include "FEHLCD.h"
#include <iostream>
#include <chrono>

using namespace std;

void displayHomeScreen() {
    // LCD_HEIGHT // 240
    // LCD_WIDTH // 320

    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(1.0);
    LCD.WriteLine("Welcome to the Game!");

    LCD.SetBackgroundColor(BLACK); // Set background color to green

    // LCD.FillRectangle(320/2 - 100/2, 240/2 + 25, 100, 25);
    LCD.SetFontColor(WHITE);
    LCD.FillRectangle(320/2 - 100/2, (240/2 + 15) + 30, 100, 25);
    LCD.FillRectangle(320/2 - 100/2, (240/2 + 45) + 30, 100, 25); 
    LCD.FillRectangle(320/2 - 100/2, (240/2 - 15) + 30, 100, 25); 
    LCD.FillRectangle(320/2 - 100/2, (240/2 - 45) + 30, 100, 25); 

    LCD.SetFontColor(BLACK);
    LCD.WriteAt("Credits", 320/2 - 100/2 + 25 - 15, (240/2 + 15) + 30 + 5);
    LCD.WriteAt("Rules", 320/2 - 100/2 + 20, (240/2 + 45) + 30 + 5);
    LCD.WriteAt("Stats", 320/2 - 100/2 + 30 - 10, (240/2 - 15) + 30 + 5);
    LCD.WriteAt("Start!", 320/2 - 100/2 + 30 - 13, (240/2 - 45) + 30 + 5);
}

int main() {
    LCD.WriteLine("Hello World!\n");
    LCD.WriteLine("Hello World!");


    while (1) {

        displayHomeScreen();

        LCD.Update();
        // Never end

    }
    return 0;
    cout << __cplusplus << endl;
}