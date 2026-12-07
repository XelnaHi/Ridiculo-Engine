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

            float pos[3] = {transform.Position.x, transform.Position.y, transform.Position.z};
            float scale[3] = {transform.Scale.x, transform.Scale.y, transform.Scale.z};
            float rot[3] = {transform.Rotation.x, transform.Rotation.y, transform.Rotation.z};

            ImGui::Text("Position");
            ImGui::DragFloat3("Position", pos, 0.01f, -FLT_MAX, +FLT_MAX, NULL, slider_flags);


            transform.Position.x = pos[0];
            transform.Position.y = pos[1];
            transform.Position.z = pos[2];


            ImGui::Text("Scale");
            ImGui::DragFloat3("Scale", scale, 0.01f, -FLT_MAX, +FLT_MAX, NULL, slider_flags);

            transform.Scale.x = scale[0];
            transform.Scale.y = scale[1];
            transform.Scale.z = scale[2];

            ImGui::Text("Rotation");
            ImGui::DragFloat3("Rotation", rot, 0.05f, -FLT_MAX, +FLT_MAX, NULL, slider_flags);

            transform.Rotation.x = rot[0];
            transform.Rotation.y = rot[1];
            transform.Rotation.z = rot[2];

            worldEntities.back().transform = transform;


            auto cachedTextureList = TextureLoader::GetCachedTextures();

            if (gCoordinator.HasComponent<TextureComponent>(entity)) {
                ImGui::SeparatorText("TEXTURE (DIFFUSE)");

                if (ImGui::BeginListBox("##DiffuseTextureList",
                                        ImVec2(-FLT_MIN, 5 * ImGui::GetTextLineHeightWithSpacing()))) {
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

                if (ImGui::BeginListBox("##ModelsList", ImVec2(-FLT_MIN, 5 * ImGui::GetTextLineHeightWithSpacing()))) {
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

                if (ImGui::Button("Delete Entity")) {
                    entityToDelete = entity;
                    shouldDeleteEntity = true;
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

    if (ImGui::CollapsingHeader("Reloaders")) {
        if (ImGui::Button("Reload OBJ")) {
            // Get all .obj files by iterating over all files within each subfolder (one layer down) in the 'models'
            // folder.
            // --
            // string literal, so no point in passing a reference
            std::vector<std::string> objFiles = Model::GetModelFiles("models");

            if (!objFiles.empty()) {
                for (auto const &objFile: objFiles) {
                    Model::Load(objFile);
                }
            } else {
                std::cout << "No OBJ files were returned." << std::endl;
            }
        }

        if (ImGui::Button("Reload Textures")) {
            // Get all files, including the file extension, living under 'textures' folder, and store them in a vector
            std::vector<std::string> textureFiles = TextureLoader::GetFilesInDirectory("textures");


            // For the length of the file vector, iteratively call TextureLoader::TextureFromFile,
            // passing in 'textures' as the folder name argument, and the indexed file path as the path argument
            for (int i = 0; i < textureFiles.size(); ++i) {
                TextureLoader::TextureFromFile(textureFiles[i].c_str(), "textures");
            }
        }
    }


    ImGui::End();
}
