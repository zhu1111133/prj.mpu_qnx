# @copyright 2022 Robert Bosch GmbH. All rights reserved.

add_library(rb-json-parser-api INTERFACE)

target_include_directories(
    rb-json-parser-api
    INTERFACE
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    )

# Install the public APIs
install(
    DIRECTORY bosch/vrte/json
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    COMPONENT library
    FILES_MATCHING PATTERN "*.h"
    )
