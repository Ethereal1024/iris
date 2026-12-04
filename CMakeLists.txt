cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(iris LANGUAGES CXX)

add_subdirectory(camera)
add_subdirectory(detector)
add_subdirectory(calibrate)

add_library(${PROJECT_NAME} STATIC
  iris.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  camera
  detector
  calibrate
)
