//
// Created by Teo on 2026-12-08.
//

#include "Shader.h"

#include <fstream>
#include <iostream>
#include <sstream>

Shader::Shader(GLenum type, const char *shaderPath) : is_dirty(true), type(type), path(shaderPath) {
    name = std::filesystem::path(path).filename().string();

    std::error_code ec;
    last_modified = std::filesystem::last_write_time(path, ec);

    Compile();
}

bool Shader::Compile() {
    const char *typeName = (type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT";

    // STEP 1 - Retrieve vertex/fragment source code from filepaths
    std::string shaderCode;
    std::ifstream shaderFile;

    // Ensure ifstream objects can throw exceptions
    shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try {
        // Open files
        shaderFile.open(path);
        std::stringstream shaderStream;

        // Read file's buffer contents into streams
        shaderStream << shaderFile.rdbuf();

        // close file handlers
        shaderFile.close();

        // Convert stream into string
        shaderCode = shaderStream.str();
    } catch (std::ifstream::failure &e) {
        std::cout << "ERROR::" << typeName << "_SHADER::FILE_NOT_SUCCESFULLY_READ\n" << e.what() << std::endl;
        return false;
    }

    const char *charShaderCode = shaderCode.c_str();

    // STEP 2 - Compile shaders
    unsigned int shader;
    int success = 0;
    char infoLog[512] = {};

    // Vertex shader
    shader = glCreateShader(type);
    glShaderSource(shader, 1, &charShaderCode, NULL);
    glCompileShader(shader);

    // Get vertex errors if any
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "ERROR::" << typeName << "_SHADER::" << typeName << "_COMPILATION_ERROR\n" << infoLog << std::endl;

        glDeleteShader(shader);
        return false;
    }

    glDeleteShader(pos);
    pos = shader;

    return true;
}
