cmake_minimum_required(VERSION 4.2)
project(RidiculoEngine)

set(CMAKE_CXX_STANDARD 20)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(external/glfw)
find_package(OpenGL REQUIRED)

# --- Assimp ---
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_OBJ_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_GLTF_IMPORTER ON CACHE BOOL "" FORCE)
add_subdirectory(external/assimp)
# --------------

# --- ImGui ---
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)

add_library(imgui STATIC
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/imgui_demo.cpp
        ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
        ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw)



add_executable(RidiculoEngine src/main.cpp external/glad/src/glad.c
        stb/stb_image.h
        stb/stb_image.cpp
        math_3d.h
        generate_sphere_fixed_ccw.cpp
        model_loader/Mesh.cpp
        model_loader/Mesh.h
        model_loader/Model.cpp
        model_loader/Model.h
        custom_obj_loader/CustomMesh.cpp
        custom_obj_loader/CustomMesh.h
        Renderer/Renderer.cpp
        Renderer/Renderer.h
        custom_obj_loader/OBJLoader.cpp
        custom_obj_loader/OBJLoader.h
        model_loader/TextureLoader.cpp
        model_loader/TextureLoader.h
        Camera/Camera.cpp
        Camera/Camera.h
        Controller/Controller.cpp
        Controller/Controller.h
        Player/Player.cpp
        Player/Player.h
        GameState/GameState.cpp
        GameState/GameState.h
        SceneParser/SceneParser.cpp
        SceneParser/SceneParser.h
        Levels/LevelManager.cpp
        Levels/LevelManager.h
        InputSystem/InputSystem.cpp
        Game/Game.cpp
        Game/Game.h
        GameRules/GameRules.cpp
        GameRules/GameRules.h
        Config/Config.h
        ECS/Entity/Entity.h
        ECS/Components/TransformComponent.h
        ECS/Entity/EntityManager.cpp
        ECS/Entity/EntityManager.h
        ECS/Components/ComponentArray.h
        ECS/Components/ComponentManager.h
        ECS/Systems/System.h
        ECS/Systems/SystemManager.h
        ECS/Components/ComponentManager.h
        ECS/Coordinator/Coordinator.h
        ECS/Systems/PrintEntitySystem.h
        ECS/Components/Tag.h
        ECS/Systems/PositionSystem.h
        ECS/Systems/RenderSystem.h
        ECS/Components/TextureComponent.h
        ECS/Components/PlayerComponent.h
        ECS/Systems/PositionSyncSystem.h
        ECS/Components/RotationComponent.h
        ECS/Systems/RotationSystem.h
        Editor/World/WorldEditor.h
        Editor/World/WorldEditor.CPP
        ECS/Entity/ObjectType.h
        src/Shader.cpp
        src/Shader.h
        src/ShaderProgram.cpp
        src/ShaderProgram.h
        src/ShaderManager.cpp
        src/ShaderManager.h
        Replay/ReplayManager.cpp
        Replay/ReplayManager.h
        Utility/FileUtility.cpp
        Utility/FileUtility.h
        Editor/Replays/ReplayEditor.cpp
        Editor/Replays/ReplayEditor.h
)

target_link_libraries(RidiculoEngine PRIVATE imgui)


# ---- ImGui Examples Executable ----
add_executable(imgui_examples
        ${IMGUI_DIR}/examples/example_glfw_opengl3/main.cpp)
target_link_libraries(imgui_examples PRIVATE imgui OpenGL::GL)

# ---- Ridiculo Engine Executable ----
target_include_directories(RidiculoEngine PRIVATE external/glad/include external)
target_include_directories(RidiculoEngine PRIVATE external/nlohmann)
target_link_libraries(RidiculoEngine PRIVATE glfw assimp::assimp)

