//
// Created by teo95 on 2026-11-14.
//

#ifndef RIDICULOENGINE_TEXTURELOADER_H
#define RIDICULOENGINE_TEXTURELOADER_H
#include <string>
#include <unordered_map>
#include <vector>

#include "Mesh.h"
#include "assimp/material.h"


struct CachedTexture {
    unsigned int textureID{};
    std::string texturePath;
    std::filesystem::file_time_type lastWriteTime{};

    [[nodiscard]] bool isStale() const {
        std::error_code ec;
        const auto timeOnDisk = std::filesystem::last_write_time(texturePath, ec);

        return !ec && timeOnDisk > lastWriteTime;
    }
};

class TextureLoader {
public:
    static std::vector<Texture> loadMaterialTextures(const std::string& directory, aiMaterial *mat, aiTextureType type, std::string typeName, std::vector<Texture> &loaded_textures);

    static unsigned int TextureFromFile(const char *path, const std::string &directory, bool gamma = false);
    static void UploadTexture(unsigned int id, const std::string &filename);

    static std::unordered_map<std::string, CachedTexture>& GetCachedTextures();

    static std::vector<std::string> GetFilesInDirectory(const std::string& directory);


    static void PollTextureUpdates(float deltaTime);

private:
    static float PollTimerThreshold;
    static float CurrentPollTimer;
    static void UpdateTextures(const std::string &folder);
    static std::unordered_map<std::string, CachedTexture> cachedTextures;
};


#endif //RIDICULOENGINE_TEXTURELOADER_H
