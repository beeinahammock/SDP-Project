#pragma once
#include "Position.h"
#include "GameState.h"
#include "Nutrients.h"
#include "CropStats.h"
#include "Crop.h"

Crop::Crop(Item cropItem, CropStats stats, TilePos pos, GameState* gameState) :
    cropItem(cropItem),

    stats(stats),

    growthProgress(0.0), 
    hasGrownOnce(false),

    lastTimeWatered(gameState->inGameTime.getNow()),

    position(pos),

    gameState(gameState)
{
    sunLevel = gameState->sunLevels[position.getTileY()][position.getTileX()]; // has to be done AFTER gameInfo is set, because findSunLevel uses gameInfo
}
/// @author Erin Kissick
/// @brief Destructor for the Crop class. Cleans up the crop from the game state if it is still present.
Crop::~Crop() {
    int x = position.getTileX();
    int y = position.getTileY();

    if (gameState != nullptr && gameState->getCrop(x, y) == this) {
        gameState->setCrop(x, y, nullptr); // Clear the crop from the game info if it is still there
    }
}

double Crop::getTimeUntilGrown() const { 
    return stats.growTime; 
}

double Crop::getWaterReq() const {
    return stats.waterReq;
}

bool Crop::getHasGrownOnce() const {
    return hasGrownOnce;
}

double Crop::getGrowth() const {
    return growthProgress;
}

double Crop::timeSinceWatered(double timeNow) { // returns the number of seconds the crop has been unwatered past waterReq, if it is less than or equal to waterReq it returns 0
    return (timeNow - lastTimeWatered) < stats.waterReq ? 0 : (timeNow - lastTimeWatered) - stats.waterReq;
}

void Crop::waterNow(double timeNow) {
    lastTimeWatered = timeNow;
}

double Crop::getWaterFraction(double timeNow) const {
    return utils::clamp(1.0 - (timeNow - lastTimeWatered) / stats.waterReq, 0.0, 1.0);
}

TilePos Crop::getPosition() { 
    return position;
}

double Crop::getGrowthMultiplier(double timeNow) {
    double multiplier = stats.sunMultipliers[sunLevel];

    if (timeSinceWatered(timeNow) > 0) {
        multiplier *= 0.5;
    }

    return multiplier;
}

Item Crop::harvest(double timeNow) {
    if (growthProgress < 1.0) {
        return Item::NONE; // Not ready to harvest
    }

    Item item = cropItem;

    if (stats.reHarvestTime > 0) {
        // Regrowable crop
        hasGrownOnce = true;
        growthProgress = 0.0;
        lastTimeWatered = timeNow;
    } else {
        // Non-regrowable crop
        // breaks game rn
        delete this;
    }

    return item;
}

void Crop::update(double deltaTime, double timeNow) {
    double growTime = (hasGrownOnce? stats.reHarvestTime : stats.growTime);

    growthProgress += (deltaTime / growTime) * getGrowthMultiplier(timeNow);

    growthProgress = utils::clamp(growthProgress, 0.0, 1.0);
}

using namespace cropData;

Kale::Kale(TilePos pos, GameState* gameInfo) : 
    Crop(Item::KALE, KALE, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
{}
Soybean::Soybean(TilePos pos, GameState* gameInfo) : 
    Crop(Item::SOYBEANS, SOYBEANS, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
{}
Potato::Potato(TilePos pos, GameState* gameInfo) : 
    Crop(Item::POTATOES, POTATOES, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
{}
Pumpkin::Pumpkin(TilePos pos, GameState* gameInfo) : 
    Crop(Item::PUMPKINS, PUMPKINS, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
{}
Raspberries::Raspberries(TilePos pos, GameState* gameInfo) : 
    Crop(Item::RASPBERRIES, RASPBERRIES, pos, gameInfo) // timeUntilGrown, waterReq, sunReq, harvestAmt
{}
