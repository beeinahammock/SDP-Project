#pragma once
#include <chrono>

// keeping track of in game time so you can pause the game and things wont keep happening
class InGameTime {
    private:
        int gameLength = utils::gameDurationSeconds;
        double timeSinceGameStartSeconds;
        std::chrono::steady_clock::time_point lastTimeMark;

        bool paused;
    public:
        InGameTime() :
            timeSinceGameStartSeconds(0.0),
            lastTimeMark(std::chrono::steady_clock::now()),
            paused(false)
        {}

        void update() {
            auto currentTime = std::chrono::steady_clock::now();
            if (!paused) {
                timeSinceGameStartSeconds += std::chrono::duration<double>(currentTime - lastTimeMark).count();
            }
            lastTimeMark = currentTime;
            
        }

        /// @author Mack Mirosh
        int getTimeLeft() {
            return gameLength - (int)timeSinceGameStartSeconds;
        }

        /// @author Mack Mirosh
        void formatTime(int secondsLeft, char timerText[]) {
            int minutes = secondsLeft / 60;
            int seconds = secondsLeft % 60;

            timerText[0] = '0' + minutes;
            timerText[1] = ':';
            timerText[2] = '0' + seconds / 10;
            timerText[3] = '0' + seconds % 10;
            timerText[4] = '\0';
        }

        double getNow() {
            return timeSinceGameStartSeconds;
        }
        void setPaused(bool paused) {
            // update should be called before this in the main loop so so we dont need to call update again
            //update();
            this->paused = paused;
        }
        bool isPaused() {
            return paused;
        }
};