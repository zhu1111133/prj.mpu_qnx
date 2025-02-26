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
message(STATUS "Configure ${APP_NAME} in ${CMAKE_BUILD_TYPE}")

# choose whether to use prd_linux or prd_qnx and related libs based on OS
if (${TARGET} STREQUAL "QNX")
  set(PRD_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/deliverables/src/prd_qnx/inc/")
  set(SECPOL_MOCKPOSIX_LIB secpol mockposix)
elseif (NOT ${TARGET} STREQUAL "QNX")
  set(PRD_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/deliverables/src/prd_linux/inc/")
  set(SECPOL_MOCKPOSIX_LIB "")
endif()

set(APP_NAME "PRD_APL_CT")
exm_ct(NAME ${APP_NAME}
    SRC_FILES
      PRD_APL_CT.cpp
      ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser
    INCLUDES
      ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/processDriver_CT/mocks/
      ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
      ${PRD_INCLUDE_DIR}
      ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/fds/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/exclt/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/
    LINKS
      EXM::APL
      EXM::PRD_BASE
      ${SECPOL_MOCKPOSIX_LIB}
)

set(APP_NAME "PRD_MFE_CT")
exm_ct(NAME ${APP_NAME}
    SRC_FILES
      PRD_MFE_CT.cpp
      ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser
      ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ManifestFrontEndPlatform.cpp # to be able to mock ConfigGetter
    INCLUDES
      ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/processDriver_CT/mocks/
      ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
      ${PRD_INCLUDE_DIR}
      ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/fds/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
    LINKS
      EXM::PRD_BASE
      EXM::MFE
      mockposix # has to be last, order matters
)