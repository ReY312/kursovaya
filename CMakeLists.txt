# Minimum CMake version
cmake_minimum_required(VERSION 3.15)

# Project name and language
project(DormitoryDistributor LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files
set(SOURCES
    main.cpp
    room.cpp
    distributor.cpp
    student.cpp
    csvmanager.cpp
    climanager.cpp
)

# Add executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Include directories (project root)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
