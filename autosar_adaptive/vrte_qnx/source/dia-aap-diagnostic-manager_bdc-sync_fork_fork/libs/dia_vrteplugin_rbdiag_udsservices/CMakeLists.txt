# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required(VERSION 3.13)

project(dia_vrteplugin_rbdiag_udsservices)

add_library(rb-dm-rbdiag-udsservices-vrte)

# Our own private headers
target_include_directories(rb-dm-rbdiag-udsservices-vrte
    PRIVATE
        src
)

# Dynamic loading
target_sources(rb-dm-rbdiag-udsservices-vrte
    PRIVATE
        dia_dyn_vrteplugin_rbdiag_udsservices.h
        dia_dyn_vrteplugin_rbdiag_udsservices.cpp
)

# Sources are added in the subdirectories
add_subdirectory(src/dia/vrteplugin/rbdiag/udsservices)

# Treat warnings as errors
target_compile_options(rb-dm-rbdiag-udsservices-vrte PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(rb-dm-rbdiag-udsservices-vrte
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

# Dependencies
###############

target_include_directories(rb-dm-rbdiag-udsservices-vrte
   PRIVATE
       "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)

target_link_libraries(rb-dm-rbdiag-udsservices-vrte
    PUBLIC
        ${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
    PRIVATE
        rb-dm-rbdiag-diagnosticservices-vrte
        ${core-types_LIBRARIES}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ECURESET}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ENGINE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ROUTINES}
        ${RB_DIAGNOSTIC_MANAGER_LIB_SECURITY}
        ${RB_DIAGNOSTIC_MANAGER_LIB_PERSISTENCE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
        aradiagd_flatcfg_headers
)

coverage_ctc_instrument_target(rb-dm-rbdiag-udsservices-vrte)

# Install
##########

# Install the library and set the include path to the installed include directory
install(
    TARGETS rb-dm-rbdiag-udsservices-vrte
    LIBRARY DESTINATION ${REPONAME}/lib
        COMPONENT plugin.runtime
    PUBLIC_HEADER DESTINATION ${REPONAME}/include
        COMPONENT plugin.dev
    INCLUDES DESTINATION ${REPONAME}/include
        COMPONENT plugin.dev
)
