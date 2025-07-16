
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
set(APP_NAME "CFGLDR_MFE_CT")

exm_ct(NAME ${APP_NAME}
    SRC_FILES
    CFGLDR_MFE_CT.cpp
    ${PROJECT_SOURCE_DIR}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp
    INCLUDES
      ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
      ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
      ${PROJECT_SOURCE_DIR}/tests/common/
    LINKS
      EXM::CFGLDR
      EXM::MFE
)
