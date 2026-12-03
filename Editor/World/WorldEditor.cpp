//
// Created by Teo on 2026-12-01.
//

#include "WorldEditor.h"

#include <iostream>

#include "imgui.h"
#include "../../ECS/Components/ModelComponent.h"
#include "../../Levels/LevelManager.h"
#include "../../ECS/Components/Tag.h"
#include "../../ECS/Components/TransformComponent.h"
#include "../../ECS/Components/TextureComponent.h"
#include "../../ECS/Coordinator/Coordinator.h"
#include "../../model_loader/Model.h"
#include "../../model_loader/TextureLoader.h"
#include "../../SceneParser/SceneParser.h"

extern Coordinator gCoordinator;

namespace {
    Entity entityToDelete = MAX_ENTITIES;
    bool shouldDeleteEntity = false;
}

void WorldEditor::ShowWorldWindow(bool *p_open) {
    worldEntities.clear();

    ImGui::Begin("Awesome Editor Window");


    LevelFileData fileData;
    for (auto const &entity: LevelManager::activeLevel->entities) {
        fileData.ClearFileData();

        auto &tag = gCoordinator.GetComponent<Tag>(entity);
        auto &transform = gCoordinator.GetComponent<TransformComponent>(entity);
        auto &modelComp = gCoordinator.GetComponent<ModelComponent>(entity);


        if (gCoordinator.HasComponent<TextureComponent>(entity)) {
            auto &textureComp = gCoordinator.GetComponent<TextureComponent>(entity);
            fileData.texturePath = textureComp.path;
        }
        fileData.ID = entity;
        fileData.objectType = tag.objectType;
        fileData.transform = transform;
        fileData.modelPath = modelComp.modelName;

        worldEntities.push_back(fileData);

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


            worldEntities.back().transform = transform;

            if (ImGui::Button("Delete Entity")) {
                entityToDelete = entity;
                shouldDeleteEntity = true;
            }


            auto cachedTextureList = TextureLoader::GetCachedTextures();

            if (gCoordinator.HasComponent<TextureComponent>(entity)) {
                ImGui::SeparatorText("TEXTURE (DIFFUSE)");

                if (ImGui::BeginListBox("listbox1", ImVec2(-FLT_MIN, 5 * ImGui::GetTextLineHeightWithSpacing()))) {
                    for (auto const &[path, texID]: cachedTextureList) {
                        auto &texComp = gCoordinator.GetComponent<TextureComponent>(entity);

                        const bool isSelected = (texComp.path == path);

                        if (ImGui::Selectable(path.c_str(), isSelected)) {
                            texComp.path = path;
                            texComp.textureID = texID;
                            worldEntities.back().texturePath = path;
                        }

                        if (isSelected) {
                            ImGui::SetItemDefaultFocus();
                        }
                    }

                    ImGui::EndListBox();
                }
            }

            auto cachedModelsList = Model::GetModels();

            if (gCoordinator.HasComponent<ModelComponent>(entity)) {
                ImGui::SeparatorText("MODELS");

                if (ImGui::BeginListBox("listbox2", ImVec2(-FLT_MIN, 5 * ImGui::GetTextLineHeightWithSpacing()))) {
                    for (auto const &[path, model]: cachedModelsList) {
                        auto &mc = gCoordinator.GetComponent<ModelComponent>(entity);

                        const bool isSelected = (mc.modelName == path);

                        if (ImGui::Selectable(path.c_str(), isSelected)) {
                            std::cout << "mc.ModelName: " << mc.modelName << ", path: " << path << std::endl;
                            mc.modelName = path;
                            worldEntities.back().modelPath = path;
                        }

                        if (isSelected) {
                            ImGui::SetItemDefaultFocus();
                        }
                    }

                    ImGui::EndListBox();
                }
            }
        }


        ImGui::PopID();
    }

    if (shouldDeleteEntity) {
        SceneParser::DeleteLevelObject(entityToDelete);
        shouldDeleteEntity = false;
    }

    if (ImGui::Button("Create Entity")) {
        SceneParser::CreateLevelObject();
    }

    if (ImGui::Button("Save Level")) {
        SceneParser::WriteEntityToFile("", worldEntities);
    }


    ImGui::End();
}
