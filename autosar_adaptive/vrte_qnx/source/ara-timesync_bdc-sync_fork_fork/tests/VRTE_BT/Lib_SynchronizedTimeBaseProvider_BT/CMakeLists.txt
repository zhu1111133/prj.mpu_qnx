# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
#  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =================================================================================

set(BT_NAME Lib_SynchronizedTimeBaseProvider_BT)

add_executable(${BT_NAME}
        ${BT_NAME}.cpp
    )

target_include_directories(${BT_NAME}
   PRIVATE
      $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
      $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
      $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common/mocks/include>
      $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
      $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
   )

target_link_libraries(${BT_NAME}
    PRIVATE
        Threads::Threads
        ${GTEST_BOTH_LIBRARIES}
        ${GMOCK}
        ${LIB_NAME}
        ${UTILITY_LIB_NAME}
        ${core-types_LIBRARIES}
    )

install(TARGETS ${BT_NAME}
        RUNTIME DESTINATION share/tests/VRTE_BT/${PROJECT_NAME}
        COMPONENT BT
    )
# Add the BT as dependency to the build target
add_dependencies(build_BT ${BT_NAME})

add_test(${BT_NAME} ${BT_NAME})

cfgs_generator(
    NAME
        ${BT_NAME}
    ARXML_PATH
        ${CMAKE_SOURCE_DIR}/model
    MACHINE_NAME
        Machine
)