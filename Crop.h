#pragma once
#include "Position.h"
#include "Nutrients.h"
#include "CropStats.h"

class GameState;

/// @author Erin Kissick
/// @brief A planted crop that grows according to its sunlight and moisture.
class Crop {
protected:
    /// @brief The item representing the crop.
    Item cropItem;
    /// @brief The statistics for this crop, including grow time, re-harvest time, water requirement, sun multipliers, and nutrient content.
    CropStats stats;

    /// @brief The current growth progress of the crop, as a value between 0.0 and 1.0.
    double growthProgress;
    /// @brief True if the crop has grown at least once, false otherwise.
    bool hasGrownOnce;

    /// @brief The last time the crop was watered, in seconds since the game started.
    double lastTimeWatered;

    /// @brief 0 is shaded, 1 is part sun, 2 is full sun
    int sunLevel;

    /// @brief The position of the crop on the game board in tile coordinates.
    TilePos position;

    /// @brief The time the crop was planted, in seconds since the game started.
    double timePlanted;

    /// @brief The current game state object, used to access the sun levels and other game information.
    GameState* gameState;

public:
    /// @author Erin Kissick
    /// @brief Constructor for the Crop class.
    /// @param cropItem The item representing the crop.
    /// @param stats CropStats object containing statistics for the crop.
    /// @param pos The position of the crop.
    /// @param gameInfo The game state.
    Crop(Item cropItem, CropStats stats, TilePos pos, GameState* gameInfo);

    /// @author Erin Kissick
    /// @brief Destructor for the Crop class. Cleans up the crop from the game state if it is still present.
    virtual ~Crop();

    /// @author Erin Kissick
    /// @return The item representing the crop.
    Item getItem() const { 
        return cropItem; 
    }

    /// @author Erin Kissick
    /// @return The full time until the crop is fully grown, in seconds
    double getTimeUntilGrown() const;

    /// @author Erin Kissick
    /// @return The amount of water the crop needs.
    double getWaterReq() const;

    /// @author Erin Kissick
    /// @return True if the crop has grown at least once, false otherwise.
    bool getHasGrownOnce() const;

    /// @author Erin Kissick
    /// @return The current growth progress of the crop, as a value between 0.0 and 1.0.
    double getGrowth() const;

    /// @author Erin Kissick
    /// @param timeNow current time from active gameState
    /// @return Seconds beyond the crop's watering interval, or zero while it still has moisture.
    double timeSinceWatered(double timeNow);

    /// @author
    /// @param timeNow Current elapsed game time in seconds.
    /// @return The remaining moisture as a fraction from zero to one.
    double getWaterFraction(double timeNow) const;

    /// @author Erin Kissick
    /// @brief Updates the last time the crop was watered to the current time.
    /// @param timeNow Current time from active gameState
    void waterNow(double timeNow);

    /// @author Erin Kissick
    /// @return The position of the crop in tile coordinates.
    TilePos getPosition();

    /// @author Erin Kissick
    /// @param timeNow current time from active gameState.
    /// @return The growth multiplier for the crop at the current time based on sun level and water status.
    virtual double getGrowthMultiplier(double timeNow);

    /// @author Erin Kissick
    /// @brief Harvests the crop if it is fully grown and returns the corresponding item.
    /// @param timeNow current time from active gameState
    /// @return The item corresponding to the harvested crop, or Item::NONE if not ready.
    virtual Item harvest(double timeNow);

    /// @author Erin Kissick
    /// @brief Updates the crop's growth progress based on the elapsed time and growth multiplier.
    /// @param deltaTime The time elapsed since the last update.
    /// @param timeNow The current time from the active gameState.
    void update(double deltaTime, double timeNow);
};


class Kale : public Crop {
public:
    /// @author Erin Kissick
    /// @brief Creates a kale crop on the given board tile.
    /// @param pos Board position of the crop.
    /// @param gameInfo Game state that owns the crop.
    Kale(TilePos pos, GameState* gameInfo);
};


class Soybean : public Crop {
public:
    /// @author Erin Kissick
    /// @brief Creates a soybean crop on the given board tile.
    /// @param pos Board position of the crop.
    /// @param gameInfo Game state that owns the crop.
    Soybean(TilePos pos, GameState* gameInfo);
};


class Potato : public Crop {
public:
    /// @author Erin Kissick
    /// @brief Creates a potato crop on the given board tile.
    /// @param pos Board position of the crop.
    /// @param gameInfo Game state that owns the crop.
    Potato(TilePos pos, GameState* gameInfo);
};


class Pumpkin : public Crop {
public:
    /// @author Erin Kissick
    /// @brief Creates a pumpkin crop on the given board tile.
    /// @param pos Board position of the crop.
    /// @param gameInfo Game state that owns the crop.
    Pumpkin(TilePos pos, GameState* gameInfo);
};


class Raspberries : public Crop {
public:
    /// @author Erin Kissick
    /// @brief Creates a raspberry crop on the given board tile.
    /// @param pos Board position of the crop.
    /// @param gameInfo Game state that owns the crop.
    Raspberries(TilePos pos, GameState* gameInfo);
};
