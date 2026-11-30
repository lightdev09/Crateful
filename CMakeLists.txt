cmake_minimum_required(VERSION 3.20)
project(Crateful CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Export compile commands so VS Code IntelliSense / clangd knows exact compiler flags and includes
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Output binaries to a standard bin folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# -----------------------------------------------------------------------------
# Raylib Dependency Setup (Reusable)
# -----------------------------------------------------------------------------
# You can set USE_SYSTEM_RAYLIB=ON to use a system-installed version (via find_package)
# By default, it will fetch raylib 5.5 automatically from GitHub.
option(USE_SYSTEM_RAYLIB "Use system-installed raylib instead of fetching" OFF)

if(USE_SYSTEM_RAYLIB)
    find_package(raylib REQUIRED)
else()
    include(FetchContent)

    # Disable raylib examples and games to speed up configuration and build
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

# -----------------------------------------------------------------------------
# Executable Target
# -----------------------------------------------------------------------------
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Player/Player.cpp
    src/Grid/Grid.cpp
    src/Box/Box.cpp
    src/Level/Level.cpp
    src/Reader/Reader.cpp
    src/UI/MainMenu.cpp
    src/UI/PauseMenu.cpp
    src/UI/LevelSelector.cpp
    src/UI/CreditScreen.cpp
    src/UI/VictoryScreen.cpp
    src/Game/Game.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(WIN32)
    enable_language(RC)
    target_sources(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/crateful.rc
    )
    target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
    )
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
    if(MSVC)
        target_link_options(${PROJECT_NAME} PRIVATE "/ENTRY:mainCRTStartup")
    endif()
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE
    raylib
)
