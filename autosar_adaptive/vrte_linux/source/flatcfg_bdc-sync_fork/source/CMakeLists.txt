# @copyright 2022 Robert Bosch GmbH. All rights reserved.

add_library(
    flatcfg SHARED

    #
    # sources are added in the subdirectories below
    #
)

target_link_libraries(
    flatcfg
    PRIVATE
    PUBLIC
    flatcfg-api
    ${CORE_TYPES_LIBRARIES}
)

target_include_directories(
    flatcfg

    PUBLIC
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>

    PRIVATE
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source/>
    $<BUILD_INTERFACE:${CORE_TYPE_INCLUDE_DIRS}>
)

add_subdirectory(flatcfg)

install(
    TARGETS flatcfg
    EXPORT ${PROJECT_NAME}-config
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    COMPONENT library
)

# Add dependency to build, so it is build correctly
add_dependencies(build_library flatcfg)
