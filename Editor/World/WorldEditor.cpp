//
// Created by Teo on 2026-12-01.
//

#include "WorldEditor.h"

#include <iostream>

#include "imgui.h"
#include "../../Levels/LevelManager.h"
#include "../../ECS/Components/Tag.h"
#include "../../ECS/Components/TransformComponent.h"
#include "../../ECS/Components/TextureComponent.h"
#include "../../ECS/Coordinator/Coordinator.h"
#include "../../SceneParser/SceneParser.h"

extern Coordinator gCoordinator;

void WorldEditor::ShowWorldWindow(bool *p_open) {
    ImGui::Begin("Awesome Editor Window");


    for (auto const &entity: LevelManager::activeLevel->entities) {
        auto tag = gCoordinator.GetComponent<Tag>(entity);
        auto &transform = gCoordinator.GetComponent<TransformComponent>(entity);

        ImGui::PushID(static_cast<int>(entity));

        if (ImGui::CollapsingHeader(tag.tagName.c_str())) {
            ImGui::SeparatorText("TRANSFORM");

            static ImGuiSliderFlags flags = ImGuiSliderFlags_None;
            const ImGuiSliderFlags slider_flags = (flags & ~ImGuiSliderFlags_WrapAround);

            float vec3[3] = {transform.Position.x, transform.Position.y, transform.Position.z};

            ImGui::Text("Position");
            ImGui::DragFloat3("Position", vec3, 0.01f, -FLT_MAX, +FLT_MAX, NULL, slider_flags);

            transform.Position.x = vec3[0];
            transform.Position.y = vec3[1];
            transform.Position.z = vec3[2];
        }

        ImGui::PopID();
    }

    if (ImGui::Button("Save Level")) {
        // SceneParser::UpdateLevel("uwu");
        // SceneParser::WriteMetaAttributes("", TODO);
    }


    ImGui::End();
}
