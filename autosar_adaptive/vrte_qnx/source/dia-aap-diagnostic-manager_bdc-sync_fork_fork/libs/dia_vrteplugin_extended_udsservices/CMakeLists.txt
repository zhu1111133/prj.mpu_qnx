# @copyright 2024 ETAS GmbH. All rights reserved.

cmake_minimum_required(VERSION 3.13)

project(dia_vrteplugin_extended_udsservices)

set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN rb-dm-extended-udsservices-vrte CACHE INTERNAL "")

set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN_SRC
    src/dia_VrtePluginExtendedUdsServices.cpp
    src/dia_VrtePluginExtendedUdsServices.h
    src/dia_TesterPresentListener.cpp
    src/dia_TesterPresentListener.h
)

add_library(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN} SHARED ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN_SRC})

# Dynamic loading
target_sources(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN}
    PRIVATE
    dia_dyn_vrteplugin_extended_udsservices.h
    dia_dyn_vrteplugin_extended_udsservices.cpp
)

# Treat warnings as errors
target_compile_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN} PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")

if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN}
        PRIVATE
        "LINKER:--no-undefined"
    )
endif()

# Dependencies
# ##############
target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN}
    PUBLIC
    ${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
    PRIVATE

    # ${CORE_TYPES_LIBRARIES}
    ${RB_DIAGNOSTIC_MANAGER_LIB_ENGINE}
    ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
)

# Install
# #########

# Install the library and set the include path to the installed include directory
install(
    TARGETS ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_EXTENDED_UDSSERVICES_PLUGIN}
    LIBRARY DESTINATION ${REPONAME}/lib
    COMPONENT plugin.runtime
    PUBLIC_HEADER DESTINATION ${REPONAME}/include
    COMPONENT plugin.dev
    INCLUDES DESTINATION ${REPONAME}/include
    COMPONENT plugin.dev
)
