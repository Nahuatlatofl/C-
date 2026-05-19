cmake_minimum_required(VERSION 3.15)
project(ConsoleGame VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE FUENTES "src/*.cpp" "src/*.h")

add_executable(${PROJECT_NAME} ${FUENTES})

target_include_directories(${PROJECT_NAME} PRIVATE src)
