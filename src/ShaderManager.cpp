//
// Created by Teo on 2026-12-09.
//

#include "ShaderManager.h"

#include <filesystem>

std::map<std::string, Shader> ShaderManager::shaders{};
std::map<std::string, ShaderProgram> ShaderManager::programs{};

float ShaderManager::CurrentPollTimer = 0.0f;
float ShaderManager::PollTimerThreshold = 5.0f;

void ShaderManager::Init() {
    LoadProgram("HouseShader", "shaders/2DHouse/vHouse.glsl", "shaders/2DHouse/fHouse.glsl");


    LoadProgram("SuzanneShader", "shaders/Week3/vSuzanne.glsl", "shaders/Week3/fSuzanne.glsl");

    LoadProgram("AssimpTextureShader", "shaders/Week3/TextureShaders/vAssimpTextureShader.glsl",
                "shaders/Week3/TextureShaders/fAssimpTextureShader.glsl");

    LoadProgram("CombinedShader", "shaders/Week3/TextureNormalCombinedShaders/vAssimpCombinedShader.glsl",
                "shaders/Week3/TextureNormalCombinedShaders/fAssimpCombinedShader.glsl");
}

void ShaderManager::PollShaderUpdate(const float deltaTime) {
    CurrentPollTimer += deltaTime;
    if (CurrentPollTimer >= PollTimerThreshold) {
        CurrentPollTimer = 0.0f;
        HotReload();
    }
}

void ShaderManager::HotReload() {

    // Compare file write times and mark shader as dirty if the write times dont match
    for (auto &[name, shader] : shaders) {

        std::error_code ec;
        auto newWriteTime = std::filesystem::last_write_time(shader.path, ec);

        if (ec || newWriteTime == shader.last_modified) {
            continue;
        }

        shader.last_modified = newWriteTime;

        // Changes have been made to the file. The re-compilation of the shader will cause a potential out-of-sync
        // between attached vertex and fragment shaders. This is fixed in the next loop, where we re-link the updated
        // shaders.
        if (shader.Compile()) {
            shader.is_dirty = true;
        }
    }

    // Check all programs, using the linked shaders' names as key lookup, which gets set during LoadProgram.
    for (auto &[name, program] : programs) {
        Shader &vertex = shaders.at(program.vs_name);
        Shader &fragment = shaders.at(program.fs_name);

        // Vertex and fragment shaders are potentially out-of-sync, so we re-Link the re-compiled shaders
        if (vertex.is_dirty || fragment.is_dirty) {
            program.Link(vertex.pos, fragment.pos);
        }
    }

    // Clear the dirty flags at the end. If we clear them earlier we risk only re-linking shaders that are shared by
    // several programs once, leaving the rest of the programs using the dirty, and possibly out-of-sync shaders
    // from before re-compilation.
    for (auto &[name, shader] : shaders) {
        shader.is_dirty = false;
    }
}

void ShaderManager::LoadProgram(const std::string &name, const std::string &vertex_shader,
                                const std::string &fragment_shader) {

    // Using the full path as key to avoid potential name clashes.
    // For example, storing only the file name as key would mean a map key conflict given these two shaders;
    // ___
    // A) shaders/someShader/basic.vs
    // B) shaders/SomeOTHERShader/basic.vs
    // ___
    // However, using the full paths would, hopefully obviously, avoid key conflicts.
    std::string vertex_name = vertex_shader;
    std::string fragment_name = fragment_shader;

    // As we declare the element type held by the <key, value> pair in the map, we can use try_emplace
    // (std::map member function) to create an instance of the type, supplying it the necessary constructor arg
    // and store it in the map in the same go.

    // This line creates a vertex shader object, providing the shader type and the const char* path to the shader file
    // (second and third argument). The first argument is the key used to store the resulting shader object under.
    // The '.first->second' is us using the returned iterator to the newly created object, which we use to assign
    // our vertex reference to. If the key already existed, try_emplace returns an iterator to that object within the
    // map instead.

    // NOTE: this only creates an object in the map if the key used to create the key-val pair doesnt already exist.
    Shader & vertex = shaders.try_emplace(vertex_name, GL_VERTEX_SHADER, vertex_shader.c_str()).first->second;
    Shader & fragment = shaders.try_emplace(fragment_name, GL_FRAGMENT_SHADER, fragment_shader.c_str()).first->second;

    ShaderProgram &program = programs.try_emplace(name, vertex_name, fragment_name).first->second;
    program.Link(vertex.pos, fragment.pos);
}

ShaderProgram &ShaderManager::GetProgram(const std::string &name) {
    return programs.at(name);
}
