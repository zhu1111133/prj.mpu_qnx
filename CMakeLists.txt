cmake_minimum_required(VERSION 3.23)

project(mpc4_mpu LANGUAGES ASM C CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}")

find_package(ra6_btc REQUIRED)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MPC4_MPU_UNIT_TEST_ENABLED)
    enable_testing()
    add_subdirectory(cmake/unit_test)
    add_subdirectory(system/ota_app/src/fv_app/unit_test)
    add_subdirectory(system/ota_app/src/utils/unit_test)
    add_subdirectory(system/security/unit_test)

    if(MPC4_MPU_PROJECT_VARIANT MATCHES "^cpj_nissan")
        # add_subdirectory(system/diag_app/cpj_nissan_app/test)
        # add_subdirectory(system/ota_app/src/cpj_nissan_app/unit_test)
    elseif(MPC4_MPU_PROJECT_VARIANT MATCHES "cpj_isuzu")
        add_subdirectory(system/diag_app/${MPC4_MPU_PROJECT_VARIANT}_app/test)
        # add_subdirectory(system/ota_app/src/${MPC4_MPU_PROJECT_VARIANT}_app/unit_test)
    else()
        add_subdirectory(system/diag_app/${MPC4_MPU_PROJECT_VARIANT}_app/test)
        add_subdirectory(system/ota_app/src/${MPC4_MPU_PROJECT_VARIANT}_app/unit_test)
    endif()
endif()

#activate CCache
include(ra6/ccache)
ra6_activate_ccache(
    LANGUAGES C CXX
)

if(RA6_ENABLE_DOXYGEN)
    #enable doxygen
    include(tools/doxygen/doxygen_cfg)  # include doxygen user config before ra6/doc
    include(ra6/doc) # activate doxygen

    ra6_doxygen_setup(
        TARGET_NAME doxygen
    )
endif()
