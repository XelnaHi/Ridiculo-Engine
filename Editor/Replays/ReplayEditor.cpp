//
// Created by Teo on 2026-12-10.
//

#include "ReplayEditor.h"

#include <iostream>

#include "imgui.h"
#include "../../Replay/ReplayManager.h"
#include "../../Utility/FileUtility.h"

void ReplayEditor::Show() {
    ImGui::Begin("Replay");

    const char *modeName = "Idle";
    if (ReplayManager::RecorderMode == RecorderMode::RECORDING) modeName = "Recording";
    if (ReplayManager::RecorderMode == RecorderMode::PLAYBACK) modeName = "Playback";
    ImGui::Text("Mode: %s", modeName);
    ImGui::Text("Frames: %d", static_cast<int>(ReplayManager::ReplayInputs.size()));

    if (ImGui::Button(ReplayManager::RecorderMode == RecorderMode::RECORDING ? "Stop recording" : "Start recording")) {
        ReplayManager::StartOrStopRecording();
    }
    if (ImGui::Button("Replay")) {
        ReplayManager::StartReplay();
    }
    if (ImGui::Button("Exit replay")) {
        ReplayManager::ExitReplay();
    }


    auto replayFiles = FileUtility::GetAllFilesInDirectory("replays");
    std::string replayPath;

    ImGui::SeparatorText("Replay Files");

    if (ImGui::BeginListBox("##ReplayList", ImVec2(-FLT_MIN, 5 * ImGui::GetTextLineHeightWithSpacing()))) {
        for (auto const &file: replayFiles) {
            bool isSelected = (file == selectedReplay);

            if (ImGui::Selectable(file.c_str(), isSelected)) {
                selectedReplay = file;
            }

            if (isSelected) {
                ImGui::SetItemDefaultFocus();
            }
        }

        ImGui::EndListBox();
    }

    if (ImGui::Button("Replay File")) {
        std::cout << "file to reload: " << selectedReplay << std::endl;
        if (ReplayManager::LoadReplayFile(selectedReplay)) {
            ReplayManager::StartReplay();
        }
    }

    ImGui::End();
}
