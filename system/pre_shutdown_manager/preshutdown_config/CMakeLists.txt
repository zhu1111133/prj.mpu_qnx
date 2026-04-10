cmake_minimum_required(VERSION 3.22)

set(COMPONENT_NAME preshutdown_config)

project(${COMPONENT_NAME} LANGUAGES CXX)

add_library(${COMPONENT_NAME} STATIC src/preshutdown_config.cpp)

target_include_directories(${COMPONENT_NAME}
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/inc/>
)

install(DIRECTORY inc/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${COMPONENT_NAME}/
    PATTERN "*.hpp"
)

install(
  TARGETS ${COMPONENT_NAME}
   ARCHIVE DESTINATION ${INSTALL_PATH_LIB}
)