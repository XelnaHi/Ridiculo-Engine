//
// Created by teo95 on 2026-11-19.
//

#ifndef RIDICULOENGINE_LEVELMANAGER_H
#define RIDICULOENGINE_LEVELMANAGER_H
#include <map>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "../ECS/Entity/Entity.h"

class RenderSystem;
class Player;
struct GameObject;

struct Scene {
    std::string sceneName;
    std::string levelFilepath;
};

struct Level {
    unsigned int ID{};
    std::string levelName;
    std::vector<Entity> entities;
};


class LevelManager {
public:
    static Level* Activate(unsigned int id);

    static std::vector<Scene> scenes;
    static std::map<unsigned int, Level> levels;
    static Level* activeLevel;
    static void SwitchLevel(unsigned int id, RenderSystem& renderSystem);
    static void ClearLevel();
};


#endif //RIDICULOENGINE_LEVELMANAGER_H
