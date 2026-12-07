#pragma once
#include "Position.h"
#include "InGameTime.h"
#include "Character.h"
#include "Utils.h"
#include "Order.h"

class Crop;

/// @author Erin Kissick
/// @brief Holds the player, crops, active orders, and score for one round.
class GameState {
    public:
        static constexpr int width = utils::boardWidthTiles;
        static constexpr int height = utils::boardHeightTiles;

        /// @brief The player character, which can move around the board and hold an item.
        Character player = Character();

        /// @brief the time it was when the last update was called, used to calculate delta time for crop growth and order timers
        double oldTime = 0.0;

        /// @brief The in-game clock
        InGameTime inGameTime = InGameTime();

        /// @brief The current score for the round, which is the sum of points earned from completed orders.
        int currentPoints = 0;

        /// @brief The sun levels for each tile on the board, where 0 is shaded, 1 is part sun, and 2 is full sun.
        int sunLevels[height][width] = {
            {2, 2, 2, 2, 2, 2, 2, 1, 1, 0, 0},
            {2, 2, 2, 2, 2, 2, 2, 1, 1, 0, 0},
            {2, 2, 2, 2, 2, 2, 1, 1, 0, 0, 0},
            {2, 2, 2, 2, 2, 2, 2, 1, 1, 0, 0},
            {2, 2, 2, 2, 2, 1, 1, 1, 1, 0, 0},
            {2, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0},
        };

        /// @brief The dirt tiles for each tile on the board, where true indicates a dirt tile and false indicates a non-dirt tile.
        const bool isDirt[height][width] = {
            {false, false, false, false, false, false, false, false, false, false, false},
            {false, false, true,  true,  false, true,  true,  false, true,  true,  false},
            {false, false, true,  true,  false, true,  true,  false, true,  true,  false},
            {false, false, false, false, false, false, false, false, false, false, false},
            {false, false, false, true,  true,  true,  true,  true,  true,  false, false},
            {false, false, false, false, false, false, false, false, false, false, false}
        };

        /// @brief The seed bins for each tile on the board, where a non-empty item indicates a seed bin. Filled in the constructor.
        Item seedBins[height][width] = {};

        /// @brief The three active orders for the round
        Order activeOrders[3] = {
            Order(0, 1, 0.0),
            Order(1, 1, 0.0),
            Order(2, 1, 0.0)
        };

        /// @brief The crops planted on the board, where a nullptr indicates no crop.
        Crop* crops[height][width] = {};

        /// @author Erin Kissick
        /// @brief Starts a fresh round and fills the seed bins.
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
        /// @brief Waters the crop at the player's position if there is one.
        void waterCrop();

        /// @author Erin Kissick
        /// @brief Picks up seeds, plants, harvests, discards items, or submits a crop as appropriate.
        void performAction();

        /// @author Erin Kissick
        /// @brief Plant a crop at the player's position if the player is holding seeds, the tile is dirt and no crop exists there
        void plantCrop();

        /// @author Erin Kissick
        /// @brief Update the game state, including crop growth and order timers
        void update();
};
