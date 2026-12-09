//
// Created by Teo on 2026-12-08.
//

#include "ShaderProgram.h"

#include <iostream>

ShaderProgram::ShaderProgram(std::string& vs_name, std::string& fs_name)
    : vs_name(vs_name), fs_name(fs_name)
{

}

bool ShaderProgram::Link(GLuint vertex, GLuint fragment) {
    // Shader program
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    glLinkProgram(program);

    glDetachShader(program, vertex);
    glDetachShader(program, fragment);

    // Get linking errors if any
    int success;
    char infoLog[512];

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM_LINKING_FAILURE\n" << infoLog << std::endl;

        glDeleteProgram(program);
        return false;
    }

    glDeleteProgram(ID);
    ID = program;
    return true;
}

void ShaderProgram::use() {
    glUseProgram(ID);
}

void ShaderProgram::setBool(const std::string &name, bool value) const {
    glUniform1i(glGetUniformLocation(ID, name.c_str()), (int) value);
}

void ShaderProgram::setInt(const std::string &name, int value) const {
    glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void ShaderProgram::setFloat(const std::string &name, float value) const {
    glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void ShaderProgram::setInvert(const std::string &name, int value) const {
    glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void ShaderProgram::setColorRGBA(const std::string &name, float r, float g, float b, float a) const {
    glUniform4f(glGetUniformLocation(ID, name.c_str()), r, g, b, a);
}