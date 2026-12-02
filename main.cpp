#include "FEHLCD.h"
#include <iostream>
#include "Screens.h"


using namespace std;
using namespace screens;

int main() {
    while (1) {        

    int clickX = 0, clickY = 0;

    if (LCD.Touch(&clickX, &clickY)) {
        screens::handleClick(clickX, clickY);
    }

    switch (currentScreen) {
        case HOME:
            displayHomeScreen();
            break;
        case CREDITS:
            displayCreditsScreen();
            break;
        case RULES:
            displayRulesScreen();
            break;
        case STATS:
            displayStatsScreen();
            break;
        case GAME:
            displayStartScreen();
            break;
    }
    
    LCD.Update();
        // Never end

    }
    return 0;
    cout << __cplusplus << endl;
}

