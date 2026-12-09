//
// Created by Teo on 2026-12-09.
//

#ifndef RIDICULOENGINE_SHADERMANAGER_H
#define RIDICULOENGINE_SHADERMANAGER_H
#include <string>

#include "ShaderProgram.h"
#include "Shader.h"


class ShaderManager {
public:
    static void Init();
    static void PollShaderUpdate(float deltaTime);
    static void LoadProgram(const std::string& name, const std::string& vertex_shader, const std::string& fragment_shader);
    static ShaderProgram & GetProgram(const std::string& name);

    static std::map<std::string, Shader> shaders;
    static std::map<std::string, ShaderProgram> programs;

private:
    static float PollTimerThreshold;
    static float CurrentPollTimer;
    static void HotReload();
};


#endif //RIDICULOENGINE_SHADERMANAGER_H
