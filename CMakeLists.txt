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

target_compile_options(chess
    PRIVATE
        # -Werror turns warnings into errors
        # -Wall -Wextra -Wpedantic -Werror
)

target_include_directories(chess
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

get_target_property(EXECUTABLE_OUTPUT_NAME chess OUTPUT_NAME)

if(NOT EXECUTABLE_OUTPUT_NAME)
    set(EXECUTABLE_OUTPUT_NAME "opengl")
endif()
