cmake_minimum_required(VERSION 3.22)

set(COMPONENT_NAME shutdown_trigger)

project(${COMPONENT_NAME} LANGUAGES C)

add_library(${COMPONENT_NAME} SHARED src/rbDyShutdownTrigger.c)

target_include_directories(${COMPONENT_NAME}
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/inc/>
)

install(DIRECTORY inc/
    DESTINATION ${INSTALL_PATH}/${COMPONENT_NAME}/
    PATTERN "*.h"
)

install(
  TARGETS ${COMPONENT_NAME}
   ARCHIVE DESTINATION ${INSTALL_PATH_LIB}
)
