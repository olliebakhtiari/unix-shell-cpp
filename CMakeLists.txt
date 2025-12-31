cmake_minimum_required(VERSION 3.13)
project(shell-starter-cpp)

set(CMAKE_CXX_STANDARD 23)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp src/*.hpp)

add_executable(shell ${SOURCE_FILES})

target_link_libraries(shell PRIVATE 
    readline 
)
