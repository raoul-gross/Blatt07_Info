cmake_minimum_required(VERSION 3.10)
project(Blatt07_FleckIlicGross)

set(CMAKE_CXX_STANDARD 17)

add_executable(program src/main.cpp src/matrix/flatMatrix.cpp src/matrix/deepMatrix.cpp
    src/matrix/matrixBenchmark.cpp
    src/zimmer/exerciseFunctions.cpp)


