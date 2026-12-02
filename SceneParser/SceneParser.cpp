//
// Created by teo95 on 2026-11-19.
//

#include "SceneParser.h"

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
#include "../model_loader/TextureLoader.h"

extern Coordinator gCoordinator;

DefaultLevelMetaAttributes SceneParser::defaultMetaAttributes;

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
    int tagId = 0;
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

            ss >> model.modelName >> transform.Position.x >> transform.Position.y >> transform.Position.z >> transform.
                    Scale.x >> transform.Scale.y >> transform.Scale.z >> texturePath;


            size_t lastSlash = model.modelName.find_last_of('/');
            size_t lastPunctuation = model.modelName.find_last_of('.');

            Tag tag(model.modelName.substr(lastSlash + 1, lastPunctuation - (lastSlash + 1)) + std::to_string(tagId));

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
            tagId++;
        }

        if (prefix == "#PlayerInfo") {
            TransformComponent transform;
            ModelComponent model;

            ss >> model.modelName >> transform.Position.x >> transform.Position.y >>
                    transform.Position.z >> transform.Scale.x >> transform.Scale.y >> transform.Scale.z;


            Entity player = gCoordinator.CreateEntity();
            level.entities.push_back(player);
            gCoordinator.AddComponent(player, Tag("Player" + std::to_string(playerId)));
            gCoordinator.AddComponent(player, TransformComponent(transform));
            gCoordinator.AddComponent(player, PlayerComponent(playerId));
            gCoordinator.AddComponent(player, ModelComponent(model));

            playerId++;
        }
    }

    LevelManager::levels[level.ID] = level;

    return &LevelManager::levels[level.ID];
}

void SceneParser::UpdateLevel(const std::string &levelFilepath) {
    std::cout << "Current level is: " << LevelManager::activeLevel->ID << std::endl;
}

void SceneParser::WriteMetaAttributes(const std::string &filePath, LevelFileData &fileData) {
    std::cout << "Writing to level: " << LevelManager::activeLevel->ID << " at filepath: " << LevelManager::scenes[
        LevelManager::activeLevel->ID].levelFilepath << std::endl;

    // TODO: switch out the hardcoded level path with
    // Using this level file path as a placeholder while testing so i dont accidentally overwrite scene data
    // that i am actively using.
    std::ofstream newLevelFile("Levels/testLevel.txt");

    newLevelFile << defaultMetaAttributes.prefix << defaultMetaAttributes.attributes[0] << "\n";
    newLevelFile << "#ID" << std::setw(2) << LevelManager::activeLevel->ID << "\n";

    newLevelFile << defaultMetaAttributes.prefix;

    for (int i = 1; i < defaultMetaAttributes.attributes.size(); ++i) {
        // If we are parsing the first token, we dont really wanna create a lot of indentation set from the first
        // prefix.
        if (i == 1) {
            newLevelFile << defaultMetaAttributes.attributes[i];
        } else {
            newLevelFile << std::setw(defaultMetaAttributes.indentation) << defaultMetaAttributes.attributes[i];
        }

        newLevelFile << "#M" << std::setw(2) << fileData.modelPath << std::setw(defaultMetaAttributes.indentation) <<
                fileData.transform.Position.x << std::setw(2) << fileData.transform.Position.y << std::setw(2) <<
                fileData.transform.Position.z << std::setw(defaultMetaAttributes.indentation) << fileData.transform.
                Scale.x << std::setw(2) << fileData.transform.Scale.y << std::setw(2) <<
                fileData.transform.Scale.z << std::setw(defaultMetaAttributes.indentation) << fileData.texturePath << "\n";
    }
}
