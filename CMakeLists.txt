cmake_minimum_required(VERSION 3.21)
set(CMAKE_TOOLCHAIN_FILE "C:/Users/alex1/git/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE FILEPATH "vcpkg toolchain")
set(VCPKG_TARGET_TRIPLET "x64-windows" CACHE STRING "vcpkg triplet")
project(EMCU LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(SOURCES
    src/include/EMCU.h
    src/EMCU.cpp
    src/include/cpu.h
    src/cpu.cpp
    src/include/mem.h
    src/mem.cpp
)

add_library(EMCU SHARED ${SOURCES})
target_include_directories(EMCU PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/include" "${CMAKE_CURRENT_SOURCE_DIR}/external")
set_target_properties(EMCU PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
