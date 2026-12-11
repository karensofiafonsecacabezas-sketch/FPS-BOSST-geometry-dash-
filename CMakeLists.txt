cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)

project(ClickFixPlus)

# el SDK lo inyecta la accion de build
set(GEODE_SDK_DIR "$ENV{GEODE_SDK}")
set(GEODE_BUILD_DIR "${CMAKE_BINARY_DIR}/geode")
add_subdirectory("${GEODE_SDK_DIR}" "${GEODE_BUILD_DIR}")

# todas las fuentes del mod
file(GLOB_RECURSE SOURCES src/*.cpp)

if(NOT SOURCES)
    message(FATAL_ERROR "No hay ningun .cpp en src/ - falta src/main.cpp")
endif()

add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_link_libraries(${PROJECT_NAME} Geode::Geode)

target_include_directories(${PROJECT_NAME} PRIVATE src)