cmake_minimum_required(VERSION 3.20)
project(GameOfLife LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Chemin SFML : n'est imposé que si aucun n'est fourni en ligne de commande
if(NOT SFML_DIR)
set(SFML_DIR "C:/Program Files/CodeBlocks/SFML-3.0.0-windows-gcc-14.2.0-mingw-64-bit/SFML-3.0.0/lib/cmake/SFML")
endif()
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

# Couche 1 : composants (ne dépend de rien)
file(GLOB COMPOSANTS_SRC composants/*.cpp)
add_library(composants STATIC ${COMPOSANTS_SRC})
target_include_directories(composants PUBLIC ${PROJECT_SOURCE_DIR}/composants)

# Couche 2 : services (dépend des composants)
file(GLOB SERVICES_SRC services/*.cpp)
add_library(services STATIC ${SERVICES_SRC})
target_include_directories(services PUBLIC ${PROJECT_SOURCE_DIR}/services)
target_link_libraries(services PUBLIC composants)

# Couche 3 : interface (dépend des services et de SFML)
# Désactivée tant que le dossier interface est vide
# file(GLOB INTERFACE_SRC interface/*.cpp)
# add_library(interface STATIC ${INTERFACE_SRC})
# target_include_directories(interface PUBLIC ${PROJECT_SOURCE_DIR}/interface)
# target_link_libraries(interface PUBLIC services
# SFML::Graphics SFML::Window SFML::System)

# Programme principal
add_executable(GameOfLife main.cpp)
target_link_libraries(GameOfLife PRIVATE services
SFML::Graphics SFML::Window SFML::System)
add_executable(test_unitaire test_unitaire.cpp)
target_link_libraries(test_unitaire PRIVATE services)