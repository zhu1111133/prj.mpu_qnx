# @copyright 2023-2024 ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

project(dia_vrte_rbdiag_diagnosticservices)

add_library(rb-dm-rbdiag-diagnosticservices-vrte)

# Our own headers
target_include_directories(rb-dm-rbdiag-diagnosticservices-vrte
    PUBLIC
        src
)

# Sources are added in the subdirectories
add_subdirectory(src/dia/vrte/rbdiag/diagnosticservices)

# Treat warnings as errors
target_compile_options(rb-dm-rbdiag-diagnosticservices-vrte
    PRIVATE
        "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(rb-dm-rbdiag-diagnosticservices-vrte
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

# Dependencies
target_include_directories(rb-dm-rbdiag-diagnosticservices-vrte
    PUBLIC
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)

target_link_libraries(rb-dm-rbdiag-diagnosticservices-vrte
    PRIVATE
        ${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
        ${RB_DIAGNOSTIC_MANAGER_LIB_SECURITY}
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
        aradiagd_flatcfg_headers
)

coverage_ctc_instrument_target(rb-dm-rbdiag-diagnosticservices-vrte)

# Install
install(
    TARGETS rb-dm-rbdiag-diagnosticservices-vrte
    LIBRARY DESTINATION ${REPONAME}/lib
    COMPONENT plugin.runtime
)
