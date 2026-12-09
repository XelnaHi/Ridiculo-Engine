//
// Created by teo95 on 2026-11-14.
//

#include "TextureLoader.h"

#include <filesystem>
#include <iostream>

#include "glad/glad.h"
#include "../stb/stb_image.h"

std::unordered_map<std::string, CachedTexture> TextureLoader::cachedTextures{};
float TextureLoader::PollTimerThreshold = 5.0f;
float TextureLoader::CurrentPollTimer = 0.0f;

bool doesTextureCacheExist(std::vector<Texture> textures, std::vector<Texture> &textures_loaded);

/*
 * A helper function that iterates over all the texture locations of the given texture type, retrieves the texture's file location and then loads and generates the texture and stores the information in a Vertex struct.
 *
 * The material object contains various texture types, such as specular and/or diffuse textures. Assimp prefixes these textures with 'aiTextureType_'.
 */
std::vector<Texture> TextureLoader::loadMaterialTextures(const std::string &directory, aiMaterial *mat,
                                                         aiTextureType type, std::string typeName,
                                                         std::vector<Texture> &textures_loaded) {
    std::vector<Texture> textures;

    if (mat == nullptr) {
        bool skip = doesTextureCacheExist(textures, textures_loaded);

        if (!skip) {
            Texture texture;

            // Helper function that loads the texture and returns the texture ID.
            texture.ID = TextureFromFile("defaultTexture.jpg", directory);

            texture.Type = typeName;
            texture.Path = "textures";

            textures.push_back(texture);
            textures_loaded.push_back(texture);
        }

        return textures;
    }

    // GetTextureCount(type) expects a texture type and returns the amount of defined textures of said type.
    for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {
        aiString str;

        // Retrieves the file location of the currently iterated over texture. Stores the result in 'str'.
        mat->GetTexture(type, i, &str);

        bool skip = doesTextureCacheExist(textures, textures_loaded);

        if (!skip) {
            Texture texture;

            // Helper function that loads the texture and returns the texture ID.
            texture.ID = TextureFromFile(str.C_Str(), directory);

            texture.Type = typeName;
            texture.Path = str.C_Str();

            textures.push_back(texture);
            textures_loaded.push_back(texture);
        }
    }
    return textures;
}


/*
 * This helper function that loads a texture file from a folder assumes that the texture file is located relative to where the model is.
 * Below is an example of how the texture reader expects the .obj, .mtl and textures are expected to be placed;
 * - models/backpack/backpack.obj
 * - models/backpack/backpack.mtl
 * - models/backpack/normal.jpg
 * - models/backpack/normal.diffuse
 * - models/backpack/normal.roughness
 * - etc
 */
unsigned int TextureLoader::TextureFromFile(const char *path, const std::string &directory, bool gamma) {
    std::string filename = std::string(path);
    filename = directory + '/' + filename;

    std::cout << "texture path: " << filename << std::endl;

    if (cachedTextures.contains(filename)) {
        std::cout << "Returning cached Texture ID handle for: " << filename << std::endl;
        return cachedTextures[filename].textureID;
    }

    unsigned int textureID;
    // This returns a handle to a texture object on the GPU. This is separate from the texture slot onto which
    // a texture gets bound to.
    glGenTextures(1, &textureID);

    UploadTexture(textureID, filename);


    std::filesystem::file_time_type timestamp = std::filesystem::last_write_time(filename);
    cachedTextures[filename].textureID = textureID;
    cachedTextures[filename].lastWriteTime = timestamp;
    cachedTextures[filename].texturePath = path;

    return textureID;
}

void TextureLoader::UploadTexture(unsigned int id, const std::string &filename) {
    int width, height, nrComponents;
    unsigned char *data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);
    if (data) {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, id);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    } else {
        std::cout << "Texture failed to load at path: " << filename << std::endl;
        stbi_image_free(data);
    }
}

std::unordered_map<std::string, CachedTexture> &TextureLoader::GetCachedTextures() {
    return cachedTextures;
}

std::vector<std::string> TextureLoader::GetFilesInDirectory(const std::string &directory) {
    if (!std::filesystem::exists(directory) || !std::filesystem::is_directory(directory)) {
        std::cout << "Tried to query something that is not a folder, or a folder that does not exist." << std::endl;
        return {};
    }

    std::vector<std::string> textureFiles;

    for (const auto &entry: std::filesystem::directory_iterator(directory)) {
        // Skip potential subfolders
        if (!entry.is_regular_file()) {
            continue;
        }

        std::string filename = entry.path().filename().string();

        textureFiles.push_back(filename);
    }
    return textureFiles;
}

void TextureLoader::PollTextureUpdates(const float deltaTime) {
    CurrentPollTimer += deltaTime;
    if (CurrentPollTimer >= PollTimerThreshold) {
        UpdateTextures("textures");
        CurrentPollTimer = 0.0f;
    }
}

void TextureLoader::UpdateTextures(const std::string &folder) {
    namespace fs = std::filesystem;
    std::error_code ec;

    for (const auto &entry: fs::directory_iterator(folder, ec)) {
        if (!entry.is_regular_file(ec)) {
            continue;
        }

        const std::string key = folder + '/' + entry.path().filename().string();
        const std::filesystem::file_time_type lastWritten = entry.last_write_time(ec);

        // Returns an iterator to the matching entry.
        auto textureIterator = cachedTextures.find(key);

        // Texture not yet present within the cache, meaning it is likely a newly added texture
        if (textureIterator == cachedTextures.end()) {
            std::string textureName = entry.path().filename().string();
            // Upload the texture and cache it.
            TextureFromFile(textureName.c_str(), folder);
        }
        // Pre-existing texture has been modified.
        else if (lastWritten > textureIterator->second.lastWriteTime) {

            // Update (upload) new texture data to the same texture slot
            UploadTexture(textureIterator->second.textureID, key);

            // Update the 'last written' timestamp for the texture
            textureIterator->second.lastWriteTime = lastWritten;
        }
    }
}


bool doesTextureCacheExist(std::vector<Texture> textures, std::vector<Texture> &textures_loaded) {
    for (unsigned int j = 0; j < textures_loaded.size(); j++) {
        // strcmp(..) compares two null-terminated strings and returns 0 if they are equal, or a negative value if the first string precedes the second, and a positive value if the first string follows the second.
        // The comparison is case-sensitive and is basd on the ASCII values of the characters. Returns undefined behavior if one at least one of the strings is not a pointer to a null-terminated string.
        if (std::strcmp(textures_loaded[j].Path.data(), "textures") == 0) {
            // Strings were equal, meaning the texture has already been loaded. Store the loaded texture string.
            textures.push_back(textures_loaded[j]);
            return true;
        }
    }
    return false;
}
