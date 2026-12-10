//
// Created by teo95 on 2026-11-19.
//

#include "SceneParser.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <../Levels/LevelManager.h>

#include "../ECS/Components/ModelComponent.h"
#include "../ECS/Components/PlayerComponent.h"
#include "../ECS/Components/RotationComponent.h"
#include "../ECS/Coordinator/Coordinator.h"
#include "../ECS/Components/Tag.h"
#include "../ECS/Components/TextureComponent.h"
#include "../ECS/Components/TransformComponent.h"
#include "../Editor/World/WorldEditor.h"
#include "../model_loader/Model.h"
#include "../model_loader/TextureLoader.h"
#include "../Replay/ReplayManager.h"

extern Coordinator gCoordinator;

DefaultLevelMetaAttributes SceneParser::defaultMetaAttributes;
int SceneParser::tagID = 0;
int SceneParser::throwAwayID = 0;

void SceneParser::ParseSceneFile(const std::string &filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cout << "Failed to load OBJ file: " << filePath << std::endl;
        return;
    }

    std::string line;
    std::string directory = "Levels/";

    while (std::getline(file, line)) {
        Scene scene;
        std::string levelFileName;

        std::stringstream ss(line);

        ss >> scene.sceneName >> levelFileName;

        scene.levelFilepath = directory + levelFileName + ".txt";

        LevelManager::scenes.emplace_back(scene);

        std::cout << "Scene " << scene.sceneName << " loaded" << std::endl;
    }
}

Level *SceneParser::ParseLevel(unsigned int id, const std::string &levelFilepath) {
    int playerId = 0;

    std::ifstream file(levelFilepath);
    if (!file.is_open()) {
        std::cout << "Failed to load level file: " << levelFilepath << std::endl;
        return nullptr;
    }

    std::string line;

    Level level;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string prefix;

        ss >> prefix;

        if (prefix == "#ID") {
            ss >> level.ID;
        }

        if (prefix == "#M") {
            TransformComponent transform;
            ModelComponent model;
            std::string texturePath;
            Tag tag;

            // Column order: ID, model, position, scale, rotation, [texture]
            ss >> throwAwayID >> model.modelName
                    >> transform.Position.x >> transform.Position.y >> transform.Position.z
                    >> transform.Scale.x >> transform.Scale.y >> transform.Scale.z
                    >> transform.Rotation.x >> transform.Rotation.y >> transform.Rotation.z
                    >> texturePath;

            size_t lastSlash = model.modelName.find_last_of('/');
            size_t lastPunctuation = model.modelName.find_last_of('.');

            tag.tagName = (model.modelName.substr(lastSlash + 1, lastPunctuation - (lastSlash + 1)) +
                           std::to_string(tagID));
            tag.objectType = ObjectType::STATIC;

            Entity entity = gCoordinator.CreateEntity();

            gCoordinator.AddComponent(entity, tag);
            gCoordinator.AddComponent(entity, transform);
            gCoordinator.AddComponent(entity, model);

            if (!texturePath.empty()) {
                size_t slash = texturePath.find_last_of('/');
                std::string directory = texturePath.substr(0, slash);
                std::string filename = texturePath.substr(slash + 1);
                unsigned int texID = TextureLoader::TextureFromFile(filename.c_str(), directory);

                gCoordinator.AddComponent(entity, TextureComponent(texturePath, texID));
                gCoordinator.AddComponent(entity, RotationComponent());
            }

            level.entities.push_back(entity);

            // TODO: Implement ComponentType-specific tag field.
            // WHY: The point of the TagID++ is to differentiate between multiple entities of the same type. Currently the incremented tagID gets applied incrementally to all entities.
            tagID++;
        }

        if (prefix == "#PlayerInfo") {
            TransformComponent transform;
            ModelComponent model;
            Tag tag;

            // Column order: ID, model, position, scale, rotation
            ss >> throwAwayID >> model.modelName
                    >> transform.Position.x >> transform.Position.y >> transform.Position.z
                    >> transform.Scale.x >> transform.Scale.y >> transform.Scale.z
                    >> transform.Rotation.x >> transform.Rotation.y >> transform.Rotation.z;

            tag.tagName = "Player" + std::to_string(playerId);
            tag.objectType = ObjectType::PLAYER;

            Entity player = gCoordinator.CreateEntity();
            gCoordinator.AddComponent(player, tag);
            gCoordinator.AddComponent(player, TransformComponent(transform));
            gCoordinator.AddComponent(player, PlayerComponent(playerId));
            gCoordinator.AddComponent(player, ModelComponent(model));
            level.entities.push_back(player);

            ReplayManager::OriginalPlayerPositions.push_back(transform);

            playerId++;
        }
    }

    LevelManager::levels[level.ID] = level;

    return &LevelManager::levels[level.ID];
}


