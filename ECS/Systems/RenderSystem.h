//
// Created by Teo on 2026-11-27.
//

#ifndef RIDICULOENGINE_DRAWSYSTEM_H
#define RIDICULOENGINE_DRAWSYSTEM_H
#include "System.h"
#include "../Components/ModelComponent.h"
#include "../Components/TransformComponent.h"
#include "../Coordinator/Coordinator.h"
#include "../../model_loader/Model.h"
#include "../../src/ShaderProgram.h"
#include "../Components/TextureComponent.h"
#include "../Components/PlayerComponent.h"

extern Coordinator gCoordinator;

class RenderSystem : public System {
public:
    void Draw(ShaderProgram &program, int playerID) {
        for (auto entity: mEntities) {
            yaw = 0.0f;

            // Check if the entity has a player component
            if (gCoordinator.HasComponent<PlayerComponent>(entity)) {
                // If this is the owning player, dont render the model of the owner entity
                if (gCoordinator.GetComponent<PlayerComponent>(entity).slot == playerID) {
                    // Skip to next iteration of entities
                    continue;
                }
            }

            auto &modelComp = gCoordinator.GetComponent<ModelComponent>(entity);
            auto &transform = gCoordinator.GetComponent<TransformComponent>(entity);

            unsigned int overrideDiffuseID = 0;
            if (gCoordinator.HasComponent<TextureComponent>(entity)) {
                overrideDiffuseID = gCoordinator.GetComponent<TextureComponent>(entity).textureID;
            }

            Model *model = Model::GetModel(modelComp.modelName);

            if (model) {
                model->draw(program, transform.Position, transform.Rotation, transform.Scale, overrideDiffuseID);
            }
        }
    }

    void LoadModels() {
        for (auto entity: mEntities) {
            auto &modelComp = gCoordinator.GetComponent<ModelComponent>(entity);
            Model::Load(modelComp.modelName);
        }
    }

private:
    float yaw = 0.0f;
};

#endif //RIDICULOENGINE_DRAWSYSTEM_H
