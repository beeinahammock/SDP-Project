#pragma once
#include "Nutrients.h"
#include "FEHRandom.h"
#include "Utils.h"
#include "CropStats.h"

class Order {
    private:
        double timeLeft;
        Nutrients nutrients;
        int orderId;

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
            Nutrients nutrients = {0, 0, 0, 0, 0};

            int cropsRequired = utils::randomInt(difficulty, difficulty + 1);

            // Generate random nutrients based on real orders to ensure
            for (int i = 0; i < cropsRequired; ++i) {
                nutrients += pickRandomCropNutrients();
            }

            this->nutrients = nutrients;

            if (gameProgress < 0.5) {
                this->timeLeft = 90.0; // 30 seconds for early game
            } else {
                this->timeLeft = 60.0; // 10 seconds for late game
            }
        }

        double getTimeLeft() const {
            return timeLeft;
        }

        Nutrients getNutrients() const {
            return nutrients;
        }

        void updateTime(double deltaTime) {
            timeLeft -= deltaTime;
        }        
};