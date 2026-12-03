#pragma once
#include "Position.h"
#include "GameInfo.h"
#include "Nutrients.h"
#include "CropStats.h"

class Crop {
    protected:
        CropStats stats;

        double growthProgress; // percentage of growth, 0.0 to 1.0
        bool hasGrownOnce; // whether the crop has grown once, used to determine if it can be harvested again

        double lastTimeWatered; 
        int sunLevel; // actual sun level at the crop's position

        TilePos position;

        double timePlanted; // the time the crop was planted, used to calculate how long it has been growing
        GameInfo* gameInfo; // pointer to the game info, so we can access the sun levels and other game data
        
    public:
        Crop(CropStats stats, TilePos pos, GameInfo* gameInfo) :
            stats(stats),

            growthProgress(0.0), 
            hasGrownOnce(false),

            lastTimeWatered(0.0), 
            sunLevel(findSunLevel(pos)),

            position(pos),

            gameInfo(gameInfo)
        {}
        
        // destructor, virtual because derived classes need to tell the compiler to call crops destructor when they are destroyed
        // because then we can have a collection of crops to organize the game memory
        virtual ~Crop() {
            int x = position.getTileX();
            int y = position.getTileY();

            if (gameInfo != nullptr && gameInfo->getCrop(x, y) == this) {
                gameInfo->setCrop(x, y, nullptr); // Clear the crop from the game info if it is still there
            }
        }

        double getTimeUntilGrown() const { 
            return stats.growTime; 
        }

        double getWaterReq() const {
            return stats.waterReq;
        }

        bool getHasGrownOnce() const {
            return hasGrownOnce;
        }

        double getGrowth() const {
            return growthProgress;
        }

        double timeSinceWatered(double timeNow) { // returns the number of seconds the crop has been unwatered past waterReq, if it is less than or equal to waterReq it returns 0
            return (timeNow - lastTimeWatered) < stats.waterReq ? 0 : (timeNow - lastTimeWatered) - stats.waterReq;
        }

        void waterNow(double timeNow) {
            lastTimeWatered = timeNow;
        }

        int findSunLevel(TilePos pos) {
            return gameInfo->getSunLevel(pos.getTileX(), pos.getTileY());
        };

        // void move(const TilePos& newPos) {
        //     position.set(newPos);
        //     sunLevel = findSunLevel(position);
        // }

        TilePos getPosition() { 
            return position;
        }

        double getGrowthMultiplier(double timeNow) {
            double multiplier = stats.sunMultipliers[sunLevel];

            if (timeSinceWatered(timeNow) > 0) {
                multiplier *= 0.5;
            }

            return multiplier;
        }

        virtual bool harvest(double timeNow) {
            if (growthProgress < 1.0) {
                return false; // Not ready to harvest
            }

            if (stats.reHarvestTime > 0) {
                // Regrowable crop
                hasGrownOnce = true;
                growthProgress = 0.0;
                lastTimeWatered = timeNow;
            } else {
                // Non-regrowable crop
                delete this;
            }

            return true;
        }
        void update(double deltaTime, double timeNow) {
            double growTime = (hasGrownOnce? stats.reHarvestTime : stats.growTime);

            growthProgress += (deltaTime / growTime) * getGrowthMultiplier(timeNow);

            growthProgress = utils::clamp(growthProgress, 0.0, 1.0);
        }
};

using namespace cropData;

class Kale : public Crop {
    public:
        Kale(TilePos pos, GameInfo* gameInfo) : 
            Crop(KALE, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
        {}
};

class Soybean : public Crop {
    public:
        Soybean(TilePos pos, GameInfo* gameInfo) : 
            Crop(SOYBEANS, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
        {}
};

class Potato : public Crop {
    public:
        Potato(TilePos pos, GameInfo* gameInfo) : 
            Crop(POTATOES, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
        {}
};

class Pumpkin : public Crop {
    public:
        Pumpkin(TilePos pos, GameInfo* gameInfo) : 
            Crop(PUMPKINS, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
        {}
};

class Raspberries : public Crop {
    public:
        Raspberries(TilePos pos, GameInfo* gameInfo) : 
            Crop(RASPBERRIES, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
        {}
};