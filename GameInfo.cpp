#pragma once
#include "Position.h"
#include "InGameTime.h"
#include "Character.h"
#include "Crop.h"

class Character;

class GameInfo {
    // these must be the same as the bounds in TilePos
    // I might put these in a separate file later, but for now they are hardcoded
    // if we want to make different boards with different dimensions, 
    // we can make a file for each board and get the dimensions each game
    static constexpr int width = 10;
    static constexpr int height = 6;

    public:
        Character player = Character();

        InGameTime inGameTime;

        int sunLevels[height][width] = {
            {0, 0, 1, 1, 2, 2, 2, 2, 2, 2},
            {0, 0, 0, 1, 1, 2, 2, 2, 2, 2},
            {0, 0, 0, 1, 1, 2, 2, 2, 2, 2},
            {0, 0, 1, 1, 2, 2, 2, 2, 2, 2},
            {0, 0, 0, 1, 1, 1, 2, 2, 2, 2},
            {0, 0, 0, 0, 1, 1, 2, 2, 2, 2}
        };

        const bool isDirt[height][width] = {
            {false, false, false, false, false, false, false, false, false, false},
            {false, true,  true,  false, true,  true,  false, true,  true,  false},
            {false, true,  true,  false, true,  true,  false, true,  true,  false},
            {false, false, false, false, false, false, false, false, false, false},
            {false, false, true,  true,  true,  true,  true,  true,  false, false},
            {false, false, false, false, false, false, false, false, false, false}
        };

        Crop* crops[height][width] = {};

        // Character character;

        GameInfo() : player() {
            // Initialize sunLevels and crops to default values
            for (int x = 0; x < width; ++x) {
                for (int y = 0; y < height; ++y) {
                    crops[x][y] = nullptr; // No crops initially
                    // TODO: init sunLevels to their values
                }
            }
        }

        // Crop* getNearestCrop(TilePos pos) {
        //     int tileX = pos.getTileX();
        //     int tileY = pos.getTileY();

        //     getCrop(tileX, tileY); // Check the crop at the given position first

        //     return nearestCrop;
        // }

        Crop* getCrop(int x, int y) {
            if (x < 0 || x >= width || y < 0 || y >= height) {
                return nullptr; // Out of bounds
            }
            return crops[x][y];
        }

        void setCrop(int x, int y, Crop* crop) {
            if (x < 0 || x >= width || y < 0 || y >= height) {
                return; // Out of bounds
            }

            crops[x][y] = crop;
        }

        int getSunLevel(int x, int y) {
            if (x < 0 || x >= width || y < 0 || y >= height) {
                return -1; // Out of bounds
            }
            return sunLevels[x][y];
        }

        void setSunLevel(int x, int y, int level) {
            if (x < 0 || x >= width || y < 0 || y >= height) {
                return; // Out of bounds
            }
            sunLevels[x][y] = level;
        }

        void waterCrop() {
            TilePos playerPos = player.getPosition(); // Get the player's position
            Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());

            if (crop == nullptr) return; // No crop to water
            crop->waterNow(inGameTime.getNow());
        }

        void pickUp() {
            TilePos playerPos = player.getPosition(); // Get the player's position
            Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());
            
            if (crop == nullptr) return; // No crop to pick up
            int yield = crop->harvest(inGameTime.getNow());
        }

        void plantCrop() {
            TilePos playerPos = player.getPosition(); 
            Item itemToPlant = player.getHeldItem();

            if (!items::isSeed(itemToPlant)) return; // Only plant if the player is holding a seed

            Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());
            
            if (crop || isDirt[playerPos.getTileX()][playerPos.getTileY()]) return; // either a crop already exists or the tile is not dirt, so we cannot plant here
            
            switch (itemToPlant) {
            case Item::KALE_SEEDS:
                setCrop(playerPos.getTileX(), playerPos.getTileY(), new Kale(playerPos, this));
                break;
            case Item::SOYBEAN_SEEDS:
                setCrop(playerPos.getTileX(), playerPos.getTileY(), new Soybean(playerPos, this));
                break;
            }
        }

};
