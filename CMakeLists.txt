cmake_minimum_required(VERSION 3.13)

project(sub-sqlite)

set(CMAKE_CXX_STANDARD 23)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS src/*.cpp headers/*.hpp)

add_executable(sqlite ${SOURCE_FILES})

