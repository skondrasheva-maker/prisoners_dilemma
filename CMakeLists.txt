cmake_minimum_required(VERSION 3.14)
project(prisoners_dilemma)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROJECT_SOURCES
    src/ArgParser.cpp
    src/GameMatrix.cpp
    src/NonTrivialStrategies.cpp
    src/Simulator.cpp
    src/StrategyFactory.cpp
    src/TrivialStrategies.cpp
)

# Основная программа
add_executable(prisoners_dilemma src/main.cpp ${SOURCES})
target_include_directories(prisoners_dilemma PRIVATE include)

# Подключение GoogleTest и сборка тестов
enable_testing()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(run_tests tests/test_main.cpp ${PROJECT_SOURCES})
target_include_directories(run_tests PRIVATE include)
target_link_libraries(run_tests PRIVATE GTest::gtest GTest::gtest_main)

add_test(NAME AllUnitTests COMMAND run_tests)