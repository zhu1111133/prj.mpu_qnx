#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(NAME LogState_BT)

add_executable(${NAME} ${NAME}.cpp)
target_link_libraries(${NAME} PRIVATE rb-aralog-if)

target_include_directories(${NAME} PRIVATE
                            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

log_bt(${NAME})

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${NAME}_M
)
