//
// Created by Teo on 2026-12-08.
//

#ifndef RIDICULOENGINE_SHADER_H
#define RIDICULOENGINE_SHADER_H
#include <filesystem>

#include "glad/glad.h"
#include <string>

class Shader {
public:

    Shader(GLenum type, const char* shaderPath);

    GLenum type;
    std::filesystem::file_time_type last_modified;;
    bool is_dirty;
    std::string path;
    std::string name;
    std::string source;
    GLuint pos = 0;

bool Compile();

};


#endif //RIDICULOENGINE_SHADER_H
