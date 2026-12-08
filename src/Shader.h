//
// Created by Teo on 2026-12-08.
//

#ifndef RIDICULOENGINE_SHADER_H
#define RIDICULOENGINE_SHADER_H
#include <filesystem>

#include "glad/glad.h"


class Shader {
public:

    Shader(GLenum type, const char* shaderPath);

    GLenum type;
    std::filesystem::file_time_type lastModified;
    bool isDirty;
    std::string path;
    std::string name;
    std::string source;
    GLuint pos;



};


#endif //RIDICULOENGINE_SHADER_H
