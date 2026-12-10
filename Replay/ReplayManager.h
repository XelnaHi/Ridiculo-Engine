//
// Created by Teo on 2026-12-10.
//

#ifndef RIDICULOENGINE_REPLAYMANAGER_H
#define RIDICULOENGINE_REPLAYMANAGER_H
#include <complex.h>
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

struct ReplayFileSaveFormat {
    std::vector<FrameInput> ReplayInputs{};
    std::vector<PlayerStartState> PlayerStartStates{};

    void Reset() {
        ReplayInputs.clear();
        PlayerStartStates.clear();
    }
};


class ReplayManager {
public:
    inline static int ReplayPosition = 0;

    inline static RecorderMode RecorderMode{IDLE};

    inline static std::vector<FrameInput> ReplayInputs{};

    inline static std::vector<PlayerStartState> PlayerStartStates{};

    inline static ReplayFileSaveFormat ReplayFileSaveFormat{};

    static void Reset();

    static void StartOrStopRecording();

    static void StartReplay();

    static void ExitReplay();

    static void SaveReplayFile();

    static bool LoadReplayFile(const std::string &filepath);


private:
    static void StartRecording();

    static void StopRecording();
};


#endif //RIDICULOENGINE_REPLAYMANAGER_H
