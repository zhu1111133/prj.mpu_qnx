find_package(GTestRabbit REQUIRED)

setup_gtest_rabbit(
    VARIANT_NAME ${MPC4_MCU_BUILD_VARIANT}
    COCO_INSTRUMENTATION_ENABLED ${COCO_INSTRUMENTATION_ENABLED} # from rabbit
)

add_subdirectory(impl)
