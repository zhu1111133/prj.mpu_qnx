# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_library(cfgldr
    ./src/ConfigLoader.cpp

    ./src/FuncGroupChecker.cpp
    ./src/ConfigGetter.cpp)
MESSAGE("CONFIG LOADER VERSION: " ${ARA_VERSION})

if(${CONFIG_TYPE} STREQUAL "ECUCFG")
    # Before compiling this SW Component, in case CONFIG_TYPE is ECUCFG, then
    # the necesary EXM NodeData.ecucfg and constexpr.h files have to be generated
    # based on the current vrte_fs.

    # # ----- Generation of files ------
    message(STATUS "Generation of EXM NodeData.ecucfg and constexpor.h files will be started...")
    execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -v -d ecucfgstruct --dslfile ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/EXM.ecucfgdsl -o ${CMAKE_CURRENT_SOURCE_DIR}/gen/${ARA_VERSION}
        RESULT_VARIABLE CMD_ERROR_1
        OUTPUT_FILE CMD_OUTPUT_1)

    # # ----- deployment of files ------
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gen/${ARA_VERSION}/DataNodeStructure4EXM_constexpr.h")
        set(EXM_HEADER ${CMAKE_CURRENT_SOURCE_DIR}/gen/${ARA_VERSION}/DataNodeStructure4EXM_constexpr.h)
        message(STATUS "EXM_HEADER " ${EXM_HEADER})
        install(FILES ${EXM_HEADER} DESTINATION include/${ARA_VERSION})
    endif()

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gen/${ARA_VERSION}/EXM_nodeStructure.ecucfg")
        set(EXM_NODESTRUCTURE ${CMAKE_CURRENT_SOURCE_DIR}/gen/${ARA_VERSION}/EXM_nodeStructure.ecucfg)
        message(STATUS "EXM_NODESTRUCTURE " ${EXM_NODESTRUCTURE})
        install(FILES ${EXM_NODESTRUCTURE} DESTINATION etc/config/${ARA_VERSION})
    endif()

    target_sources(
        cfgldr PRIVATE ./src/EcuCfgUtils.cpp
    )

elseif(${CONFIG_TYPE} STREQUAL "FLATBUFFER")
    find_package(flatcfg-lib REQUIRED)

    target_sources(
        cfgldr PRIVATE ./src/FlatBufferParser.cpp
        ./src/FlatCfgUtils.cpp
    )

    target_include_directories(
        cfgldr PUBLIC ${FLATBUFFERS_INCLUDE_DIR}
        PRIVATE ${flatcfg-lib_INCLUDE_DIRS}
    )

    target_link_libraries(
        cfgldr ${flatcfg-lib_LIBRARIES}
    )

    execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs flatbuffers --dslfile ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/EXM.ecucfgdsl -o ${CMAKE_CURRENT_SOURCE_DIR}/gen)

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gen/exm_flatcfg.fbs")
        find_program(FLATC NAMES flatc REQUIRED)

        # TODO: this should be removed once build requirements in system_variant_profiles use flatcfg 4.*
        string(REGEX REPLACE "/3.*.*/vrte" "/4.0.1/vrte" FLATC "${FLATC}")

        execute_process(COMMAND ${FLATC} -o ${CMAKE_CURRENT_SOURCE_DIR}/inc/cfgldr/ar-21-11/ -c --vrte-extension ${CMAKE_CURRENT_SOURCE_DIR}/gen/exm_flatcfg.fbs RESULT_VARIABLE CMD_ERROR_2 OUTPUT_FILE CMD_OUTPUT_2)

        MESSAGE(STATUS "CMD_ERROR:" ${CMD_ERROR_2})
        MESSAGE(STATUS "CMD_OUTPUT:" ${CMD_OUTPUT_2})

        install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/inc/cfgldr/ar-21-11/exm_flatcfg_generated.h DESTINATION inc/config/${ARA_VERSION})
        file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/inc/cfgldr/ar-21-11/exm_flatcfg_generated.h DESTINATION cfgldr/${ARA_VERSION})
    endif()
endif()

set_target_properties(cfgldr PROPERTIES POSITION_INDEPENDENT_CODE True)

add_library(EXM::CFGLDR ALIAS cfgldr)

message(STATUS "ECUCFG_LIB_LIBRARIES : ${ECUCFG_LIB_LIBRARIES}")
message(STATUS "ECUCFG_LIB_INCLUDE_DIRS : ${ECUCFG_LIB_INCLUDE_DIRS}")

target_link_libraries(cfgldr
    EXM::MFE
    EXM::UTILS
    EXM::LDR
    EXM::PSN
    ${ECUCFG_LIB_LIBRARIES})

target_include_directories(cfgldr PUBLIC ./inc/ ${CMAKE_SOURCE_DIR}/_build/deliverables/src/config_loader/)
target_include_directories(cfgldr PRIVATE ${ECUCFG_LIB_INCLUDE_DIRS})

# # >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
# # TEMPORARY SOLUTION for compatibility with the legady QTs using the current EXM test framework and not Tatoo
# # -----------------------------------------------------------------------------------------------------------
# since the generated files are replacing the deployed (and in some time outdated) files from the
# ecu-configuration conan package, when deploying them there is a coallition in the Post-Build since of
# duplicated files.
#
# solution:
# 1. not "required" anymore the ecucfg-configuration conan package in the conanfile
# 2. deploy in the _ut_lib library the same generated files, so that the legacy QTs can still work
# 3. middle term solution: once the legacy QTs are migrated to the Tatoo framework, the _ut_libs directory will
# be removed and also this copy call
# the variable ECUCFG_LOCAL_NODE_STRUCTURE_PATH: is used in CMakeLists.txt when copying to _ut_libs
set(ECUCFG_LOCAL_NODE_STRUCTURE_PATH "${CMAKE_SOURCE_DIR}/_ut_libs/efucfg")
file(MAKE_DIRECTORY ${ECUCFG_LOCAL_NODE_STRUCTURE_PATH})
file(COPY ${EXM_NODESTRUCTURE} DESTINATION ${ECUCFG_LOCAL_NODE_STRUCTURE_PATH})

# # <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
