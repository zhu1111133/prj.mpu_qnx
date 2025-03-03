#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required (VERSION 3.13)
project (dia_rb_dm)

set(RB_DIAGNOSTIC_MANAGER_RB_DM rb-dm CACHE INTERNAL "")

add_executable(${RB_DIAGNOSTIC_MANAGER_RB_DM}
    dia_DemExtendedDataCollectionStrategyVRTE.cpp
    dia_DemExtendedDataCollectionStrategyVRTE.h
    dia_DemSnapshotDataCollectionStrategyVRTE.cpp
    dia_DemSnapshotDataCollectionStrategyVRTE.h
    dia_EngineConfig.cpp
    dia_EngineConfig.h
    dia_IAppStateListener.h
    dia_ISampleInterface.h
    dia_ProtoFactory.cpp
    dia_ProtoFactory.h
    dia_SetCoreAffinity.h
    VersionInfo_RbDm.cpp
    VersionInfo_RbDm.h
    main.cpp
)

# Treat warnings as errors
target_compile_options(${RB_DIAGNOSTIC_MANAGER_RB_DM} PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

target_compile_definitions(${RB_DIAGNOSTIC_MANAGER_RB_DM}
    PRIVATE
    RB_DIAGNOSTIC_MANAGER_SEMANTIC_VERSION=${SEMANTIC_VERSION}
)

target_include_directories (${RB_DIAGNOSTIC_MANAGER_RB_DM} PRIVATE ${PROJECT_SOURCE_DIR})

target_link_libraries(${RB_DIAGNOSTIC_MANAGER_RB_DM}
    Threads::Threads
    "$<$<PLATFORM_ID:QNX>:socket>"
    ${core-types_LIBRARIES}
)

install(
    TARGETS ${RB_DIAGNOSTIC_MANAGER_RB_DM}
    RUNTIME
        DESTINATION ${REPONAME}/bin
        COMPONENT daemon.runtime
)
