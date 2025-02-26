execute_process(
  COMMAND ${CMAKE_CUDA_COMPILER} --version
  OUTPUT_VARIABLE _cudaVersion
)

set(CMAKE_CUDA_FLAGS
  "${CMAKE_CUDA_FLAGS} \
  -gencode arch=compute_50,code=sm_50 \
  -gencode arch=compute_52,code=sm_52 \
  -gencode arch=compute_60,code=sm_60 \
  -gencode arch=compute_61,code=sm_61"
  CACHE STRING "CMake CUDA flags"
)

if(_cudaVersion MATCHES ".*release\ 9.*")
  message("CUDA version 9 supported")

  set(CMAKE_CUDA_FLAGS
    "${CMAKE_CUDA_FLAGS}
    -gencode arch=compute_70,code=sm_70"
    CACHE STRING "CMake CUDA flags"
  )
endif()

if(NOT ${_cudaVersion} VERSION_LESS "9.0")
  set(CMAKE_CUDA_FLAGS
    "${CMAKE_CUDA_FLAGS}
    -gencode arch=compute_70,code=sm_70"
    CACHE STRING "CMake CUDA flags"
  )
endif()

if(NOT ${_cudaVersion} VERSION_LESS "9.2")
  set(CMAKE_CUDA_FLAGS
    "${CMAKE_CUDA_FLAGS}
    -gencode arch=compute_72,code=sm_72"
    CACHE STRING "CMake CUDA flags"
  )
endif()
