cmake_minimum_required(VERSION 3.20)
project(GameHarness VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(game_core src/game_engine.cpp)
target_include_directories(game_core PUBLIC include)

add_executable(gameharness src/main.cpp)
target_link_libraries(gameharness PRIVATE game_core)

enable_testing()
add_executable(game_core_tests tests/game_engine_test.cpp)
target_link_libraries(game_core_tests PRIVATE game_core)
add_test(NAME game_core_tests COMMAND game_core_tests)
