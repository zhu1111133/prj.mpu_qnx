# @file CMakeLists.txt
# @copyright 2022 DENSO Corporation. All rights reserved.

set(_libname mock-ucm-ara-api_aracom)
set(_libpath mocks/vrte_if)

add_library(${_libname} INTERFACE)

target_sources(${_libname}
  INTERFACE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/VRTE_UT/${_libpath}/globals.cpp>
)

target_include_directories(${_libname}
  INTERFACE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/VRTE_UT/${_libpath}>
  INTERFACE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/inc>
)
