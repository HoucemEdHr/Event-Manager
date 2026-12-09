
cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(backend VERSION 0.1)
add_executable(backend Main.cpp)
target_include_directories(backend PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)