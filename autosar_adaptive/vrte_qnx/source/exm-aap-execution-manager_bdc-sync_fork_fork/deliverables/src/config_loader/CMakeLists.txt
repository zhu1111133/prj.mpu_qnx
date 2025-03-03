
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(cfgldr_hdronly INTERFACE)
add_library(EXM::CFGLDR_HDRONLY ALIAS cfgldr_hdronly)

add_library(cfgldr
    ./src/ConfigLoader.cpp
    ./src/ConfigGetter.cpp)
MESSAGE("CONFIG LOADER VERSION: " ${ARA_VERSION})

add_dependencies(cfgldr cfgldr_hdronly)

MESSAGE("CONFIG_TYPE: " ${CONFIG_TYPE})
if(${CONFIG_TYPE} STREQUAL "FLATBUFFER")
    # Create the FBS file
    set(GEN_FBR_SRC_FILE ${CMAKE_CURRENT_SOURCE_DIR}/gen/exm_flatcfg.fbs)
    cmake_path(REMOVE_FILENAME GEN_FBR_SRC_FILE OUTPUT_VARIABLE GEN_FBR_SRC_DIR)
    execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs flatbuffers --dslfile ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/EXM.ecucfgdsl -o ${GEN_FBR_SRC_DIR})

    if(${BUILD_UT} MATCHES "TRUE" OR ${BUILD_CT} MATCHES "TRUE")
        MESSAGE(STATUS "Building UTs/CTs, so not generating the header file...")
        include_directories(BEFORE ${CMAKE_CURRENT_SOURCE_DIR}/inc)

        set(GEN_HDR_SRC_FILE ${CMAKE_CURRENT_SOURCE_DIR}/../../../tests/common/mocks_flatcfg/cfgldr/${ARA_VERSION}/exm_flatcfg_generated.h)
        cmake_path(REMOVE_FILENAME GEN_HDR_SRC_FILE OUTPUT_VARIABLE GEN_HDR_SRC_DIR)
    elseif(EXISTS ${GEN_FBR_SRC_FILE})
        set(GEN_HDR_SRC_FILE ${CMAKE_CURRENT_SOURCE_DIR}/gen/cfgldr/${ARA_VERSION}/exm_flatcfg_generated.h)
        cmake_path(REMOVE_FILENAME GEN_HDR_SRC_FILE OUTPUT_VARIABLE GEN_HDR_SRC_DIR)

        execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs flatc -cpp --scoped-enums --dslfile ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/EXM.ecucfgdsl -o ${GEN_HDR_SRC_DIR})
    endif()

    if(EXISTS ${GEN_HDR_SRC_FILE})
        MESSAGE(STATUS "Copy over the FLATCFG header file (either the generated one or the mocked one)...")
        # The destination is in the BINARY directory because it is needed for the pipeline Astree/Coverity tests
        set(GEN_HDR_DEST_FILE ${CMAKE_BINARY_DIR}/inc/cfgldr/${ARA_VERSION}/exm_flatcfg_generated.h)
        cmake_path(REMOVE_FILENAME GEN_HDR_DEST_FILE OUTPUT_VARIABLE GEN_HDR_DEST_DIR)
        file(MAKE_DIRECTORY ${GEN_HDR_DEST_DIR})
        file(MD5 ${GEN_HDR_SRC_FILE} HDR_HASH)
        MESSAGE(STATUS "MD5 of " ${GEN_HDR_SRC_FILE} " is " ${HDR_HASH})
        file(COPY_FILE ${GEN_HDR_SRC_FILE} ${GEN_HDR_DEST_FILE})
        file(MD5 ${GEN_HDR_DEST_FILE} HDR_HASH)
        MESSAGE(STATUS "MD5 of " ${GEN_HDR_DEST_FILE} " is " ${HDR_HASH})
    endif()

    find_package(flatcfg-lib REQUIRED)

    target_sources(
        cfgldr PRIVATE ./src/FlatBufferParser.cpp
        ./src/FlatCfgUtils.cpp
    )

    target_include_directories(
        cfgldr_hdronly INTERFACE
            ${FLATBUFFERS_INCLUDE_DIR}
            ${GEN_HDR_DEST_DIR}
            ${CMAKE_BINARY_DIR}/inc)

    target_include_directories(
        cfgldr PUBLIC
            ${FLATBUFFERS_INCLUDE_DIR}
        PRIVATE ${flatcfg-lib_INCLUDE_DIRS}
    )

    target_link_libraries(
        cfgldr cfgldr_hdronly ${flatcfg-lib_LIBRARIES}
    )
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

target_include_directories(cfgldr BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/config_loader/inc/
    ${EM_APPL}/deliverables/src/manifest_front_end/inc
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/src/process_state_notifier/inc
    ${EM_APPL}/deliverables/inc/${AR_VERSION}
    ${EM_APPL}/deliverables/src/ldr/inc
    ${EM_APPL}/deliverables/src/function_group_accessor/inc
    ${EM_APPL}/deliverables/src/execution_manager_base/inc
    ${EM_APPL}/deliverables/src/prd_base/inc
    ${EM_APPL}/deliverables/src/app_launcher/inc
)

# # >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
# # TEMPORARY SOLUTION for compatibility with the legady QTs using the current EXM test framework and not Tatoo
# #-----------------------------------------------------------------------------------------------------------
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
