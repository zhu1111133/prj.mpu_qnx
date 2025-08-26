#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_CT ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${NAME} ${NAME}.cpp
    ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_config_flatcfg.cpp
)

log_ct(${NAME})

target_include_directories(${NAME} PRIVATE
                           ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log
)

target_link_libraries(${NAME} PRIVATE
                      rb-aralog-if
                      ${GMOCK}
                      ${GTEST_BOTH_LIBRARIES}
)

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
)
