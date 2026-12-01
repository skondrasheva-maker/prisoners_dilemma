cmake_minimum_required(VERSION 3.16)
project(PrisonersDilemma CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(prisoners_dilemma
    src/main.cpp
    src/GameMatrix.cpp
    src/TrivialStrategies.cpp
    src/StrategyFactory.cpp
    src/NonTrivialStrategies.cpp
    src/ArgParser.cpp
    src/Simulator.cpp
)