# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)
project (dia_rb_dm)

set(RB_DIAGNOSTIC_MANAGER_RB_DM rb-dm CACHE INTERNAL "")

add_executable(${RB_DIAGNOSTIC_MANAGER_RB_DM}
    dia_EngineConfig.cpp
    dia_EngineConfig.h
    dia_ProtoFactory.cpp
    dia_ProtoFactory.h
    VersionInfo_RbDm.cpp
    VersionInfo_RbDm.h
    main.cpp
)

# Treat warnings as errors
#target_compile_options(${RB_DIAGNOSTIC_MANAGER_RB_DM} PRIVATE
#    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
#)

target_compile_definitions(${RB_DIAGNOSTIC_MANAGER_RB_DM}
    PRIVATE
    RB_DIAGNOSTIC_MANAGER_SEMANTIC_VERSION=${SEMANTIC_VERSION}
)

target_include_directories (${RB_DIAGNOSTIC_MANAGER_RB_DM} PRIVATE ${PROJECT_SOURCE_DIR})

target_link_libraries(${RB_DIAGNOSTIC_MANAGER_RB_DM} PRIVATE
    Threads::Threads
    "$<$<PLATFORM_ID:QNX>:socket>"
    ${core-types_LIBRARIES}
)

coverage_ctc_instrument_target(${RB_DIAGNOSTIC_MANAGER_RB_DM})

install(
    TARGETS ${RB_DIAGNOSTIC_MANAGER_RB_DM}
    RUNTIME
        DESTINATION ${REPONAME}/bin
        COMPONENT daemon.runtime
)
