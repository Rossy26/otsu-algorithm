cmake_minimum_required(VERSION 3.10)
project(OtsuThresholding)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(OpenCV REQUIRED)

include_directories(include ${OpenCV_INCLUDE_DIRS})

add_executable(otsu_demo src/main.cpp src/otsu.cpp)
target_link_libraries(otsu_demo ${OpenCV_LIBS})
