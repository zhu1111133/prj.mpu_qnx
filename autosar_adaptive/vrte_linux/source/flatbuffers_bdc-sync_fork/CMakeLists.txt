cmake_minimum_required(VERSION 2.8.12)

project(BoschFlatBuffers LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

option(ARA_ENABLE_TESTS "Enable the UnitTest Framework [default: ON]" OFF)

add_subdirectory(flatbuffers)

if (ARA_ENABLE_TESTS)
    # BTs
    add_custom_target(build_BT)

    add_custom_target(install_BT
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=BT
        COMMENT "Install BT"
        DEPENDS build_BT
        )

    # SCTs
    add_custom_target(build_SCT)

    add_custom_target(install_SCT
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=SCT
        COMMENT "Install SCT"
        DEPENDS build_SCT
        )

    # UTs
    add_custom_target(build_UT)

    add_custom_target(install_UT
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=UT
        COMMENT "Install UT"
        DEPENDS build_UT
        )

    # Testing
    add_subdirectory(tests)
endif ()
