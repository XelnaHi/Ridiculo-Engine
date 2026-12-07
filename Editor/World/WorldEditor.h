//
// Created by Teo on 2026-12-01.
//

#ifndef RIDICULOENGINE_WORLDEDITOR_H
#define RIDICULOENGINE_WORLDEDITOR_H
#include <cstddef>
#include <unordered_map>

#include "../../ECS/Systems/RenderSystem.h"
#include "../../SceneParser/SceneParser.h"

namespace WorldEditor {
    inline std::vector<LevelFileData> worldEntities;

    void ShowWorldWindow(bool* p_open = NULL);



}

#endif //RIDICULOENGINE_WORLDEDITOR_H
