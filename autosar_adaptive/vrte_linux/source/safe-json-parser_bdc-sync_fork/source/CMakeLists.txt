# @copyright 2020 Robert Bosch GmbH. All rights reserved.

add_library(
    rb-json-parser
    SHARED
    #
    # sources are added in the subdirectories below
    #
)

target_link_libraries (
    rb-json-parser
    PUBLIC
        rb-json-parser-api
)

target_include_directories(
    rb-json-parser

    PUBLIC
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>

    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source/>
    )

add_subdirectory (bosch)

install(
    TARGETS rb-json-parser
    EXPORT ${PROJECT_NAME}-config
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    COMPONENT library
    )

# Add dependency to install_library, so it is build correctly
add_dependencies(build_library rb-json-parser)
