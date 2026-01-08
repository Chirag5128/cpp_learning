cmake_minimum_required(VERSION 3.10)
project(CPPLearn)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_COMPILER g++)
set(CMAKE_C_COMPILER gcc)

# Add subdirectories
add_subdirectory(lib)
add_subdirectory(bin)
