cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum macOS version" FORCE)

project(ClickFixPlus VERSION 1.0.0)

find_package(Geode CONFIG REQUIRED)

add_library(ClickFixPlus SHARED src/main.cpp)

target_compile_features(ClickFixPlus PRIVATE cxx_std_20)
target_include_directories(ClickFixPlus PRIVATE src)

target_link_libraries(ClickFixPlus PRIVATE Geode::Geode)

setup_geode_mod(ClickFixPlus)
