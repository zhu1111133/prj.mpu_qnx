#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(NAME ReadConfigWithCreateLogger_BT)

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME}
    PRIVATE
        ${log-dlt-lib_INCLUDE_DIRS}
)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})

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
