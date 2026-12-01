//
// Created by teo95 on 2026-11-18.
//


#include "GameState.h"

#include <iostream>

#include "../Controller/Controller.h"
#include "../ECS/Coordinator/Coordinator.h"
#include "../GameRules/GameRules.h"
#include "../Player/Player.h"
#include "../Levels/LevelManager.h"
#include "../ECS/Components/PlayerComponent.h"
#include "../ECS/Components/TransformComponent.h"

extern Coordinator gCoordinator;

std::vector<PlayerSlot> GameState::players;

void GameState::PlacePlayersAtStart(const Level &level) {
    for (Entity e : level.entities) {
        if (!gCoordinator.HasComponent<PlayerComponent>(e)) continue;

        unsigned int slot = gCoordinator.GetComponent<PlayerComponent>(e).slot;
        if (slot < players.size()) {
            players[slot].player->TeleportTo(gCoordinator.GetComponent<TransformComponent>(e).Position);
        }
    }
}

void GameState::RemovePlayer() {
    if (players.size() < 2) {
        std::cout << "Only one player left. Can't delete the last player while game is still active" << std::endl;
    } else {
        players.pop_back();
    }

    // Not an elegant solution, but will do for now. The problem this solves is that if we remove one player but dont
    // mark the projection as dirty, no recalculation of the projection matrix will be made, resulting in a
    // stretched view, if going from 2 players to 1.
}


void GameState::AddPlayer
(GLFWwindow *window, const Bindings &bindings) {
    // Default binding for a second player. This assumes (and we gatekeep it) that dont allow more than 2 players
    // to exist.
    if (players.size() == GameRules::MAX_PLAYERS) {
        std::cout << "Two players already exist. Max amount of allowed players is two." << std::endl;
        return;
    }

    Player player;
    Controller controller(window, bindings);
    players.emplace_back(controller, player);
}

void GameState::AddPlayer(GLFWwindow *window) {
    if (players.size() == GameRules::MAX_PLAYERS) {
        std::cout << "There are no controllers in left in the list" << std::endl;
        return;
    }
    const Bindings defaultBindings = {
        GLFW_KEY_UP, GLFW_KEY_DOWN, GLFW_KEY_RIGHT, GLFW_KEY_LEFT, GLFW_KEY_PAGE_DOWN, GLFW_KEY_PAGE_UP
    };

    Player player;
    Controller controller(window, defaultBindings);
    players.emplace_back(controller, player);
}
