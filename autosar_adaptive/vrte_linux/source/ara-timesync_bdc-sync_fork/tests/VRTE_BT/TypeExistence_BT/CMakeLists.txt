# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

set(BT_NAME TypeExistence_BT)

add_executable(${BT_NAME}
        ${BT_NAME}.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/lib/SynchronizedTimeBaseStatusImpl.cpp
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
        Threads::Threads
        ${GTEST_BOTH_LIBRARIES}
        ${GMOCK}
        ${LIB_NAME}
		${core-types_LIBRARIES}
    )

set_target_properties(${BT_NAME} PROPERTIES CXX_STANDARD 14)

target_compile_options(${BT_NAME} PRIVATE ${COMPILER_FLAGS})

install(TARGETS ${BT_NAME}
        RUNTIME DESTINATION share/tests/VRTE_BT/${PROJECT_NAME}
        COMPONENT BT
    )
# Add the BT as dependency to the build target
add_dependencies(build_BT ${BT_NAME})

add_test(${BT_NAME} ${BT_NAME}
)
