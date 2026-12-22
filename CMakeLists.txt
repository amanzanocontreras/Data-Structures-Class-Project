cmake_minimum_required(VERSION 3.20)
project(data_structures_class_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(ds_app
    main.cpp
    ${PROJECT_SOURCES}
)

target_include_directories(ds_app PRIVATE include)
target_compile_options(ds_app PRIVATE -Wall -Wextra -Wpedantic)
