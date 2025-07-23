#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required(VERSION 3.13)

project(dia_vrteplugin_rbdiag_udsservices)

set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES rb-dm-rbdiag-udsservices-vrte CACHE INTERNAL "")

add_library(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES} SHARED)

# Our own private headers
target_include_directories(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
    PRIVATE
        src
)

# Dynamic loading
target_sources(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
    PRIVATE
        dia_dyn_vrteplugin_rbdiag_udsservices.h
        dia_dyn_vrteplugin_rbdiag_udsservices.cpp
)

# Sources are added in the subdirectories
add_subdirectory(src/dia/vrteplugin/rbdiag/udsservices)

# Treat warnings as errors
target_compile_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES} PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

# Dependencies
###############

target_include_directories(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
   PRIVATE
       "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)

target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
    PUBLIC
        ${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
    PRIVATE
        ${core-types_LIBRARIES}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ECURESET}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ENGINE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ROUTINES}
        ${RB_DIAGNOSTIC_MANAGER_LIB_SECURITY}
        ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
        aradiagd_flatcfg_headers
)

# Install
##########

# Install the library and set the include path to the installed include directory
install(
    TARGETS ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
    LIBRARY DESTINATION ${REPONAME}/lib
        COMPONENT plugin.runtime
    PUBLIC_HEADER DESTINATION ${REPONAME}/include
        COMPONENT plugin.dev
    INCLUDES DESTINATION ${REPONAME}/include
        COMPONENT plugin.dev
)
