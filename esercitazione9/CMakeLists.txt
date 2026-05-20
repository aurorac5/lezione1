cmake_minimum_required(VERSION 3.20)
project(esercitazione9) 

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wshadow -Werror=vla")
find_package(Eigen3 REQUIRED)

set(SOURCES main.cpp)
add_executable(main ${SOURCES})
target_link_libraries(main PRIVATE Eigen3::Eigen)