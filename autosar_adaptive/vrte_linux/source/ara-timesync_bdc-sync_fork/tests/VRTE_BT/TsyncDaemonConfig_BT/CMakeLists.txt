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

set(BT_NAME TsyncDaemonConfig_BT)

add_executable(${BT_NAME} ${BT_NAME}.cpp)

target_include_directories(${BT_NAME}
   PRIVATE
      $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
   )

target_link_libraries(${BT_NAME}
    PRIVATE
		Threads::Threads
		${GTEST_BOTH_LIBRARIES}
		${GMOCK}
		${core-types_LIBRARIES}
        ${flatcfg-lib_LIBRARIES}
    )

set_target_properties(${BT_NAME} PROPERTIES CXX_STANDARD 14)

target_compile_options(${BT_NAME} PRIVATE ${COMPILER_FLAGS})

install(TARGETS ${BT_NAME}
        RUNTIME DESTINATION share/tests/VRTE_BT/${PROJECT_NAME}
        COMPONENT BT
    )
# Add the BT as dependency to the build target
add_dependencies(build_BT ${BT_NAME})

add_test(${BT_NAME} ${BT_NAME})

set(MACHINE_NAME ${NAME}_M)
set(SWCL_LIST "swcl")

cfgs_generator(
    NAME
        ${BT_NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${BT_NAME}_M
)
