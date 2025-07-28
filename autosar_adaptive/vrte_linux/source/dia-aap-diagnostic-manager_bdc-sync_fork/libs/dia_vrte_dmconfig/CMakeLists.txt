#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017-18 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required (VERSION 3.3)

project(dia_vrte_dmconfig)

set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG rb-dm-dmconfig CACHE INTERNAL "")

set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG_SRC
    dia_ConfigParserVrteJson.cpp
    dia_ConfigParserTP.cpp
    VersionInfo_LibrbDmVrteDmConfig.cpp
)

add_library(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG} SHARED ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG_SRC})

find_package(Flatbuffers REQUIRED)

# Treat warnings as errors
target_compile_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG} PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

# Create the header(s)
flatbuffers_generate_headers(
    TARGET
        DmConfig_flatbuffer_headers
    SCHEMAS
        DmConfig.fbs
    OUTPUT_DIR
        "${CMAKE_CURRENT_BINARY_DIR}/flatbuffer"
)

target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG}
    PRIVATE
        DmConfig_flatbuffer_headers
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG}
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

install(
    TARGETS ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DMCONFIG}
    LIBRARY DESTINATION ${REPONAME}/lib
        COMPONENT plugin.runtime
)

# copy the schema file
install(
    FILES
        DmConfig.fbs
        ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/etc/dm_config_Linux.json
        ${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/etc/dm_config_QNX.json
    DESTINATION share/dm_config
    COMPONENT daemon.runtime
)
