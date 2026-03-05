cmake_minimum_required(VERSION 3.10)

project(FastLog)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(fastlog
    src/main.cpp
    src/LogParser.cpp
    src/LogAnalyzer.cpp
)