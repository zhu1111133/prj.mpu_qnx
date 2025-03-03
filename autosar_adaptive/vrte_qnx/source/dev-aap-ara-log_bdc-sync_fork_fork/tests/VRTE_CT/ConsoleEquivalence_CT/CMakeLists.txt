#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(NAME ConsoleEquivalence_CT)

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME}
    PRIVATE
        ${log-dlt-lib_INCLUDE_DIRS}
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

target_link_libraries(${NAME}
    PRIVATE
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC}
        ${log-dlt-lib_LIBRARIES}
        rb-aralog-if
)

log_ct(${NAME})
