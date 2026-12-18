cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(calibrate LANGUAGES CXX)

find_package(OpenCV REQUIRED)

add_library(${PROJECT_NAME} STATIC
  src/camera_calibrate.cpp
  src/chessboard_capture.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  ${OpenCV_LIBS}
  iris::camera
  iris::thread
  iris::storage
)

add_library(iris::${PROJECT_NAME} ALIAS ${PROJECT_NAME})