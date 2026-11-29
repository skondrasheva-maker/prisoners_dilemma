cmake_minimum_required(VERSION 3.16)
project(PrisonersDilemma CXX)

# Указываем современный стандарт C++17 (нужен для std::filesystem и удобного STL)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Говорим компилятору искать заголовочные файлы в папке include/
include_directories(include)

# Собираем исполняемый файл из наших исходников
add_executable(prisoners_dilemma
    src/main.cpp
    src/GameMatrix.cpp
    src/TrivialStrategies.cpp
)