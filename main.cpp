#include "FEHLCD.h"
#include <iostream>
#include "Screens.h"


using namespace std;
using namespace screens;

/// @author Erin Kissick
/// @brief Loads saved scores and dispatches input and drawing to the active screen.
int main() {
    // load the leaderboard from the local file and set the high score to the best score
    leaderboard.load();
    highScore = leaderboard.bestScore();

    while (1) { // forever  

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
            startGame();
            break;
        case RESULTS:
            displayResultsScreen();
            break;
    }

    LCD.Update();

    }
    return 0;
    cout << __cplusplus << endl;
}

