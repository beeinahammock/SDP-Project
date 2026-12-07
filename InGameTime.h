#pragma once
#include <chrono>

// keeping track of in game time so you can pause the game and things wont keep happening

/// @author Erin Kissick
/// @brief Tracks elapsed round time with a monotonic clock and supports pausing.
class InGameTime {
    private:
        /// @brief The total duration of the round in seconds.
        int gameLength = utils::gameDurationSeconds;
        /// @brief The elapsed time since the start of the round, excluding paused intervals.
        double timeSinceGameStartSeconds;
        /// @brief The time point of the last update, used to calculate elapsed time.
        std::chrono::steady_clock::time_point lastTimeMark;

        bool paused;
    public:
        /// @author Erin Kissick
        /// @brief Starts the game clock at zero elapsed seconds.
        InGameTime() :
            timeSinceGameStartSeconds(0.0),
            lastTimeMark(std::chrono::steady_clock::now()),
            paused(false)
        {}

        /// @author Erin Kissick
        /// @brief Advances the game clock by the time since the previous update while unpaused.
        void update() {
            auto currentTime = std::chrono::steady_clock::now();
            if (!paused) {
                timeSinceGameStartSeconds += std::chrono::duration<double>(currentTime - lastTimeMark).count();
            }
            lastTimeMark = currentTime;
            
        }

        /// @author Mack Mirosh
        /// @return The remaining whole seconds on the round timer.
        int getTimeLeft() {
            return gameLength - (int)timeSinceGameStartSeconds;
        }

        /// @author Mack Mirosh
        /// @brief Writes the countdown as minutes and seconds.
        /// @param secondsLeft The number of seconds remaining.
        /// @param timerText Output buffer with room for four characters and a null terminator.
        void formatTime(int secondsLeft, char timerText[]) {
            int minutes = secondsLeft / 60;
            int seconds = secondsLeft % 60;

            timerText[0] = '0' + minutes;
            timerText[1] = ':';
            timerText[2] = '0' + seconds / 10;
            timerText[3] = '0' + seconds % 10;
            timerText[4] = '\0';
        }

        /// @author Erin Kissick
        /// @return Elapsed game time in seconds, excluding paused intervals.
        double getNow() {
            return timeSinceGameStartSeconds;
        }
        /// @author Erin Kissick
        /// @brief Sets whether future updates advance the game clock.
        /// @param paused True to pause the clock.
        void setPaused(bool paused) {
            // update should be called before this in the main loop so so we dont need to call update again
            //update();
            this->paused = paused;
        }
        /// @author Erin Kissick
        /// @return True when the game clock is paused.
        bool isPaused() {
            return paused;
        }
};
