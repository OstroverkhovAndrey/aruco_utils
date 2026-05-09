cmake_minimum_required(VERSION 3.10)
project(generate_single_aruco)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(generate_single_aruco generate_single_aruco.cpp)
target_link_libraries(generate_single_aruco ${OpenCV_LIBS})

add_executable(generate_board generate_board.cpp)
target_link_libraries(generate_board ${OpenCV_LIBS})
