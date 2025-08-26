# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================
set(BT_NAME Daemon_TimeoutMonitoring_BT)

add_executable(${BT_NAME}
		${BT_NAME}.cpp
	)

target_include_directories(${BT_NAME}
   PRIVATE
      $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
      $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common/mocks/include>
      $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/ara/tsync>
      $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
   )

target_link_libraries(${BT_NAME}
   PRIVATE
		Threads::Threads
		${GTEST_BOTH_LIBRARIES}
		${GMOCK}
		${LIB_NAME}
		${core-types_LIBRARIES}
    )

install(TARGETS ${BT_NAME}
        RUNTIME DESTINATION share/tests/VRTE_BT/${PROJECT_NAME}
        COMPONENT BT
    )

# Add the BT as dependency to the build target
add_dependencies(build_BT ${BT_NAME})

# ctest support for Native Linux execution
add_test(${BT_NAME} ${BT_NAME})

# This generates tsync__Machine_flatcfg.bin under "_bin/tests/etc/Daemon_TimeoutMonitoring_BT/tsyncd/"
cfgs_generator(
    NAME
        ${BT_NAME}
    ARXML_PATH
        ${CMAKE_SOURCE_DIR}/model
    MACHINE_NAME
        Machine
)
