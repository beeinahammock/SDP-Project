#pragma once
#include "Position.h"
#include "GameInfo.h"
#include "InGameTime.h"
#include "Nutrients.h"

class Crop {
    protected:
        double timeUntilGrown; // multiplier for how fast the crop grows, 1.0 is normal, 2.0 is twice as fast, 0.5 is half as fast
        double reHarvestTime; // how long after harvest the crop can be harvested again, if it is 0 it cant be harvested again
        bool hasGrownOnce; // whether the crop has grown once, used to determine if it can be harvested again
        double waterReq; // in seconds, how long the crop can go without water before it starts to die
        int sunReq; // what the crop needs to grow, 0 is shade, 1 is some sun, 2 is full sun
        Nutrients nutrients; 

        double growthProgress; // percentage of growth, 0.0 to 1.0
        double lastTimeWatered; 
        int sunLevel; // actual sun level at the crop's position

        int harvestAmt; // how many crops are harvested when the crop is harvested, this will be different for different crops

        TilePos position;

        double timePlanted; // the time the crop was planted, used to calculate how long it has been growing
        double deltaTime; // the time that has passed since the last update

        GameInfo* gameInfo; // pointer to the game info, so we can access the sun levels and other game data
        
    public:
        Crop(double timeUntilGrown, double waterReq, double sunReq, int harvestAmt, TilePos pos, GameInfo* gameInfo);
        
        // destructor, virtual because derived classes need to tell the compiler to call crops destructor when they are destroyed
        // because then we can have a collection of crops to organize the game memory
        virtual ~Crop(); // use cpp's default destructor

        double getTimeUntilGrown() const;

        double getWaterReq() const;

        double getSunReq() const;

        double getGrowth() const;
        
        // returns the number of seconds the crop has been unwatered past waterReq, if it is less than or equal to waterReq it returns 0
        double timeSinceWatered(double timeNow);

        void waterNow(double timeNow);

        int meetsSunReq();

        int findSunLevel(TilePos pos);

        // void move(const TilePos& newPos);

        TilePos getPosition();

        // this will need to be different for different crops, so it is virtual
            // i want it to return the number of crops harvested, if the crop isnt ready or overripe it will return 0, 
            // if it is ready it will return 1 or more depending on the crop

            // depending on the crop, harvesting may just reset the age to 0, or it may destroy the crop entirely 
            // this would be implemented in the derived class
        virtual int harvest(double time); 

        void update(double timeNow);
};

class Tomato : public Crop {
    public:
        Tomato(TilePos pos, GameInfo* gameInfo);

        int harvest(double time) override;
};