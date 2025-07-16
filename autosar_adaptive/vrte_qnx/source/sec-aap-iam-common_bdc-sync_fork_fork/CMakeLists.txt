# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------
 
cmake_minimum_required(VERSION 2.8.1)
project(sec-aap-iam)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

find_package(flatcfg-lib)
if (flatcfg-lib_FOUND)
    message(STATUS "flatcfg is available and can be used.")
    message(STATUS "flatcfg-lib: ${flatcfg-lib_LIBRARIES}")
else()
    message(STATUS "flatcfg is not available!")
endif()

if(DO_COVERAGE)
    find_package(Coverage REQUIRED)
endif()


#Enab
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

set(CUSTOM_CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin CACHE FILEPATH "Path were runtime will be stored")
set(CUSTOM_CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib CACHE FILEPATH "Path were all libraries will be stored")
set(IAM_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/source/ara/iam)
set(IAM_CONFIG_DIR ${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg/flatc)
set(IAM_UT_TEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/tests/VRTE_UT)
set(IAM_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(source)
add_subdirectory("tests")


#flatcfg.bin and header generation using vrteb
set(ARXML_FILES_FLATCFG 
                ${CMAKE_SOURCE_DIR}/arxml/project_GeneratedGrants.arxml
                ${CMAKE_SOURCE_DIR}/arxml/MachineManifest/prp_type1_MachineManifest.arxml
                #${CMAKE_SOURCE_DIR}/arxml/prpClass1_SWCluster.arxml
                ${CMAKE_SOURCE_DIR}/arxml/MachineStates.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/project_ServiceInstanceManifest.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextTransferInterface/ApplicationStateFG.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextTransferInterface/MachineStates.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextTransferInterface/interfaces/TextTransfer_IF.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextTransferInterface/datatypes/DataPacket_DT.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextTransferInterface/datatypes/Adaptive_PlatformTypes.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextSenderApp/cfg/TextSender_CT.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextSenderApp/cfg/TextSender_GrantDesigns.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextReceiverApp/cfg/TextReceiver_CT.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextReceiverApp/cfg/TextReceiver_GrantDesigns.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/Integration/Instance_Deploy/cfg/AdaptiveApp_Example_SWCL.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/Integration/Instance_Deploy/cfg/TextReciever_ExecutionManifest.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/Integration/Instance_Deploy/cfg/TextSender_ExecutionManifest.arxml
                ${CMAKE_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/RemoteSubjects.arxml
                
)

set(fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg/iam_flatcfg.fbs")
set(json_bin "${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg/iam__swcl1_flatcfg.json")

include(vrteb_fs_cli)

set(flatcfg-iam-build flatcfg-gen-iam)


##generate flatcfg header and bin
vrteb_generate_ecucfg(
   OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg
   ECUCFG_LIB ${flatcfg-iam-build}
   ARXML  ${ARXML_FILES_FLATCFG}
   DSL "${CMAKE_CURRENT_SOURCE_DIR}/studioartifacts/dsls/IAM.ecucfgdsl"
   HEADER_SCHEMA ${fbs_bin}
   BINARY_SCHEMA ${fbs_bin}
   BINARY_JSON_DATA ${json_bin}
   ECUCFG_COMMAND "flatbuffers"
   VERBOSE
   GENERATE_CPP TRUE
)


add_library(
    IamFlatcfg STATIC
    ${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg/flatc/iam_flatcfg_generated.h
)

target_link_libraries(IamFlatcfg ${flatcfg-iam-build})
set_target_properties(IamFlatcfg PROPERTIES LINKER_LANGUAGE CXX)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg/flatc/iam__swcl1_flatcfg.bin
    DESTINATION share/test/BT/flatbin/
)
