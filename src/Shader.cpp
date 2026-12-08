//
// Created by Teo on 2026-12-08.
//

#include "Shader.h"

#include <fstream>
#include <iostream>

Shader::Shader(GLenum type, const char *shaderPath) : isDirty(false), type(type), path(shaderPath) {
    // STEP 1 - Retrieve vertex/fragment source code from filepaths
    std::string shaderCode;
    std::ifstream shaderFile;

    // Ensure ifstream objects can throw exceptions
    shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try {
        // Open files
        shaderFile.open(shaderPath);
        std::stringstream shaderStream;

        // Read file's buffer contents into streams
        shaderStream << shaderFile.rdbuf();

        // close file handlers
        shaderFile.close();

        // Convert stream into string
        shaderCode = shaderStream.str();
    } catch (std::ifstream::failure &e) {
        std::cout << "ERROR::" << type << "_SHADER::FILE_NOT_SUCCESFULLY_READ\n" << e.what() << std::endl;
    }

    const char *charShaderCode = shaderCode.c_str();

    // STEP 2 - Compile shaders
    unsigned int shader;
    int success;
    char infoLog[512];

    // Vertex shader
    shader = glCreateShader(type);
    glShaderSource(shader, 1, &charShaderCode, NULL);
    glCompileShader(shader);

    // Get vertex errors if any
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "ERROR::" << type << "_SHADER::" << type << "_COMPILATION_ERROR\n" << infoLog << std::endl;
    }

    pos = shader;
}