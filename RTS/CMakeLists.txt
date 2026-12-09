cmake_minimum_required(VERSION 3.20)
project(RTS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)
find_package(GTest REQUIRED)

add_library(rts_core STATIC
        src/core/GameMap.cpp
        src/core/GameWorld.cpp
        src/core/GameObject.cpp
        src/core/Unit.cpp
        src/core/MoveOrder.cpp
        src/core/Player.cpp
        src/core/CrystalNode.cpp
        src/core/GatherOrder.cpp
        src/core/Worker.cpp
        src/core/ProductionQueue.cpp
        src/core/Building.cpp
        src/core/Base.cpp)
target_include_directories(rts_core PUBLIC src)
target_compile_options(rts_core PRIVATE -Wall -Wextra -Werror)

add_executable(RTS
        src/main.cpp
        src/app/Game.cpp
        src/render/Renderer.cpp)
target_link_libraries(RTS PRIVATE rts_core SFML::Graphics SFML::Window SFML::System)
target_compile_options(RTS PRIVATE -Wall -Wextra -Werror)

enable_testing()
add_executable(rts_tests
        tests/game_map.cpp
        tests/unit_test.cpp
        tests/game_world_test.cpp
        tests/gather_test.cpp
        tests/base_test.cpp)
target_compile_options(rts_tests PRIVATE -Wall -Wextra -Werror)
target_link_libraries(rts_tests PRIVATE rts_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(rts_tests)