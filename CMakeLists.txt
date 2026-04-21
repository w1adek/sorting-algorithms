cmake_minimum_required(VERSION 3.20)
project(sorting-algorithms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sorting-algorithms src/main.cpp src/csv_loader.cpp)

target_include_directories(sorting-algorithms PRIVATE include)