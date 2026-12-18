cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(iris LANGUAGES CXX)

add_subdirectory(src/camera)
add_subdirectory(src/detector)
add_subdirectory(src/calibrate)
add_subdirectory(src/thread)
add_subdirectory(src/storage)

add_library(${PROJECT_NAME} STATIC
  src/iris.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  iris::camera
  iris::detector
  iris::calibrate
  iris::thread
  iris::storage
)
