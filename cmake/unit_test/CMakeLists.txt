find_package(GTestRabbit REQUIRED)

if (MPC4_MCU_CODE_COVERAGE_ENABLED)
    set(COCO_INSTRUMENTATION_ENABLED ON)
else()
    set(COCO_INSTRUMENTATION_ENABLED OFF)
endif()

setup_gtest_rabbit(
    VARIANT_NAME "MPC4_MCU"
    COCO_INSTRUMENTATION_ENABLED ${COCO_INSTRUMENTATION_ENABLED}
)

add_subdirectory(unittest_settings)

# lib to link all unit test targets as dependency --> allows building all unit test targets
add_library(mpc4_mcu_app_all_unit_tests)
# dummy source file is required to create a buildable target
target_sources(
    mpc4_mcu_app_all_unit_tests
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/dummy.cpp
)


add_subdirectory(ut_example)
