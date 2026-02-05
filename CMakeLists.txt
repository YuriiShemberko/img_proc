cmake_minimum_required(VERSION 3.10)
project(img_proc)

find_package(OpenCV REQUIRED)

add_executable(img_proc src/main.cpp src/utils.cpp)

target_include_directories(img_proc PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(img_proc ${OpenCV_LIBS})
