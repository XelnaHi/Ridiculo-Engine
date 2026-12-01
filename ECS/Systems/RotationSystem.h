//
// Created by Teo on 2026-11-29.
//

#ifndef RIDICULOENGINE_ROTATIONSYSTEM_H
#define RIDICULOENGINE_ROTATIONSYSTEM_H
#include "System.h"
#include "../Components/TransformComponent.h"
#include "../ECS/Coordinator/Coordinator.h"



class RotationSystem : public System {
public:
    void RotateHorizontally(float deltaTime) {
        for (auto const& entity : mEntities) {

            auto& transformComp = gCoordinator.GetComponent<TransformComponent>(entity);
            transformComp.yaw += deltaTime * turnSpeed;
        }
    }

private:
    static constexpr float turnSpeed = 20.0f;
};

#endif //RIDICULOENGINE_ROTATIONSYSTEM_H
