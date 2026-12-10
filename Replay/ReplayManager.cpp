//
// Created by Teo on 2026-12-10.
//

#include "ReplayManager.h"

#include <fstream>
#include <iostream>

#include "json.hpp"
#include "../GameState/GameState.h"
#include "../Utility/FileUtility.h"

using json = nlohmann::ordered_json;

void ReplayManager::Reset() {
    ReplayInputs.clear();
    ReplayPosition = 0;
}

void ReplayManager::StartOrStopRecording() {
    if (RecorderMode == RecorderMode::IDLE) {
        StartRecording();
    } else if (RecorderMode == RecorderMode::RECORDING) {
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
    RecorderMode = RecorderMode::IDLE;
}

void ReplayManager::StartRecording() {
    PlayerStartStates.clear();
    ReplayInputs.clear();

    for (const auto &playerSlot: GameState::players) {
        glm::vec3 position = playerSlot.player->camera.Position;
        float yaw = playerSlot.player->camera.Yaw;
        float pitch = playerSlot.player->camera.Pitch;
        PlayerStartStates.push_back({position, yaw, pitch});
        ReplayFileSaveFormat.PlayerStartStates.push_back(PlayerStartStates.back());
    }

    RecorderMode = RecorderMode::RECORDING;
}

void ReplayManager::StopRecording() {
    SaveReplayFile();
    RecorderMode = RecorderMode::IDLE;
}

void ReplayManager::SaveReplayFile() {
    int replayCount = FileUtility::AmountOfFilesInDirectory("replays");

    const auto &starts = ReplayFileSaveFormat.PlayerStartStates;
    const auto &inputs = ReplayFileSaveFormat.ReplayInputs;
    const size_t playerCount = starts.size();

    json j;
    j["name"] = "replay_" + std::to_string(replayCount);
    j["playerCount"] = playerCount;
    j["frameCount"] = playerCount > 0 ? inputs.size() / playerCount : 0;

    j["playerStarts"] = json::array();
    for (const auto &start : starts) {
        j["playerStarts"].push_back({
            {"position", {start.position.x, start.position.y, start.position.z}},
            {"yaw", start.yaw},
            {"pitch", start.pitch}
        });
    }

    j["frames"] = json::array();
    for (size_t i = 0; playerCount > 0 && i + playerCount <= inputs.size(); i += playerCount) {
        json frame;
        frame["dt"] = inputs[i].frameTime;
        frame["inputs"] = json::array();

        for (size_t p = 0; p < playerCount; ++p) {
            const PlayerInput &in = inputs[i + p].playerInput;
            frame["inputs"].push_back({
                {"moveX", in.moveX}, {"moveY", in.moveY}, {"moveZ", in.moveZ},
                {"yaw", in.rotateYaw}, {"pitch", in.rotatePitch}
            });
        }
        j["frames"].push_back(frame);
    }

    std::filesystem::create_directories("replays");
    std::string filepath = "replays/replay_" + std::to_string(replayCount) + ".json";
    std::ofstream out(filepath);
    out << j.dump(4);
    out.close();

    ReplayFileSaveFormat.Reset();
    std::cout << "Saved JSON file" << std::endl;
}

bool ReplayManager::LoadReplayFile(const std::string &filepath) {
    std::ifstream in(filepath);
    if (!in) {
        std::cout << "Could not open " << filepath << std::endl;
        return false;
    }

    json j = json::parse(in, nullptr, false);
    if (j.is_discarded()) {
        std::cout << "Could not parse " << filepath << std::endl;
        return false;
    }

    try {
        PlayerStartStates.clear();
        ReplayInputs.clear();

        for (const auto &start : j.at("playerStarts")) {
            glm::vec3 position(start.at("position").at(0).get<float>(),
                               start.at("position").at(1).get<float>(),
                               start.at("position").at(2).get<float>());
            PlayerStartStates.push_back({position, start.at("yaw").get<float>(), start.at("pitch").get<float>()});
        }

        for (const auto &frame : j.at("frames")) {
            const float dt = frame.at("dt").get<float>();
            for (const auto &in : frame.at("inputs")) {
                PlayerInput input{};
                input.moveX = in.at("moveX").get<float>();
                input.moveY = in.at("moveY").get<float>();
                input.moveZ = in.at("moveZ").get<float>();
                input.rotateYaw = in.at("yaw").get<float>();
                input.rotatePitch = in.at("pitch").get<float>();
                ReplayInputs.push_back({dt, input});
            }
        }
    } catch (const json::exception &e) {
        std::cout << "Bad replay file " << filepath << ": " << e.what() << std::endl;
        PlayerStartStates.clear();
        ReplayInputs.clear();
        return false;
    }
    return true;
}
