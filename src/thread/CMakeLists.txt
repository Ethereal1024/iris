cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(thread LANGUAGES CXX)

add_library(${PROJECT_NAME} STATIC
  src/thread_pool.cpp
  src/time_limit.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PUBLIC
)

add_library(iris::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
