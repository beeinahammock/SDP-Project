#pragma once
#include "Position.h"
#include "InGameTime.h"
#include "Character.h"
#include "Utils.h"
#include "Order.h"

class Crop;

class GameState {
    public:
        // these must be the same as the bounds in TilePos
        // I might put these in a separate file later, but for now they are hardcoded
        // if we want to make different boards with different dimensions, 
        // we can make a file for each board and get the dimensions each game
        static constexpr int width = utils::boardWidthTiles;
        static constexpr int height = utils::boardHeightTiles;

        Character player = Character();

        double oldTime = 0.0;

        InGameTime inGameTime = InGameTime();

        int currentPoints = 0;

        int sunLevels[height][width] = {
            {0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2},
            {0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 2},
            {0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 2},
            {0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2},
            {0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 2},
            {0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2},

        };

        const bool isDirt[height][width] = {
            {false, false, false, false, false, false, false, false, false, false, false},
            {false, false, true,  true,  false, true,  true,  false, true,  true,  false},
            {false, false, true,  true,  false, true,  true,  false, true,  true,  false},
            {false, false, false, false, false, false, false, false, false, false, false},
            {false, false, false, true,  true,  true,  true,  true,  true,  false, false},
            {false, false, false, false, false, false, false, false, false, false, false}
        };

        Item seedBins[height][width] = {};

        Order activeOrders[3] = {
            Order(0, 1, 0.0),
            Order(1, 1, 0.0),
            Order(2, 1, 0.0)
        };

        Crop* crops[height][width] = {};

        GameState();

        /// @author Erin Kissick
        /// @brief Gets the crop at the specified position
        /// @param x The x-coordinate of the position
        /// @param y The y-coordinate of the position
        /// @return A pointer to the crop at the specified position, or nullptr if no crop exists or the position is out of bounds
        Crop* getCrop(int x, int y);

        /// @author Erin Kissick
        /// @brief Sets the crop at the specified position if the position is valid and no crop currently exists there
        /// @param x The x-coordinate of the position
        /// @param y The y-coordinate of the position
        /// @param crop A pointer to the crop to set at the specified position
        void setCrop(int x, int y, Crop* crop);

        /// @author Erin Kissick
        /// @brief Water the crop at the player's position if it exists        void waterCrop();
        void waterCrop();

        /// @author Erin Kissick
        /// @brief Pick up the crop at the player's position if it exists
        /// @return True if something was successfully picked up, false otherwise
        void performAction();

        /// @author Erin Kissick
        /// @brief Plant a crop at the player's position if the player is holding seeds, the tile is dirt and no crop exists there
        void plantCrop();

        /// @author Erin Kissick
        /// @brief Update the game state, including crop growth and order timers
        void update();
};
