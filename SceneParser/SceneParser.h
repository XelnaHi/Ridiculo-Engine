//
// Created by teo95 on 2026-11-19.
//

#ifndef RIDICULOENGINE_SCENEPARSER_H
#define RIDICULOENGINE_SCENEPARSER_H
#include <array>
#include <string>
#include <vector>

#include "../ECS/Components/TransformComponent.h"

struct Level;


struct DefaultLevelMetaAttributes {
    const std::array<std::string, 5> attributes{
        "Level ID","Model Path", "Position", "Scale", "Texture"
    };

    const std::string prefix{"//"};
    long long indentation{35};

};

struct LevelFileData {
    TransformComponent transform;
    std::string texturePath;
    std::string modelPath;
};

class SceneParser {
public:
    static void ParseSceneFile(const std::string& filePath);
    static Level* ParseLevel(unsigned int id, const std::string& levelFilepath);
    static void UpdateLevel(const std::string &levelFilepath);
    static void WriteEntityToFile(const std::string &filePath, std::vector<LevelFileData> &fileData);

private:
    static DefaultLevelMetaAttributes defaultMetaAttributes;
};


#endif //RIDICULOENGINE_SCENEPARSER_H
