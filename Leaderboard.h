#pragma once

#include "FEHSD.h"
#include <sstream>
#include <string>

/// @author Erin Kissick
/// @brief One saved score and the initials of the player who earned it.
struct ScoreEntry {
    std::string initials;
    int points;
};

/// @author Erin Kissick
/// @brief Keeps the five highest completed-round scores in a local file using FEHSD.
class Leaderboard {
    private:
        static constexpr int maxEntries = 5;
        std::string path;
        ScoreEntry scores[maxEntries]{};
        int scoreCount = 0;

        /// @author Erin Kissick
        /// @brief Checks that the initials contain one to three uppercase letters.
        /// @param initials The initials to check.
        /// @return True if the initials can be saved.
        static bool validInitials(const std::string& initials) {
            return !initials.empty() && initials.size() <= 3 &&
                initials.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ") == std::string::npos; // find_first_not_of returns npos if all characters are in the set
        }

        /// @author Erin Kissick
        /// @brief Inserts a qualifying score, keeping earlier entries first on ties.
        /// @param score The qualifying score to insert.
        void insertScore(const ScoreEntry& score) {
            if (scoreCount < maxEntries) {
                ++scoreCount; // increment the count of filled slots if we have room
            }
            int position = scoreCount - 1; // start at the last filled slot
            while (position > 0 && scores[position - 1].points < score.points) { // while the previous score is lower than the new score
                scores[position] = scores[position - 1]; // move the previous score down one slot
                --position; // move up the list until we find the right spot for the new score
            }
            scores[position] = score; // insert the new score in the right spot
        }

    public:
        /// @author Erin Kissick
        /// @brief Creates a leaderboard
        /// @param filePath The path to the local score file.
        Leaderboard(const std::string& filePath = "leaderboard.txt") : path(filePath) {}

        /// @author
        /// @brief Loads valid scores from the file through FEHSD, highest first.
        void load() {
            scoreCount = 0;
            FEHFile* file = SD.FOpen(path.c_str(), "r");
            if (file == nullptr) {
                return;
            }

            char buffer[256];
            while (SD.FScanf(file, " %255[^\n]", buffer) == 1) {
                const std::string line(buffer);
                if (line.size() == sizeof(buffer) - 1) {
                    SD.FScanf(file, "%*[^\n]");
                    continue;
                }
                std::istringstream row(line);
                ScoreEntry entry;
                std::string extra;
                if (row >> entry.initials >> entry.points && !(row >> extra) &&
                    validInitials(entry.initials) && qualifies(entry.points)) {
                    insertScore(entry);
                }
            }
            SD.FClose(file);
        }

        /// @author Erin Kissick
        /// @return The number of filled score slots.
        int entryCount() const {
            return scoreCount;
        }

        /// @author Erin Kissick
        /// @param index an index smaller than entryCount() (the amount of filled score slots)
        /// @return The score at that rank.
        const ScoreEntry& entry(int index) const {
            return scores[index];
        }

        /// @author Erin Kissick
        /// @return The highest saved score, or zero if there are no scores.
        int bestScore() const {
            return scoreCount == 0 ? 0 : scores[0].points;
        }

        /// @author Erin Kissick
        /// @brief Checks whether a completed round earned a spot in the top five.
        /// @param points The final score for the round.
        /// @return True if the score is positive and there is room or it beats fifth place.
        bool qualifies(int points) const {
            return points > 0 && (scoreCount < maxEntries || points > scores[maxEntries - 1].points);
        }

        /// @author Erin Kissick
        /// @brief Saves a qualifying score through FEHSD and updates the ranked list.
        /// @param initials The player's initials.
        /// @param points The player's final score.
        /// @return True if the updated score file was saved.
        bool saveScore(const std::string& initials, int points) {
            if (!validInitials(initials) || !qualifies(points)) {
                return false;
            }

            Leaderboard updated = *this;
            updated.insertScore({initials, points});
            FEHFile* file = SD.FOpen(path.c_str(), "w");
            if (file == nullptr) {
                return false;
            }
            bool wroteAllScores = true;
            for (int i = 0; i < updated.scoreCount; ++i) {
                const ScoreEntry& entry = updated.scores[i];
                if (SD.FPrintf(file, "%s %d\n", entry.initials.c_str(), entry.points) < 0) {
                    wroteAllScores = false;
                    break;
                }
            }
            if (SD.FClose(file) != 0 || !wroteAllScores) {
                return false;
            }
            *this = updated;
            return true;
        }
};
