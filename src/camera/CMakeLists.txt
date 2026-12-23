cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(camera LANGUAGES CXX)

set(HIK_SDK_PATH "/opt/MVS")

if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
  set(MVS_LIB_ARCH_DIR "aarch64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64")
  set(MVS_LIB_ARCH_DIR "64")
else()
  message(FATAL_ERROR "Unsupported architecture for MVS SDK: ${CMAKE_SYSTEM_PROCESSOR}")
endif()

find_package(OpenCV REQUIRED)
find_library(MVS_CAMERA_LIB
  NAMES MvCameraControl
  PATHS ${HIK_SDK_PATH}/lib/${MVS_LIB_ARCH_DIR}
  NO_DEFAULT_PATH
  REQUIRED
)

add_library(${PROJECT_NAME} STATIC
  src/hik_camera.cpp
)

target_include_directories(${PROJECT_NAME}
  PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${OpenCV_INCLUDE_DIRS}
  PRIVATE
  ${HIK_SDK_PATH}/include
)

target_link_libraries(${PROJECT_NAME}
  PUBLIC
  ${OpenCV_LIBS}
  PRIVATE
  ${MVS_CAMERA_LIB}
)

add_library(iris::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
