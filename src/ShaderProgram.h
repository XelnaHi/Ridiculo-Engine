//
// Created by Teo on 2026-12-08.
//

#ifndef RIDICULOENGINE_SHADERPROGRAM_H
#define RIDICULOENGINE_SHADERPROGRAM_H
#include <map>
#include <string>

#include "glad/glad.h"


class ShaderProgram {
public:
    ShaderProgram(std::string& vs_name, std::string& fs_name);
    bool Link(GLuint vertex, GLuint fragment);

    GLuint ID = 0;
    std::string vs_name;
    std::string fs_name;
    std::map<std::string, GLuint> uniform_locations;


    // Use/activate the program
    void use();

    // Uniform Utility
    void setBool(const std::string &name, bool value) const;
    void setFloat(const std::string &name, float value) const;
    void setInt(const std::string &name, int value) const;
    void setInvert(const std::string &name, int value) const;
    void setColorRGBA(const std::string &name, float r, float g, float b, float a) const;

};


#endif //RIDICULOENGINE_SHADERPROGRAM_H
