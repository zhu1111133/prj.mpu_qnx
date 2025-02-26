#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(TEST_NAME log_channel_config_flatcfg_UT)

log_ut(NAME ${TEST_NAME}
     SRC
          ${TEST_NAME}.cpp
          ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_config_flatcfg.cpp
          ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_channel_config_flatcfg.cpp
     INCLUDE_GENERATED_HEADER
)

target_compile_definitions(${TEST_NAME}
     PRIVATE
          CFG_GOOD=/tmp/etc/${TEST_NAME}/cfg_good/
)
