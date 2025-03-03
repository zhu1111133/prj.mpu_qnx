cmake_minimum_required(VERSION 3.22)

set(CMAKE_VERBOSE_MAKEFILE ON)
get_cmake_property(_variableNames VARIABLES)
foreach (_variableName ${_variableNames})
    message(STATUS "${_variableName}=${${_variableName}}")
endforeach ()

set(CMAKE_CUDA_COMPILER "/usr/local/cuda-safe-11.4/bin/nvcc")
set(CUDA_ARCHITECTURES "87")
set(CMAKE_CUDA_ARCHITECTURES "87")

set(CMAKE_SYSTEM_NAME QNX)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_CXX_FALGS "-Vgcc_ntoaarch64le")

set(CMAKE_C_COMPILER aarch64-unknown-nto-qnx7.1.0-gcc)
set(CMAKE_CXX_COMPILER aarch64-unknown-nto-qnx7.1.0-g++)

set(CMAKE_CUDA_HOST_COMPILER ${CMAKE_CXX_COMPILER})

#set(ENV{QNX_HOST} ${CMAKE_CURRENT_SOURCE_DIR}/../../../driveos/qnx_sdp71/host/linux/x86_64)
#set(ENV{QNX_TARGET} ${CMAKE_CURRENT_SOURCE_DIR}/../../../driveos/qnx_sdp71/target/qnx7)

set(CUDA_TRIPLE aarch64-qnx-safe)
set(CUDA_INCLUDE_DIRS "/usr/local/cuda-safe-11.4/targets/${CUDA_TRIPLE}/include")
#set(CMAKE_CXX_COMPILER ${CMAKE_CURRENT_SOURCE_DIR}/../../../driveos/qnx_sdp71/host/linux/x86_64/usr/bin/aarch64-unknown-nto-qnx7.1.0-g++)
#set(CUDA_NVCC_FLAGS "-ccbin ${CMAKE_CXX_COMPILER} -target-directory aarch64-qnx-safe -cudadevrt=none -Xcompiler" CACHE STRING "" FORCE)

project(matrixMul LANGUAGES CUDA CXX)

include_directories(/usr/local/cuda-safe-11.4/samples/common/inc
                    ${CUDA_INCLUDE_DIRS}
                    ${CMAKE_CURRENT_SOURCE_DIR})

add_library(matrixMul SHARED matrixMul.cu)