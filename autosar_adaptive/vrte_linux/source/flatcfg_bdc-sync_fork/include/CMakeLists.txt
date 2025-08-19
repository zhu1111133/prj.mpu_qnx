# @copyright 2022 Robert Bosch GmbH. All rights reserved.

add_library(flatcfg-api INTERFACE)

target_include_directories(
    flatcfg-api
    INTERFACE
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
)

# Install the public APIs
install(
    DIRECTORY flatcfg
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    COMPONENT library
    FILES_MATCHING PATTERN "*.h"
)
