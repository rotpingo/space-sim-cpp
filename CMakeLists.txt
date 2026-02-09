cmake_minimum_required(VERSION 3.23)

# Export compile commands for clangd / linters
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#   INFO: The compile_commands.json should be copied or refferenced in the root project:
#  ln -sf build/compile_commands.json compile_commands.json

project(SpaceSim LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Creates the binary in the Root Directory, not in the build folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

add_executable(game
    src/main.cpp
    src/core/app.cpp
    src/core/sim.cpp
    src/space/body.cpp
    src/space/solarSystem.cpp
    src/render/render.cpp
    src/physics/physics.cpp
    src/utils/time.cpp
    src/utils/uiHelper.cpp
    src/utils/camera.cpp
)

# target_sources(game
#     PRIVATE
#     src/main.cpp
# )

# Include paths
target_include_directories(game PRIVATE
${CMAKE_SOURCE_DIR}/include/
lib/raylib
lib/raylib-cpp
)

# Link the raylib 
target_link_libraries(game PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/raylib/libraylib.a
    GL
    m
    pthread
    dl
    rt
    X11
)
