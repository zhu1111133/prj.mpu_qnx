#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# =============== BT_Sync_Order ========================
set(NAME Sync_Order_BT)

add_executable(${NAME}
               ${NAME}.cpp
)

target_include_directories(${NAME} PRIVATE
                            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

# List to collect all 3 Sync BT names to add as a build target at the end
set(ALL_BT ${NAME})

target_link_libraries(${NAME} PRIVATE
                      ${CMAKE_THREAD_LIBS_INIT}
                      rb-aralog-if
)

# =============== BT_Sync_Console ========================
set(NAME Sync_Console_BT)

list(APPEND ALL_BT ${NAME})

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME} PRIVATE
                            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
                            $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
)

target_link_libraries(${NAME} PRIVATE
                      ${CMAKE_THREAD_LIBS_INIT}
                      rb-aralog-if
                      ${GTEST_BOTH_LIBRARIES}
)

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/console/${ARA_VERSION}
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${NAME}_M
)

# =============== BT_Sync_Network ========================
set(NAME Sync_Network_BT)

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME} PRIVATE
                            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
                            $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
)

target_link_libraries(${NAME} PRIVATE
                      ${CMAKE_THREAD_LIBS_INIT}
                      rb-aralog-if
                      ${GTEST_BOTH_LIBRARIES}
)
list(APPEND ALL_BT ${NAME})

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})

foreach(BT_NAME IN LISTS ALL_BT)
    log_bt(${BT_NAME})
endforeach()

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/network/${ARA_VERSION}
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${NAME}_M
)
