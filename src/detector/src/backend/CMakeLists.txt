cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(backend LANGUAGES CXX)

find_package(OpenCV REQUIRED)
find_package(CUDAToolkit REQUIRED)

set(TENSORRT_ROOT "/usr/local/TensorRT-10.0.1.6" CACHE PATH "Path to TensorRT")

find_path(TENSORRT_INCLUDE_DIR NAMES NvInfer.h NvOnnxParser.h
    PATHS ${TENSORRT_ROOT}/include)

find_library(TENSORRT_NVINFER_LIB NAMES nvinfer
    PATHS ${TENSORRT_ROOT}/lib ${TENSORRT_ROOT}/lib64)

find_library(TENSORRT_NVONNXPARSER_LIB NAMES nvonnxparser
    PATHS ${TENSORRT_ROOT}/lib ${TENSORRT_ROOT}/lib64)

find_library(TENSORRT_NVINFER_PLUGIN_LIB NAMES nvinfer_plugin
    PATHS ${TENSORRT_ROOT}/lib ${TENSORRT_ROOT}/lib64)

add_library(${PROJECT_NAME} STATIC
    tensorrt_backend.cpp
)

target_include_directories(${PROJECT_NAME} 
PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${TENSORRT_INCLUDE_DIR}
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    ${OpenCV_LIBS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${TENSORRT_NVINFER_LIB}
    ${TENSORRT_NVONNXPARSER_LIB}
    ${TENSORRT_NVINFER_PLUGIN_LIB}
    CUDA::cudart
)