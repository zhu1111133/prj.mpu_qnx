# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2024 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

if(NOT ${EXM_BUILD_SCOPE} STREQUAL "stateclient")
    add_compile_definitions(__PHM_ACTIVATED__)
    message(STATUS "PHM Activated")
    message(STATUS "ARA_PHM_LIBRARIES : ${ARA_PHM_LIBRARIES}")
    message(STATUS "ARA_PHM_INCLUDE_DIRS : ${ARA_PHM_INCLUDE_DIRS}")
endif()

add_library(ses_reporter
    src/SesReporter.cpp
)

add_library(EXM::SES_REPORTER ALIAS ses_reporter)

set_target_properties(ses_reporter PROPERTIES POSITION_INDEPENDENT_CODE True)

if(NOT ${EXM_BUILD_SCOPE} STREQUAL "stateclient")
    include(CMakePackageConfigHelpers)
    include(vrteb_fs_cli)

    file(GLOB_RECURSE ARXML_FILES "arxml/*.arxml")

    vrteb_generate_phm(
        OUTDIR             ${CMAKE_CURRENT_BINARY_DIR}/_gen
        PHM_LIB            phm_supervised_entity_lib
        ARXML              ${ARXML_FILES}
        MANUAL_DEP         ON
        VERBOSE            ON
        OTHER_TOOL_OPTIONS --ftlpath ${ARA_PHM_FTL_INSTALL_DIR}
        )

    target_link_libraries(ses_reporter
        EXM::LOG
        ${ARA_PHM_LIBRARIES}
        phm_supervised_entity_lib
        )

    target_include_directories(ses_reporter BEFORE PRIVATE
        ./inc/
        ../utils/inc
        ../log/inc
        ../function_group_accessor/inc
        ../../inc
        ${ARA_PHM_INCLUDE_DIRS}
        ${PROJECT_BINARY_DIR}/_gen
        ../utils/inc
        )

else()

    target_link_libraries(ses_reporter EXM::LOG)

    target_include_directories(ses_reporter BEFORE PRIVATE
        ./inc/
        ../utils/inc
        ../log/inc
        ../function_group_accessor/inc
        ../../inc
        )
endif()
