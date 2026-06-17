cmake_minimum_required(VERSION 3.16)
project(Arkanoid)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SDL2
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

# Include directories
include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_TTF_INCLUDE_DIRS})

# Source files
set(SOURCES
    src/main.cpp
    src/game.cpp
    src/paddle.cpp
    src/ball.cpp
    src/brick.cpp
    src/brick_grid.cpp
    src/physics.cpp
    src/renderer.cpp
)

# Header files
set(HEADERS
    src/game.h
    src/paddle.h
    src/ball.h
    src/brick.h
    src/brick_grid.h
    src/physics.h
    src/renderer.h
)

# Create executable
add_executable(Arkanoid ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(Arkanoid ${SDL2_LIBRARIES} ${SDL2_TTF_LIBRARIES})

# Platform-specific settings
if(WIN32)
    target_link_libraries(Arkanoid mingw32)
endif()