void SceneParser::WriteEntityToFile(const std::string &filePath, std::vector<LevelFileData> &fileData) {
    std::cout << "Writing to level: " << LevelManager::activeLevel->ID << " at filepath: " << LevelManager::scenes[
        LevelManager::activeLevel->ID].levelFilepath << std::endl;

    // TODO: switch out the hardcoded level path with
    // Using this level file path as a placeholder while testing so i dont accidentally overwrite scene data
    // that i am actively using.
    std::ofstream newLevelFile(LevelManager::scenes[LevelManager::activeLevel->ID].levelFilepath);


    const int width = 35;

    // Define callback for parsing vec3's such as position, scale and rotation.
    auto vec3 = [](const glm::vec3 &v) {
        std::ostringstream s;
        s << v.x << " " << v.y << " " << v.z;
        return s.str();
    };

    // Make text start at the column edge instead of ending there
    newLevelFile << std::left;

    newLevelFile << defaultMetaAttributes.prefix << defaultMetaAttributes.attributes[0] << "\n";

    // The 'trailing' blank space in "#ID " is important when extracting tokens and using blank space as a delimiter
    newLevelFile << "#ID " << std::setw(2) << LevelManager::activeLevel->ID << "\n\n";

    newLevelFile << defaultMetaAttributes.prefix;

    for (int i = 1; i < defaultMetaAttributes.attributes.size(); ++i) {
        newLevelFile << std::setw(defaultMetaAttributes.indentation) << defaultMetaAttributes.attributes[i];
    }
    newLevelFile << "\n";
    newLevelFile << "\n";

    for (int i = 0; i < WorldEditor::worldEntities.size(); ++i) {
        // This is a *really* inefficient way to do it, but, hey: 'Make it work --> Make it right --> Make it fast'
        if (fileData[i].objectType == ObjectType::STATIC) {
            newLevelFile << "#M ";
            newLevelFile << std::setw(width) << fileData[i].ID << std::setw(width) << fileData[i].modelPath
                    << std::setw(width) << vec3(fileData[i].transform.Position)
                    << std::setw(width) << vec3(fileData[i].transform.Scale)
                    << std::setw(width) << vec3(fileData[i].transform.Rotation)
                    << fileData[i].texturePath << "\n";
        }

        if (fileData[i].objectType == ObjectType::PLAYER) {
            newLevelFile << "#PlayerInfo ";
            newLevelFile << std::setw(width) << fileData[i].ID << std::setw(width) << fileData[i].modelPath
                    << std::setw(width) << vec3(fileData[i].transform.Position)
                    << std::setw(width) << vec3(fileData[i].transform.Scale)
                    << std::setw(width) << vec3(fileData[i].transform.Rotation)
                    << fileData[i].texturePath << "\n";
        }
    }
}

void SceneParser::CreateLevelObject() {
    std::ofstream levelFile(LevelManager::scenes[LevelManager::activeLevel->ID].levelFilepath, std::ios::app);

    Entity entity = gCoordinator.CreateEntity();

    // Column order: ID, model, position, scale, rotation, texture
    levelFile << "#M " << entity <<
            " models/backpack/backpack.obj       "
            "0 0 0                             "
            "1 1 1                              "
            "0 0 0                              "
            "models/backpack/diffuse.jpg\n";

    Model::Load("models/backpack/backpack.obj");

    TransformComponent transform;
    transform.Position = glm::vec3(0.0f);
    transform.Scale = glm::vec3(1.0f);
    transform.Rotation = glm::vec3(0.0f);

    ModelComponent model{"models/backpack/backpack.obj"};
    std::string texturePath{"models/backpack/diffuse.jpg"};
    Tag tag;

    size_t lastSlash = model.modelName.find_last_of('/');
    size_t lastPunctuation = model.modelName.find_last_of('.');

    tag.tagName = (model.modelName.substr(lastSlash + 1, lastPunctuation - (lastSlash + 1)) +
                   std::to_string(tagID));
    tag.objectType = ObjectType::STATIC;

    gCoordinator.AddComponent(entity, tag);
    gCoordinator.AddComponent(entity, transform);
    gCoordinator.AddComponent(entity, model);

    LevelManager::activeLevel->entities.push_back(entity);

    tagID++;
}

void SceneParser::DeleteLevelObject(Entity entity) {
    auto &entities = LevelManager::activeLevel->entities;
    entities.erase(std::remove(entities.begin(), entities.end(), entity), entities.end());
    gCoordinator.DestroyEntity(entity);
}