#pragma once
#include "Nutrients.h"
#include "FEHRandom.h"
#include "Utils.h"
#include "CropStats.h"

/// @author Erin Kissick
/// @brief Tracks a nutrient request, how much has been completed, and its time and point value.
class Order {
    private:
        /// @brief The total time allowed to complete the order, in seconds.
        double timeLimit;
        /// @brief The remaining time to complete the order, in seconds. Negative values are late.
        double timeLeft;
        /// @brief The nutrient amounts requested by the order.
        Nutrients targetNutrients;
        /// @brief The nutrient amounts delivered so far.
        Nutrients currentNutrients = {0, 0, 0, 0, 0};
        /// @brief The index of the order, which is used to identify the order in the game state.
        int orderId;
        /// @brief The point multiplier based on the difficulty level of the order.
        int pointMultiplier = 0; // 1 for easy, 2 for medium, 3 for hard

        /// @author Erin Kissick
        /// @return The nutrient amounts in one randomly selected crop.
        inline Nutrients pickRandomCropNutrients() {
            int cropType = utils::randomInt(0, 4);
            switch (cropType) {
                case 0: return nutrientData::KALE;
                case 1: return nutrientData::SOYBEANS;
                case 2: return nutrientData::POTATOES;
                case 3: return nutrientData::PUMPKINS;
                case 4: return nutrientData::RASPBERRIES;
                default: return {0, 0, 0, 0, 0};
            }
        }

    public:
        // 1 - easy, 2 - medium, 3 - hard
        /// @author Erin Kissick
        /// @brief Creates an order by combining nutrients from randomly selected crops.
        /// @param orderId Index of the order slot.
        /// @param difficulty Difficulty from one to three.
        /// @param gameProgress Fraction of the round elapsed when the order is created.
        Order(int orderId, int difficulty, double gameProgress)
            : timeLimit(gameProgress < 0.5 ? 60.0 : 45.0),
              timeLeft(timeLimit),
              orderId(orderId) {
            pointMultiplier += (difficulty - 1); // Set the point multiplier based on the difficulty level
            Nutrients nutrients = {0, 0, 0, 0, 0};

            int cropsRequired = utils::randomInt(difficulty, difficulty + 1);

            // Generate random nutrients based on real orders to ensure
            for (int i = 0; i < cropsRequired; ++i) {
                nutrients += pickRandomCropNutrients();
            }

            this->targetNutrients = nutrients;
        }

        /// @author Erin Kissick
        /// @return The reward for completing the order, reduced when the delivery is late.
        int getPointsOwed() const {
        
            int points = 100;
            points += pointMultiplier * 50; // Add points based on difficulty level

            if (timeLeft < 0) {
                points -= 50; // No points if the order is late
            }
            return points;
        }

        /// @author Erin Kissick
        /// @return Seconds until the order is due. Negative values mean it is late.
        double getTimeLeft() const {
            return timeLeft;
        }

        /// @author Erin Kissick
        /// @return The remaining fraction of the active countdown or the late grace period.
        double getTimeFraction() const {
            if (timeLeft < 0.0) { // late grace period is 30 seconds
                return utils::clamp((timeLeft + 30.0) / 30.0, 0.0, 1.0);
            }
            return utils::clamp(timeLeft / timeLimit, 0.0, 1.0);
        }

        /// @author Erin Kissick
        /// @return The nutrient amounts requested by the order.
        Nutrients getNutrients() const {
            return targetNutrients;
        }

        /// @author Erin Kissick
        /// @return The nutrient amounts delivered so far.
        Nutrients getCurrentNutrients() const {
            return currentNutrients;
        }

        /// @author Erin Kissick
        /// @brief Adds the delivered crop's nutrients to the order.
        /// @param additionalNutrients Nutrients supplied by the crop.
        void addToOrder(const Nutrients& additionalNutrients) {
            currentNutrients += additionalNutrients;
        }
 
        /// @author Erin Kissick
        /// @return True once every required nutrient amount has been met.
        bool isComplete() const {
            return currentNutrients >= targetNutrients;
        }

        /// @author Erin Kissick
        /// @brief Advances the order timer toward or past its deadline.
        /// @param deltaTime Time since the previous game update in seconds.
        void updateTime(double deltaTime) {
            timeLeft -= deltaTime;
        }        
};
