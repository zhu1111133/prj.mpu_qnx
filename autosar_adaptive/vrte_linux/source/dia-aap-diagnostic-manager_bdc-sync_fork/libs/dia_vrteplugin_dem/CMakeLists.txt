#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required (VERSION 3.3)
project (dia_vrteplugin_dem)

set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM rb-dm-dem-vrte CACHE INTERNAL "")

add_library(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM} SHARED
    dia_DemEventMemoryPersistenceModuleAraPer.cpp
    dia_DemEventMemoryPersistenceModuleAraPer.h
    dia_dyn_VRTEPluginDem.cpp
    dia_dyn_VRTEPluginDem.h
    dia_VRTEPluginDem.cpp
    dia_VRTEPluginDem.h
    VersionInfo_LibrbDmDemVrte.cpp
    VersionInfo_LibrbDmDemVrte.h
)

# Treat warnings as errors
target_compile_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM} PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

target_include_directories(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM}
   PRIVATE
       ${PROJECT_SOURCE_DIR}
)

target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM}
    PRIVATE
        ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
        ara::per
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM}
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

install(
    TARGETS ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DEM}
    LIBRARY DESTINATION ${REPONAME}/lib
        COMPONENT plugin.runtime
)
