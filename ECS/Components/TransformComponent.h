//
// Created by Teo on 2026-11-24.
//

#ifndef RIDICULOENGINE_TRANSFORM_H
#define RIDICULOENGINE_TRANSFORM_H
#include "glm/glm.hpp"

struct TransformComponent {
    glm::vec3 Position{0.0f};
    glm::vec3 Scale{1.0f};
    glm::vec3 Rotation{0.0f};
    float yaw{};

    /* Leaving rotation out of ECS conversion because I feel I might need to think harder here
     */
    // glm::vec3 Rotation;
};
#endif //RIDICULOENGINE_TRANSFORM_H
