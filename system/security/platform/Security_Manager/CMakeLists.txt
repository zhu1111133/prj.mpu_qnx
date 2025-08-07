cmake_minimum_required(VERSION 3.0.0)
project(SecurityService)

set(SECURITY_SERVICE_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}")

message(STATUS "Compiling Security Service for ppj_fvg4")
add_subdirectory(service_ppj_fvg4)
