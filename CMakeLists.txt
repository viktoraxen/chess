cmake_minimum_required(VERSION 3.10)

project(chess)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(HEADER_FILES
)

set(SOURCE_FILES
    src/main.cpp
    src/board.cpp
)

add_executable(chess
    ${HEADER_FILES}
    ${SOURCE_FILES}
)

include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # don't build the supplied examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE) # don't build the supplied example games
set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE) # enable wayland on linux
set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE) # disable x11 on linux (switch these settings around as you please)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
    GIT_TAG "master"
    GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(raylib)

target_compile_options(chess
    PRIVATE
        # -Werror turns warnings into errors
        # -Wall -Wextra -Wpedantic -Werror
)

target_include_directories(chess PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(chess PRIVATE raylib)

get_target_property(EXECUTABLE_OUTPUT_NAME chess OUTPUT_NAME)

if(NOT EXECUTABLE_OUTPUT_NAME)
    set(EXECUTABLE_OUTPUT_NAME "opengl")
endif()
