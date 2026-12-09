//
// Created by Teo on 2026-11-10.
//

#ifndef RIDICULOENGINE_MODEL_H
#define RIDICULOENGINE_MODEL_H
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

#include "Mesh.h"
#include "../src/ShaderProgram.h"
#include "assimp/scene.h"


class Mesh;
class Shader;

class Model {
public:
    Model(const std::string &path);

    static Model *Load(const std::string &path);

    void draw(ShaderProgram & program, const glm::vec3 &pos, const glm::vec3 &rotation,
              const glm::vec3 &scale, unsigned int overrideDiffuseID = 0);

    std::string objModelName;

    static Model *GetModel(const std::string &key);


    static std::unordered_map<std::string, Model *> GetModels();

    // I really dont like that this function belongs to Model. This feels like it belongs in some sort of OBJ loader.
    // I'm getting closer to a real need for refactoring Assimp logic to more separate pieces. The Learnopengl setup for
    // Assimp model loading is feeling more and more tightly coupled.
    //--
    // For now, models always exist within the "models" folder, but that might change later, hence why I take in a
    // string parameter, used to start our folder/subfolder file search.
    static std::vector<std::string> GetModelFiles(const std::string& parentDirectory);

    static void PollObjUpdates();

    static float PollTimerThreshold;
    static float CurrentPollTimer;

private:
    std::vector<Mesh> meshes;
    std::string parentDirectory;
    std::vector<Texture> textures_loaded;

    void loadModel(const std::string &path);

    // 'ai' stands for 'Assimp'
    void processNode(aiNode *node, const aiScene *scene);

    Mesh processMesh(aiMesh *mesh, const aiScene *scene);

    // Map key
    std::string modelPath;
    // Used to determine if a file has been modified more recently and thus is eligible for hot reloading.
    std::filesystem::file_time_type lastWriteTime;

    [[nodiscard]] bool isStale() const;

    static std::unordered_map<std::string, Model *> cachedModels;
};


#endif //RIDICULOENGINE_MODEL_H
