cmake_minimum_required(VERSION 3.12)
project(Projet_PixMH VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Indiquer le chemin exact du module CMake de SFML (Obligatoirement avec des /)
set(SFML_DIR "C:/SFML/lib/cmake/SFML")

# Rechercher la SFML
find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)

include_directories("C:/SFML/include")


# Définir l'exécutable
add_executable(Projet_PixMH
    main.cpp
    src/TileMap.cpp
    src/TileMap.hpp
)

# Lier les bibliothèques
target_link_libraries(Projet_PixMH PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)
