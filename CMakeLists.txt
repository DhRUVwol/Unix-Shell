cmake_minimum_required(VERSION 3.10)
project(MiniUnixShell VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add the include directory to the search path for headers
include_directories(include)

# Gather all source files
file(GLOB SOURCES "src/*.cpp")

# Define the executable
add_executable(minish ${SOURCES})
