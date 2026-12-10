//
// Created by Teo on 2026-11-23.
//
#include "InputSystem.h"

#include "../ECS/Systems/RenderSystem.h"
#include "../GameState/GameState.h"
#include "../Levels/LevelManager.h"
#include "../Replay/ReplayManager.h"

static void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);


InputSystem::InputSystem(GLFWwindow *window, RenderSystem &renderSystem) : window(window), renderSystem(renderSystem) {
    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, key_callback);
}


bool InputSystem::IsKeyDown(const int key) const {
    return key != -1 && glfwGetKey(window, key) == GLFW_PRESS;
}

RenderSystem & InputSystem::GetRenderSystem() const {
    return renderSystem;
}


static void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    auto* input = static_cast<InputSystem*>(glfwGetWindowUserPointer(window));

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }


    if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
        LevelManager::SwitchLevel(0, input->GetRenderSystem());
    }

    if (key == GLFW_KEY_2 && action == GLFW_PRESS) {
        LevelManager::SwitchLevel(1, input->GetRenderSystem());
    }

    if (key == GLFW_KEY_3 && action == GLFW_PRESS) {
        LevelManager::SwitchLevel(2, input->GetRenderSystem());
    }

    if (key == GLFW_KEY_F && action == GLFW_PRESS) {
        GameState::RemovePlayer();
    }

    if (key == GLFW_KEY_X && action == GLFW_PRESS) {
        GameState::AddPlayer(window);
    }

    if (key == GLFW_KEY_R && action == GLFW_PRESS) {
        ReplayManager::StartOrStopRecording();
    }

    if (key == GLFW_KEY_T && action == GLFW_PRESS) {
        ReplayManager::StartReplay();
    }

    if (key == GLFW_KEY_G && action == GLFW_PRESS) {
        ReplayManager::ExitReplay();
    }

    if (key == GLFW_KEY_L && action == GLFW_PRESS) {
        ReplayManager::SaveReplayFile();
    }
}
