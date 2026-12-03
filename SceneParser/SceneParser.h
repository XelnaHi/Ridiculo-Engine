//
// Created by teo95 on 2026-11-19.
//

#ifndef RIDICULOENGINE_SCENEPARSER_H
#define RIDICULOENGINE_SCENEPARSER_H
#include <array>
#include <string>
#include <vector>

#include "../ECS/Components/TransformComponent.h"
#include "../ECS/Entity/Entity.h"
#include "../ECS/Entity/ObjectType.h"

struct Level;


struct DefaultLevelMetaAttributes {
    const std::array<std::string, 5> attributes{
        "Level ID","Model Path", "Position", "Scale", "Texture"
    };

    const std::string prefix{"//"};
    long long indentation{35};

};

struct LevelFileData {
    Entity ID;
    TransformComponent transform;
    std::string texturePath;
    std::string modelPath;
    ObjectType objectType;

    inline void ClearFileData() {
        transform.Position = glm::vec3(0.0f, 0.0f, 0.0f);
        transform.Scale = glm::vec3(1.0f, 1.0f, 1.0f);
        texturePath = "";
        modelPath = "";
        objectType = ObjectType::STATIC;
    }
};

class SceneParser {
public:
    static void ParseSceneFile(const std::string& filePath);
    static Level* ParseLevel(unsigned int id, const std::string& levelFilepath);
    static void WriteEntityToFile(const std::string &filePath, std::vector<LevelFileData> &fileData);
    static void CreateLevelObject();
    static void DeleteLevelObject(Entity entity);

private:
    static int tagID;
    static DefaultLevelMetaAttributes defaultMetaAttributes;


    // This ID is only intended for level file entity lookup when deleting an entity
    static int throwAwayID;
};


#endif //RIDICULOENGINE_SCENEPARSER_H
