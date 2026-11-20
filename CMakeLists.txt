cmake_minimum_required(VERSION 3.12)
project(Projet_PixMH VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)

add_executable(Projet_PixMH
    main.cpp
    src/TileMap.cpp
    src/TileMap.hpp
)

target_include_directories(Projet_PixMH PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(Projet_PixMH PRIVATE
    PIXMH_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(Projet_PixMH PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)
