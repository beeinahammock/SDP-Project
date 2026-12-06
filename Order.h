#pragma once
#include "Nutrients.h"
#include "FEHRandom.h"
#include "Utils.h"
#include "CropStats.h"

class Order {
    private:
        double timeLeft;
        Nutrients targetNutrients;
        Nutrients currentNutrients = {0, 0, 0, 0, 0};
        int orderId;
        int pointMultiplier = 0; // 1 for easy, 2 for medium, 3 for hard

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
        Order(int orderId, int difficulty, double gameProgress) : orderId(orderId) {
            pointMultiplier += (difficulty - 1); // Set the point multiplier based on the difficulty level
            Nutrients nutrients = {0, 0, 0, 0, 0};

            int cropsRequired = utils::randomInt(difficulty, difficulty + 1);

            // Generate random nutrients based on real orders to ensure
            for (int i = 0; i < cropsRequired; ++i) {
                nutrients += pickRandomCropNutrients();
            }

            this->targetNutrients = nutrients;

            if (gameProgress < 0.5) {
                this->timeLeft = 90.0; // 30 seconds for early game
            } else {
                this->timeLeft = 60.0; // 10 seconds for late game
            }
        }

        int getPointsOwed() const {
        
            int points = 100;
            points += pointMultiplier * 50; // Add points based on difficulty level

            if (timeLeft < 0) {
                points -= 50; // No points if the order is late
            }
            return points;
        }

        double getTimeLeft() const {
            return timeLeft;
        }

        Nutrients getNutrients() const {
            return targetNutrients;
        }

        Nutrients getCurrentNutrients() const {
            return currentNutrients;
        }

        void addToOrder(const Nutrients& additionalNutrients) {
            currentNutrients += additionalNutrients;
        }

        bool isComplete() const {
            return currentNutrients >= targetNutrients;
        }

        void updateTime(double deltaTime) {
            timeLeft -= deltaTime;
        }        
};