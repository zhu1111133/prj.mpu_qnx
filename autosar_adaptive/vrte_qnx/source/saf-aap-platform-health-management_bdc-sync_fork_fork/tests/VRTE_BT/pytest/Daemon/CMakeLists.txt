# Reuse stress-test setup to generate machine configuration with invalid version
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/tests/VRTE_BT/test_application")
include(phmcore_generation)
include(test_generation)
set(cycle_time 20)
set(software_cluster_name neutral)

# For testing invalid machine configuration files, we also supply a neutral swcl and logging configuration file
test_generation(
    CONFIG_NAME ${software_cluster_name}
    SUPERVISED_ENTITIES 0
    CHECKPOINTS 0
    PROCESSES 0
    LOG_LEVEL 6
    CYCLE_TIMES ${cycle_time}
)

# Generates machine configuration with invalid major version
phmcore_generation(
    CYCLE_TIMES ${cycle_time}
    CONFIG_NAME phmcore_invalid_major
    VERSION_MAJOR 4
    VERSION_MINOR 0
)

install(
    FILES
    ${CMAKE_CURRENT_BINARY_DIR}/neutral/binary/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    ${CMAKE_CURRENT_BINARY_DIR}/neutral/binary/phm__${software_cluster_name}_flatcfg.bin
    DESTINATION saf-aap-platform-health-management/etc/ecu-cfg/phmcore_invalid_major_${cycle_time}ms
)

# Generates machine configuration with invalid minor version
phmcore_generation(
    CYCLE_TIMES ${cycle_time}
    CONFIG_NAME phmcore_invalid_minor
    VERSION_MAJOR 1
    VERSION_MINOR 20
)

install(
    FILES
    ${CMAKE_CURRENT_BINARY_DIR}/neutral/binary/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    ${CMAKE_CURRENT_BINARY_DIR}/neutral/binary/phm__${software_cluster_name}_flatcfg.bin
    DESTINATION saf-aap-platform-health-management/etc/ecu-cfg/phmcore_invalid_minor_${cycle_time}ms
)

# Generates SWCL configuration file with invalid major version
test_generation(
    CONFIG_NAME swcl_invalid_major
    SUPERVISED_ENTITIES 0
    CHECKPOINTS 0
    PROCESSES 1
    LOG_LEVEL 3
    CYCLE_TIMES ${cycle_time}
    VERSION_MAJOR 5
    VERSION_MINOR 0
)

# Generates SWCL configuration file with invalid minor version
test_generation(
    CONFIG_NAME swcl_invalid_minor
    SUPERVISED_ENTITIES 0
    CHECKPOINTS 0
    PROCESSES 1
    LOG_LEVEL 3
    CYCLE_TIMES ${cycle_time}
    VERSION_MAJOR 6
    VERSION_MINOR 20
)