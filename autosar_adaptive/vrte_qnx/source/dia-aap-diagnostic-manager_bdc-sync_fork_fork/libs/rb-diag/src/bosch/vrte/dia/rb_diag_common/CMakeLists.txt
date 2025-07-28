# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

set(RB_DIAG_COMMON_OBJ_LIB "rb-diag-common-obj" CACHE INTERNAL "")

# rb_diag_common object library
add_library(${RB_DIAG_COMMON_OBJ_LIB} OBJECT
    "ara_com/CAraComProxyFactory.h"
    "FlatCfgFactory.cpp"
    "FlatCfgFactory.h"
    "Logger.cpp"
    "Logger.h"
)

include(vrteb_fs_cli)

# generate flatbuffer headers
vrteb_generate_flatcfg(
    FLATCFG_LIB
        libaradiag_flatcfg_headers
    OUTDIR
        ${CMAKE_CURRENT_BINARY_DIR}/_gen_flatcfg
    DSL
        ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/etc/${ARA_VERSION}/LIBARADIAG.ecucfgdsl
    TOOL_CMD_OPTIONS
        "--scoped-enums"
    VERBOSE
    GENERATE_CPP
        TRUE
)

target_link_libraries(${RB_DIAG_COMMON_OBJ_LIB}
    PUBLIC
        libaradiag_flatcfg_headers
        "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_LIBRARIES}>"
        "$<BUILD_INTERFACE:${flatcfg-lib_LIBRARIES}>"
)

target_include_directories(${RB_DIAG_COMMON_OBJ_LIB}
    PUBLIC
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>"
        "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_INCLUDE_DIRS}>"
)

coverage_ctc_instrument_target(${RB_DIAG_COMMON_OBJ_LIB})

# Make code relocatable so it can be used in shared library
set_target_properties(${RB_DIAG_COMMON_OBJ_LIB} PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
