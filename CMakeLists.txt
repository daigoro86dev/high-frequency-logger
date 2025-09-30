cmake_minimum_required(VERSION 3.16)
project(HighFreqLogger)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include header files
include_directories(include)

# Add source files
file(GLOB SOURCES "src/*.cpp")

add_executable(HighFreqLogger ${SOURCES})
