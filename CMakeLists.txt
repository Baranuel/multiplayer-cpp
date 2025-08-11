cmake_minimum_required(VERSION 3.5)
project(multiplayer_game)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set default build type to Debug if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Adding Raylib
include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # don't build the supplied examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE) # don't build the supplied example games


FetchContent_Declare(
    raylib
    GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
    GIT_TAG "master"
    GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(raylib)

# Adding our source files
set(PROJECT_INCLUDE "${CMAKE_CURRENT_LIST_DIR}/src/") # Define PROJECT_INCLUDE to be the path to the include directory of the project

# Main game executable
add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_LIST_DIR}/src/main.cpp")
target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_INCLUDE})
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Client executable
add_executable(${PROJECT_NAME}_client)
target_sources(${PROJECT_NAME}_client PRIVATE "${CMAKE_CURRENT_LIST_DIR}/src/client/main.cpp")
target_include_directories(${PROJECT_NAME}_client PRIVATE ${PROJECT_INCLUDE})
target_link_libraries(${PROJECT_NAME}_client PRIVATE raylib)

# Server executable
add_executable(${PROJECT_NAME}_server)
target_sources(${PROJECT_NAME}_server PRIVATE "${CMAKE_CURRENT_LIST_DIR}/src/server/main.cpp")
target_include_directories(${PROJECT_NAME}_server PRIVATE ${PROJECT_INCLUDE})
target_link_libraries(${PROJECT_NAME}_server PRIVATE raylib)

# Compiler-specific options
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    target_compile_options(${PROJECT_NAME}_client PRIVATE /W4)
    target_compile_options(${PROJECT_NAME}_server PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(${PROJECT_NAME}_client PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(${PROJECT_NAME}_server PRIVATE -Wall -Wextra -Wpedantic)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(${PROJECT_NAME} PRIVATE -g -O0)
        target_compile_options(${PROJECT_NAME}_client PRIVATE -g -O0)
        target_compile_options(${PROJECT_NAME}_server PRIVATE -g -O0)
    endif()
endif()