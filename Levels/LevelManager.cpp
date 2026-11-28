//
// Created by teo95 on 2026-11-19.
//

#include "LevelManager.h"

#include <iostream>
#include <map>

#include "../ECS/Systems/RenderSystem.h"
#include "../GameState/GameState.h"
#include "../Renderer/Renderer.h"
#include "../SceneParser/SceneParser.h"


std::vector<Scene> LevelManager::scenes;
std::map<unsigned int, Level> LevelManager::levels;
Level *LevelManager::activeLevel;

void LevelManager::SwitchLevel(unsigned int id, RenderSystem &renderSystem) {
    ClearLevel();
    const Level *level = Activate(id);
    if (!level) return;

    renderSystem.LoadModels();
    GameState::PlacePlayersAtStart(*level);
}

void LevelManager::ClearLevel() {
    if (activeLevel) {
        for (Entity e : activeLevel->entities) {
            gCoordinator.DestroyEntity(e);
        }
        activeLevel->entities.clear();
    }
}


Level *LevelManager::Activate(unsigned int id) {
    Level *level = SceneParser::ParseLevel(id, scenes[id].levelFilepath);
    if (!level) {
        std::cout << "Level " << id << " could not be parsed\n";
        return nullptr;
    }
    activeLevel = level;
    return level;
}
