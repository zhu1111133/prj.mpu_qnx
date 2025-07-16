# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# generate flatcfg .fbs and .h files
include("${PROJECT_SOURCE_DIR}/cmake/VrtebGenerateFlatcfg.cmake")
vrteb_generate_flatcfg(
    HEADER
    TARGET         ${target_name}-flatcfg
    DSL           "${PROJECT_SOURCE_DIR}/studioartifacts/dsls/STR.ecucfgdsl"
    HEADER_OUTDIR "${CMAKE_CURRENT_BINARY_DIR}/gen/include/flatc"
)

# consume generated files
target_link_libraries(
    ${target_name}
    PRIVATE
    $<BUILD_INTERFACE:${target_name}-flatcfg>
)

# add header outdir to our include directories (minus last dir)
target_include_directories(
    ${target_name}
    PRIVATE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/gen/include>"
)

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    config.h
    data_element.h
    enums.h
    file_element.h
    file_storage.h
    key_value_storage.h
    redundancy.h
    storage.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    config.cpp
    data_element.cpp
    file_element.cpp
    file_storage.cpp
    key_value_storage.cpp
    redundancy.cpp
    storage.cpp
)

# add sources from subdirectory
add_subdirectory(_detail)
