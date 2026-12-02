#pragma once
#include "Position.h"
#include "Nutrients.h"
#include "CropStats.h"

class GameInfo;

class Crop {
protected:
    CropStats stats;

    double growthProgress;
    bool hasGrownOnce;

    double lastTimeWatered;
    int sunLevel;

    TilePos position;

    double timePlanted;
    GameInfo* gameInfo;

public:
    Crop(CropStats stats, TilePos pos, GameInfo* gameInfo);

    virtual ~Crop();

    double getTimeUntilGrown() const;
    double getWaterReq() const;
    int getSunReq() const;
    bool getHasGrownOnce() const;
    double getGrowth() const;

    double timeSinceWatered(double timeNow);
    void waterNow(double timeNow);

    virtual int meetsSunReq();
    int findSunLevel(TilePos pos);

    TilePos getPosition();

    virtual double getGrowthMultiplier(double timeNow) = 0;
    virtual int harvest(double timeNow);

    void update(double deltaTime, double timeNow);
};


class Kale : public Crop {
public:
    Kale(TilePos pos, GameInfo* gameInfo);

    double getGrowthMultiplier(double timeNow) override;
};


class Soybeans : public Crop {
public:
    Soybeans(TilePos pos, GameInfo* gameInfo);

    double getGrowthMultiplier(double timeNow) override;
};


class Potatoes : public Crop {
public:
    Potatoes(TilePos pos, GameInfo* gameInfo);

    double getGrowthMultiplier(double timeNow) override;
};


class Pumpkins : public Crop {
public:
    Pumpkins(TilePos pos, GameInfo* gameInfo);

    double getGrowthMultiplier(double timeNow) override;
};


class Raspberries : public Crop {
public:
    Raspberries(TilePos pos, GameInfo* gameInfo);

    double getGrowthMultiplier(double timeNow) override;
};