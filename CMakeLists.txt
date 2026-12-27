cmake_minimum_required(VERSION 3.16)
project(http_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(http-lab-server
    src/main.cpp
    src/server/server.cpp
)
target_include_directories(http-lab-server PRIVATE src)
target_compile_options(http-lab-server PRIVATE -Wall -Wextra -Wpedantic)
