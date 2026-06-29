cmake_minimum_required(VERSION 3.15)
project(AssemblyInterpreter VERSION 1.0 LANGUAGES CXX)

# Force C++17 or C++20 for modern features
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Gather source files
file(GLOB SOURCES "src/*.cpp")

# Define the executable
add_executable(AsmInterpreter ${SOURCES})