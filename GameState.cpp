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
    return crops[y][x];
}

void GameState::setCrop(int x, int y, Crop* crop) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        return; // Out of bounds
    }

    if (crop != nullptr && getCrop(x, y) != nullptr) {
        return;
    }
    
    crops[y][x] = crop;
}

void GameState::waterCrop() {
    TilePos playerPos = player.getPosition(); // Get the player's position
    Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());

    if (crop == nullptr) return; // No crop to water
    crop->waterNow(inGameTime.getNow());
}

/// @author Erin Kissick
/// @brief Pick up the crop at the player's position if it exists
void GameState::performAction() {
    Item heldItem = player.getHeldItem();
    TilePos playerPos = player.getPosition(); // Get the player's position
    Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());

    if (items::isEmpty(heldItem)) { // not holding anything
        if (crop) { // If there's a crop at the player's position, harvest it
            player.heldItem = crop->harvest(inGameTime.getNow()); // Set the player's held item to the harvested crop's item
            return;
        }

        // Check if the player is facing a seed bin and pick up the item if so
        if (player.getOrientation() == 2 && playerPos.getTileX() == 1) { // facing left in the 2nd column
            Item itemToPickUp = seedBins[playerPos.getTileY()][0]; // Get the item from the seed bin in the first column
            player.heldItem = itemToPickUp; // Set the player's held item to the picked up item
            return; // Successfully picked up an item
        }

    } else if (items::isSeed(heldItem)) {
        if (crop || !isDirt[playerPos.getTileY()][playerPos.getTileX()]) return; // either a crop already exists or the tile is not dirt, so we cannot plant here
        
        switch (heldItem) {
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

        player.heldItem = Item::NONE; 
    } else { // holding crop
        if (player.getOrientation() == 1 && playerPos.getTileY() == height - 1) { // facing down in the last row
            // breaks game rn
            player.heldItem = Item::NONE; // Clear the player's held item
            int orderNumber = 0; // Initialize the order number
            if (playerPos.getTileX() < 3) {
                orderNumber = 0; // First order
            } else if (playerPos.getTileX() < 8) {
                orderNumber = 1; // Second order
            } else {
                orderNumber = 2; // Third order
            }
            // this needs to be in update when we check if the order is complete, but for now we will just delete it when the player delivers it
            double gameProgress = inGameTime.getNow() / utils::gameDurationSeconds; // Update game progress based on time
            int random = utils::randomInt(0, 2);
            int difficulty = utils::clamp(static_cast<int>(gameProgress * 3) + (random - 1), 1, 3); // Add a small random factor to game progress
            activeOrders[orderNumber] = Order(orderNumber, difficulty, gameProgress); // get a new order based on the current game progress and difficulty

            return; // Successfully placed an item
        }
    }

    return; // No crop to harvest or item to pick up
}

void GameState::update() {
    inGameTime.update(); // Update the in-game time

    std::cout << "Time: " << inGameTime.getNow() << std::endl; // Print the current in-game time for debugging

    double deltaTime = inGameTime.getNow() - oldTime; // Calculate the time elapsed since the last update
    std::cout << "Delta Time: " << deltaTime << std::endl; // Print the delta time for debugging
    double currentTime = inGameTime.getNow();

    // Update all crops
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Crop* crop = crops[y][x];
            if (crop) {
                crop->update(deltaTime, currentTime);
            }
        }
    }

    // Update all orders
    for (int i = 0; i < 3; ++i) {
        activeOrders[i].updateTime(deltaTime);
    }

    oldTime = currentTime; // Update the old time for the next update cycle
}

// void GameState::plantCrop() {
//     TilePos playerPos = player.getPosition(); 
//     Item itemToPlant = player.getHeldItem();

//     if (!items::isSeed(itemToPlant)) return; // Only plant if the player is holding a seed

//     Crop* crop = getCrop(playerPos.getTileX(), playerPos.getTileY());
    
//     if (crop || !isDirt[playerPos.getTileX()][playerPos.getTileY()]) return; // either a crop already exists or the tile is not dirt, so we cannot plant here
    
//     switch (itemToPlant) {
//     case Item::KALE_SEEDS:
//         setCrop(playerPos.getTileX(), playerPos.getTileY(), new Kale(playerPos, this));
//         break;
//     case Item::SOYBEAN_SEEDS:
//         setCrop(playerPos.getTileX(), playerPos.getTileY(), new Soybean(playerPos, this));
//         break;
//     case Item::POTATO_SEEDS:
//         setCrop(playerPos.getTileX(), playerPos.getTileY(), new Potato(playerPos, this));
//         break;
//     case Item::PUMPKIN_SEEDS:
//         setCrop(playerPos.getTileX(), playerPos.getTileY(), new Pumpkin(playerPos, this));
//         break;
//     case Item::RASPBERRY_SEEDS:
//         setCrop(playerPos.getTileX(), playerPos.getTileY(), new Raspberries(playerPos, this));
//         break;
//     }
// }


