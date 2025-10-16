cmake_minimum_required(VERSION 3.10)
project(2048_cpp_sfml)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source directory
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# SFML paths (Homebrew SFML 2.x)
set(SFML_LIB_PATH "/opt/homebrew/opt/sfml@2/lib")
set(SFML_INCLUDE_PATH "/opt/homebrew/opt/sfml@2/include")

# Include SFML headers
include_directories(${SRC_DIR} ${SFML_INCLUDE_PATH})

# Add executable
add_executable(2048
    ${SRC_DIR}/main.cpp
    ${SRC_DIR}/Board.cpp
    ${SRC_DIR}/Game.cpp
    ${SRC_DIR}/UI.cpp
)

# Link SFML libraries manually
target_link_libraries(2048
    ${SFML_LIB_PATH}/libsfml-graphics.dylib
    ${SFML_LIB_PATH}/libsfml-window.dylib
    ${SFML_LIB_PATH}/libsfml-system.dylib
)
