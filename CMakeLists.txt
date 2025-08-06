cmake_minimum_required(VERSION 3.29)
project(flow)

set(CMAKE_CXX_STANDARD 17)

# Include headers
include_directories(include)

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Build solver
add_executable(flow ${SOURCES}
        src/cell.cpp)

# Unit Testing
# file(GLOB_RECURSE TEST_SOURCES "tests/cpp_tests/*.cpp")
# add_executable(cpp_tests ${TEST_SOURCES})
