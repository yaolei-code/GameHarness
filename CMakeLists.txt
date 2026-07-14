cmake_minimum_required(VERSION 3.20)
project(GameHarness VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# ---- dependencies (FetchContent) ----
include(FetchContent)

# nlohmann/json
FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)

# GoogleTest
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ---- game core library ----
add_library(game_core src/game_engine.cpp)
target_include_directories(game_core PUBLIC include)
target_link_libraries(game_core PUBLIC nlohmann_json::nlohmann_json)

# ---- CLI executable ----
add_executable(gameharness src/main.cpp)
target_link_libraries(gameharness PRIVATE game_core)

# ---- tests ----
enable_testing()

add_executable(game_core_tests tests/game_engine_test.cpp)
target_link_libraries(game_core_tests PRIVATE game_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(game_core_tests)
