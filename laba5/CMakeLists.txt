cmake_minimum_required(VERSION 3.10)
project(lab5_minesweeper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CORE_SOURCES
    src/CellFactory.cpp
    src/Difficulty.cpp
    src/Board.cpp
    src/Game.cpp
)

# Консольная версия
add_executable(lab5_console
    src/main.cpp
    ${CORE_SOURCES}
)
target_include_directories(lab5_console PRIVATE include)

# SFML-версия (если найдена)
find_package(SFML 2.5 COMPONENTS graphics window system QUIET)
if(SFML_FOUND)
    add_executable(lab5_sfml
        src/main_sfml.cpp
        src/TextureManager.cpp
        ${CORE_SOURCES}
    )
    target_include_directories(lab5_sfml PRIVATE include)
    target_compile_definitions(lab5_sfml PRIVATE USE_SFML)
    target_link_libraries(lab5_sfml PRIVATE sfml-graphics sfml-window sfml-system)
endif()