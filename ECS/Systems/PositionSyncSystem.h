//
// Created by Teo on 2026-11-28.
//

#ifndef RIDICULOENGINE_POSITIONSYNCSYSTEM_H
#define RIDICULOENGINE_POSITIONSYNCSYSTEM_H

class PositionSyncSystem : public System {
public:
    static constexpr float printThreshold = 1.0f;
    float timePassed = 0.0f;

    void SyncPositions(float deltaTime) {
        for (auto const &entity: mEntities) {
            auto playerComp = gCoordinator.GetComponent<PlayerComponent>(entity);
           const unsigned int playerID = playerComp.slot;

            const Camera &cam = GameState::players[playerID].player->camera;
            const glm::vec3 cameraPos = cam.Position;
            const glm::vec3 cameraRot = cam.Front;

            auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
            transform.Position = cameraPos;
            transform.yaw = glm::degrees(atan2(cameraRot.x, cameraRot.z));

            timePassed += deltaTime;
            if (timePassed >= printThreshold)
            {
                std::cout << "Player " << playerID << " is at position: (" << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z <<
                        ") and is looking at (" << cameraRot.x << ", " << cameraRot.y << ", " << cameraRot.z << ")" << std::endl;
                timePassed = 0.0f;
            }
        }
    }
};

#endif //RIDICULOENGINE_POSITIONSYNCSYSTEM_H
