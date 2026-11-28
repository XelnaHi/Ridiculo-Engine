//
// Created by Teo on 2026-11-23.
//
#include "InputSystem.h"

#include "../ECS/Systems/RenderSystem.h"
#include "../GameState/GameState.h"
#include "../Levels/LevelManager.h"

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

    // TODO: refactor how perspective/orthographic is handled
    // if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
    //     Renderer::isPerspective = !Renderer::isPerspective;
    //     Renderer::isProjectionDirty = true;
    // }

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
}
