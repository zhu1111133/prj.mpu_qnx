cmake_minimum_required(VERSION 3.13)

project(importfmt_xaap LANGUAGES CXX)

set(lib_name "importfmt_xaap")

message(STATUS "${PROJECT_NAME}: compiled with c++${CMAKE_CXX_STANDARD}")
message(STATUS "Configure ${lib_name} in ${CMAKE_BUILD_TYPE}")

file(GLOB_RECURSE SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *.cpp)

add_library(${lib_name} OBJECT ${SOURCES})

target_compile_options(${lib_name} PRIVATE "-Werror")

target_include_directories(
  ${lib_name}
  INTERFACE
  $<INSTALL_INTERFACE:$<INSTALL_PREFIX>/${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
  inc/
)

target_link_libraries(${lib_name}
  PUBLIC
  ${CORE_TYPES_LIBRARIES}
)

install(
  TARGETS ${lib_name}
  EXPORT ${targets_export_name}
  ARCHIVE DESTINATION lib
)
