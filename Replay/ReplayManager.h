//
// Created by Teo on 2026-12-10.
//

#ifndef RIDICULOENGINE_REPLAYMANAGER_H
#define RIDICULOENGINE_REPLAYMANAGER_H
#include <vector>

#include "../ECS/Components/TransformComponent.h"
#include "../InputSystem/InputSystem.h"

struct FrameInput {
    float frameTime{0};
    PlayerInput playerInput{};
};

enum RecorderMode {
    IDLE,
    RECORDING,
    PLAYBACK
};

struct PlayerStartState {
    glm::vec3 position;
    float yaw;
    float pitch;
};


class ReplayManager {
public:
    inline static int ReplayPosition = 0;

    inline static std::vector<FrameInput> ReplayInputs{};

    inline static RecorderMode RecorderMode{IDLE};

    static void Reset();

    inline static std::vector<TransformComponent> OriginalPlayerPositions{};
    inline static std::vector<PlayerStartState> PlayerStartStates{};

    static void StartOrStopRecording();

    static void StartReplay();

    static void ExitReplay();

private:
    static void StartRecording();

    static void StopRecording();
};


#endif //RIDICULOENGINE_REPLAYMANAGER_H
