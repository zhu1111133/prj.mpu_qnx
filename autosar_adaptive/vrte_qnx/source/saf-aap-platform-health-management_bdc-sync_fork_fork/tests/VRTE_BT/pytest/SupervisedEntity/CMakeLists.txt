# Reuse stress-test setup to generate machine configuration with invalid version
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/tests/VRTE_BT/test_application")

include(test_generation)

# Generates process configuration file with invalid major version
test_generation(
    CONFIG_NAME phm_process_invalid_major
    SUPERVISED_ENTITIES 1
    CHECKPOINTS 1
    PROCESSES 1
    LOG_LEVEL 5
    CYCLE_TIMES 10
    VERSION_MAJOR 5
    VERSION_MINOR 0
)

# Generates process configuration file with invalid minor version
test_generation(
    CONFIG_NAME phm_process_invalid_minor
    SUPERVISED_ENTITIES 1
    CHECKPOINTS 1
    PROCESSES 1
    LOG_LEVEL 5
    CYCLE_TIMES 10
    VERSION_MAJOR 6
    VERSION_MINOR 20
)

install(
    FILES
    ${CMAKE_CURRENT_BINARY_DIR}/phm_process_invalid_major/binary/phm__phm_process_invalid_major_flatcfg.bin
    ${CMAKE_CURRENT_BINARY_DIR}/phm_process_invalid_major/binary/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-tester-daemon/etc/ecu-cfg/librb_phmtest_process0_invalid_major
)

install(
    FILES
    ${CMAKE_CURRENT_BINARY_DIR}/phm_process_invalid_minor/binary/phm__phm_process_invalid_minor_flatcfg.bin
    ${CMAKE_CURRENT_BINARY_DIR}/phm_process_invalid_minor/binary/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-tester-daemon/etc/ecu-cfg/librb_phmtest_process0_invalid_minor
)