# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------
 
cmake_minimum_required(VERSION 2.8.1)
project(NoLocalAccessControl)
set(APP_NAME "NoLocalAccessControl_BT")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")


file(GLOB_RECURSE application_FILES RELATIVE
       ${CMAKE_CURRENT_SOURCE_DIR} *.cpp)
       
       
# Adds the library called

add_executable(${APP_NAME} ${application_FILES})

target_include_directories(${APP_NAME} PRIVATE  
${IAM_LIB_DIR}/grantrequest/include
${IAM_LIB_DIR}/grantstore/include
${IAM_LIB_DIR}/util/logging/include
${IAM_LIB_DIR}/iam/include
${IAM_LIB_DIR}/grant/include
${IAM_LIB_DIR}/config/include
${IAM_LIB_DIR}/common/
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/config/include  
${IAM_CONFIG_DIR}/)

target_link_libraries(${APP_NAME} iam ${flatcfg-lib_LIBRARIES} ${log-framework-if_LIBRARIES} ${GTEST_BOTH_LIBRARIES}
    ${GMOCK_BOTH_LIBRARIES})


install(TARGETS ${APP_NAME} DESTINATION share/test/BT/bin/)



#flatcfg.bin and header generation using vrteb
set(ARXML_FILES_FLATCFG 
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/project_GeneratedGrants.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/MachineManifest/prp_type1_MachineManifest.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/MachineStates.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/project_ServiceInstanceManifest.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextTransferInterface/interfaces/TextTransfer_IF.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextSenderApp/cfg/TextSender_CT.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextSenderApp/cfg/TextSender_GrantDesigns.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextReceiverApp/cfg/TextReceiver_CT.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/TextReceiverApp/cfg/TextReceiver_GrantDesigns.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/Integration/Instance_Deploy/cfg/AdaptiveApp_Example_SWCL.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/Integration/Instance_Deploy/cfg/TextReciever_ExecutionManifest.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/arxml/DynamicApps/IAMGrantCfg/Integration/Instance_Deploy/cfg/TextSender_ExecutionManifest.arxml
                
)
set(flatcfg-NoLocalAccessControl flatcfg_NoLocalAccessControl_bt)
set(fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg/iam_flatcfg.fbs")
set(json_bin "${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg/iam__swcl1_flatcfg.json")

include(vrteb_fs_cli)

##generate flatcfg header and bin
vrteb_generate_ecucfg(
   OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg
   ECUCFG_LIB ${flatcfg-NoLocalAccessControl}
   ARXML  ${ARXML_FILES_FLATCFG}
   DSL "${IAM_ROOT_DIR}/studioartifacts/dsls/IAM.ecucfgdsl"
   HEADER_SCHEMA ${fbs_bin}
   BINARY_SCHEMA ${fbs_bin}
   BINARY_JSON_DATA ${json_bin}
   ECUCFG_COMMAND "flatbuffers"
   VERBOSE
   GENERATE_CPP TRUE
)

add_custom_target(
NoLocalAccessControlBT ALL
DEPENDS
${flatcfg-NoLocalAccessControl}
)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/config/flatcfg/flatc/iam__swcl1_flatcfg.bin
    DESTINATION share/test/BT/flatbin/${APP_NAME}
)


