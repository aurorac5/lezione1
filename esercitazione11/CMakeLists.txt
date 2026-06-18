cmake_minimum_required(VERSION 3.15)
project(TestDePina)

set(CMAKE_CXX_STANDARD 20)
find_package(Eigen3 REQUIRED)

add_executable(test_cicli main.cpp)

target_link_libraries(test_cicli PRIVATE Eigen3::Eigen)