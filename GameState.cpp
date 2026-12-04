#pragma once
#include "Position.h"
#include "InGameTime.h"
#include "Character.h"
#include "Crop.h"
#include "GameState.h"

class Character;
        GameState::GameState() {
            seedBins[0][0] = Item::KALE_SEEDS;
            seedBins[1][0] = Item::SOYBEAN_SEEDS;
            seedBins[2][0] = Item::POTATO_SEEDS;
            seedBins[3][0] = Item::PUMPKIN_SEEDS;
            seedBins[4][0] = Item::RASPBERRY_SEEDS;
        }

        Crop* GameState::getCrop(int x, int y) {
            if (x < 0 || x >= width || y < 0 || y >= height) {
                return nullptr; // Out of bounds
            }
            return crops[x][y];
        }

        void GameState::setCrop(int x, int y, Crop* crop) {
            if (x < 0 || x >= width || y < 0 || y >= height || getCrop(x, y) != nullptr) {
                return; // Out of bounds
            }

            crops[x][y] = crop;
        }

        void GameState::waterCrop() {
            TilePos playerPos = player.getPosition(); // Get the player's position
            Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());

            if (crop == nullptr) return; // No crop to water
            crop->waterNow(inGameTime.getNow());
        }

        /// @author Erin Kissick
        /// @brief Pick up the crop at the player's position if it exists
        void GameState::pickUp() {
            if (!items::isEmpty(player.getHeldItem())) return; // Player is already holding an item, cannot pick up another

            // Check if there is a crop at the player's position and try to harvest it
            TilePos playerPos = player.getPosition(); // Get the player's position
            Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());
            
            if (crop) {
                player.heldItem = crop->getItem(); // Set the player's held item to the harvested crop's item
                crop->harvest(inGameTime.getNow());
            }

            if (player.getOrientation() == 2 && playerPos.getTileX() == 1) { // facing left in the 2nd column
                Item itemToPickUp = seedBins[playerPos.getTileY()][0]; // Get the item from the seed bin in the first column
                player.heldItem = itemToPickUp; // Set the player's held item to the picked up item
                return; // Successfully picked up an item
            }

            return; // No crop to harvest or item to pick up
        }

        void GameState::plantCrop() {
            TilePos playerPos = player.getPosition(); 
            Item itemToPlant = player.getHeldItem();

            if (!items::isSeed(itemToPlant)) return; // Only plant if the player is holding a seed

            Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());
            
            if (crop || !isDirt[playerPos.getTileX()][playerPos.getTileY()]) return; // either a crop already exists or the tile is not dirt, so we cannot plant here
            
            switch (itemToPlant) {
            case Item::KALE_SEEDS:
                setCrop(playerPos.getTileX(), playerPos.getTileY(), new Kale(playerPos, this));
                break;
            case Item::SOYBEAN_SEEDS:
                setCrop(playerPos.getTileX(), playerPos.getTileY(), new Soybean(playerPos, this));
                break;
            case Item::POTATO_SEEDS:
                setCrop(playerPos.getTileX(), playerPos.getTileY(), new Potato(playerPos, this));
                break;
            case Item::PUMPKIN_SEEDS:
                setCrop(playerPos.getTileX(), playerPos.getTileY(), new Pumpkin(playerPos, this));
                break;
            case Item::RASPBERRY_SEEDS:
                setCrop(playerPos.getTileX(), playerPos.getTileY(), new Raspberries(playerPos, this));
                break;
            }
        }


