cmake_minimum_required(VERSION 3.14)

get_filename_component(PRD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
include(${PRD_DIR}/base.cmake)

project(slayall C CXX)

if ("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
  message (SEND_ERROR "In-source builds are not allowed.")
endif ()

message( STATUS "CMAKE_TOOLCHAIN_FILE: ${CMAKE_TOOLCHAIN_FILE}" )

add_subdirectory(log)
add_subdirectory(../pid_get_helper pid_get_helper)

add_library(slayall SHARED 
    src/AppSlayHelper.cpp
    ${CMAKE_INSTALL_PREFIX}/prd/AppSlayList.cpp)

target_include_directories(slayall PUBLIC
    ./inc
    ${PRD_DIR}/)

target_link_libraries(slayall
    PRD::PID_GET
    PRD::LOG)

install(TARGETS slayall DESTINATION usr/lib) 
install(FILES inc/AppSlayHelper.hpp DESTINATION prd/include/)

add_subdirectory(test)