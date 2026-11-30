#pragma once
#include "Position.h"
#include "SunMap.h"
#include "InGameTime.h"

class Crop {
    private:
    // might make these protected 
        double growthRate;
        double waterReq;
        double sunReq;

        double growthProgress; // percentage of growth, 0.0 to 1.0
        double lastTimeWatered;
        int sunLevel;

        TilePos position;
        
    public:
        Crop(double gr, double wr, double sr, TilePos pos, InGameTime time) :
            growthRate(gr), 
            waterReq(wr), 
            sunReq(sr), 
            growthProgress(0.0), 
            lastTimeWatered(), 
            sunLevel(findSunLevel(pos)),
            position(pos) 
        {}
        
        // destructor, virtual because derived classes need to tell the compiler to call crops destructor when they are destroyed
        // because then we can have a collection of crops to organize the game memory
        virtual ~Crop() = default; // use cpp's default destructor

        double getGrowthRate() const { 
            return growthRate; 
        }

        double getWaterReq() const {
            return waterReq;
        }

        double getSunReq() const {
            return sunReq;
        }

        bool isWatered(double timeNow) {
            return (timeNow - lastTimeWatered) <= waterReq;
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

        void update(double time); // TODO: write this function, 
        //it will update the age of the crop based on the growth rate and whether it is watered and has enough sun
};


// TODO: make a derived class for each type of crop, because they will have different growth rates, water and sun requirements, and harvest methods