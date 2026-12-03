//
// Created by Teo on 2026-11-10.
//

#ifndef RIDICULOENGINE_MODEL_H
#define RIDICULOENGINE_MODEL_H
#include <string>
#include <unordered_map>
#include <vector>

#include "Mesh.h"
#include "assimp/scene.h"


class Mesh;
class Shader;

class Model {
public:
    Model(const std::string &path);

    static Model *Load(const std::string &path);

    void draw(Shader &shader, const glm::vec3 &pos, float rot, const glm::vec3 &scale = glm::vec3(1.0f, 1.0f, 1.0f),
              unsigned int overrideDiffuseID = 0);

    std::string objModelName;

    static Model *GetModel(const std::string &key);


    static std::unordered_map<std::string, Model *> GetModels();

private:
    std::vector<Mesh> meshes;
    std::string directory;
    std::vector<Texture> textures_loaded;

    void loadModel(const std::string &path);

    // 'ai' stands for 'Assimp'
    void processNode(aiNode *node, const aiScene *scene);

    Mesh processMesh(aiMesh *mesh, const aiScene *scene);

    static std::unordered_map<std::string, Model *> cachedModels;
};


#endif //RIDICULOENGINE_MODEL_H
