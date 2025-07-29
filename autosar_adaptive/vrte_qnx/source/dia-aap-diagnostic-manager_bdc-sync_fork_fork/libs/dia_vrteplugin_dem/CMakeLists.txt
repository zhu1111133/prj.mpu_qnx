# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)
project (dia_vrteplugin_dem)

add_library(rb-dm-dem-vrte
    dia_DemEventMemoryPersistenceModuleAraPer.cpp
    dia_DemEventMemoryPersistenceModuleAraPer.h
    dia_dyn_VRTEPluginDem.cpp
    dia_dyn_VRTEPluginDem.h
    dia_VRTEPluginDem.cpp
    dia_VRTEPluginDem.h
    ExtendedDataCollectionStrategyVrte.cpp
    ExtendedDataCollectionStrategyVrte.h
    SnapshotDataCollectionStrategyVrte.cpp
    SnapshotDataCollectionStrategyVrte.h
    VersionInfo_LibrbDmDemVrte.cpp
    VersionInfo_LibrbDmDemVrte.h
)

# Treat warnings as errors
#target_compile_options(rb-dm-dem-vrte PRIVATE
 #   "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
#)

target_include_directories(rb-dm-dem-vrte
    PUBLIC
       ${PROJECT_SOURCE_DIR}
)

target_link_libraries(rb-dm-dem-vrte
    PRIVATE
        ${RB_DIAGNOSTIC_MANAGER_LIB_PERSISTENCE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_DEM_BASE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
        ara::per
        aradiagd_flatcfg_headers
    PUBLIC
        rb-dm-rbdiag-diagnosticservices-vrte
)

coverage_ctc_instrument_target(rb-dm-dem-vrte)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(rb-dm-dem-vrte
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

install(
    TARGETS rb-dm-dem-vrte
    LIBRARY DESTINATION ${REPONAME}/lib
        COMPONENT plugin.runtime
)
