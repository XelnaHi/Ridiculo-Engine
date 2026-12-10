//
// Created by Teo on 2026-12-10.
//

#include "ReplayManager.h"

#include "../GameState/GameState.h"

void ReplayManager::Reset() {
    ReplayInputs.clear();
    ReplayPosition = 0;
}

void ReplayManager::StartOrStopRecording() {
    if (RecorderMode == RecorderMode::IDLE) {
        StartRecording();
    }
    else if (RecorderMode == RecorderMode::RECORDING) {
        StopRecording();
    }
}

void ReplayManager::StartReplay() {
    ReplayPosition = 0;
    for (int i = 0; i < GameState::players.size(); ++i) {
        GameState::players[i].player->camera.Position = PlayerStartStates[i].position;
        GameState::players[i].player->camera.Yaw = PlayerStartStates[i].yaw;
        GameState::players[i].player->camera.Pitch = PlayerStartStates[i].pitch;
    }
    RecorderMode = RecorderMode::PLAYBACK;
}

void ReplayManager::ExitReplay() {
    ReplayInputs.clear();
    RecorderMode = RecorderMode::IDLE;
}

void ReplayManager::StartRecording() {
    PlayerStartStates.clear();

    for (const auto &playerSlot: GameState::players) {
        glm::vec3 position = playerSlot.player->camera.Position;
        float yaw = playerSlot.player->camera.Yaw;
        float pitch = playerSlot.player->camera.Pitch;
        PlayerStartStates.push_back({position, yaw, pitch});
    }

    RecorderMode = RecorderMode::RECORDING;
}

void ReplayManager::StopRecording() {
    RecorderMode = RecorderMode::IDLE;
}
