#pragma once
#include "Position.h"
#include "SunMap.h"
#include "InGameTime.h"

class Crop {
    private:
    // might make these protected 
        double timeUntilGrown; // multiplier for how fast the crop grows, 1.0 is normal, 2.0 is twice as fast, 0.5 is half as fast
        double waterReq; // in seconds, how long the crop can go without water before it starts to die
        int sunReq; // what the crop needs to grow, 0 is shade, 1 is some sun, 2 is full sun

        double growthProgress; // percentage of growth, 0.0 to 1.0
        double lastTimeWatered; 
        int sunLevel; // actual sun level at the crop's position

        int harvestAmt; // how many crops are harvested when the crop is harvested, this will be different for different crops

        TilePos position;

        double timePlanted; // the time the crop was planted, used to calculate how long it has been growing
        
    public:
        Crop(double timeUntilGrown, double waterReq, double sunReq, int harvestAmt, TilePos pos) :
            timeUntilGrown(timeUntilGrown), 
            waterReq(waterReq), 
            sunReq(sunReq), 

            growthProgress(0.0), 
            lastTimeWatered(0.0), 
            sunLevel(findSunLevel(pos)),

            harvestAmt(harvestAmt),
            position(pos) 
        {}
        
        // destructor, virtual because derived classes need to tell the compiler to call crops destructor when they are destroyed
        // because then we can have a collection of crops to organize the game memory
        virtual ~Crop() = default; // use cpp's default destructor

        double getTimeUntilGrown() const { 
            return timeUntilGrown; 
        }

        double getWaterReq() const {
            return waterReq;
        }

        double getSunReq() const {
            return sunReq;
        }

        double getGrowth() const {
            return growthProgress;
        }

        double timeSinceWatered(double timeNow) { // returns the number of seconds the crop has been unwatered past waterReq, if it is less than or equal to waterReq it returns 0
            return (timeNow - lastTimeWatered) < waterReq ? 0 : (timeNow - lastTimeWatered) - waterReq;
        }

        void waterNow(double timeNow) {
            lastTimeWatered = timeNow;
        }

        int meetsSunReq() {
            if (sunLevel == sunReq) {
                return 0; // Sun requirement met
            } else if (sunLevel > sunReq) {
                return 1; // Sun requirement exceeded 
            } else {
                return -1; // Sun requirement not met
            }
        }

        int findSunLevel(TilePos pos) {
            return SunMap::GetSunLevel(pos.getTileX(), pos.getTileY());
        };

        void move(const TilePos& newPos) {
            position.set(newPos);
            sunLevel = findSunLevel(position);
        }

        TilePos getPosition() { // idk if wed ever need this
            return position;
        }

        virtual int harvest(double time); // this will need to be different for different crops, so it is virtual
            // i want it to return the number of crops harvested, if the crop isnt ready or overripe it will return 0, 
            // if it is ready it will return 1 or more depending on the crop

            // depending on the crop, harvesting may just reset the age to 0, or it may destroy the crop entirely 
            // this would be implemented in the derived class

        void update(double timeNow) {
            // Update the growth progress based on the time passed
            growthProgress += (timeNow - timePlanted) / timeUntilGrown;
        }
};


// TODO: make a derived class for each type of crop, because they will have different growth rates, water and sun requirements, and harvest methods