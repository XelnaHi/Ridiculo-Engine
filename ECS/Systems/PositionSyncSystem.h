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

            std::cout << "Camera Position: (" << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << ")" << ". Rotation: (" << cameraRot.x << ", " << cameraRot.y << ", " << cameraRot.z << ")" << std::endl;

            auto &transform = gCoordinator.GetComponent<TransformComponent>(entity);
            transform.Position = cameraPos;

            transform.Rotation.y = glm::degrees(atan2(cameraRot.x, cameraRot.z));
            transform.Rotation.x = -glm::degrees(asin(glm::clamp(cameraRot.y, -1.0f, 1.0f))); // pitch
            transform.Rotation.z = 0.0f;
        }
    }
};

#endif //RIDICULOENGINE_POSITIONSYNCSYSTEM_H
