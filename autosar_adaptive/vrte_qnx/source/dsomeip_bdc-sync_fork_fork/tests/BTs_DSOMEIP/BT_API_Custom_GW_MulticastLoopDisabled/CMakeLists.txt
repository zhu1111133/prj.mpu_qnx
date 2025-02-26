# --------------------------------------------------------------------------
# Copyright (c) DENSO CORPORATION, 2023. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

setup_int_test_base_custom_gw()

# Common settings, which are used in subdirectories of the test
get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
set(INSTALL_FOLDER "share/tests/${CURRENT_TEST_TYPE}/${THIS_TEST_NAME}")
set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")
set(CUSTOM_TARGET_NAME_SERVER ${THIS_TEST_NAME}_custom_gw_server)

# Set a custom target, which can be used to build the INT test including dependencies
# Need to add this to the ALL target, because it's linked against ecucfg and dsomeip
add_custom_target(${CUSTOM_TARGET_NAME_SERVER}_wrapper ALL)
add_executable(${CUSTOM_TARGET_NAME_SERVER}
    custom_gw_server.cpp
)

target_include_directories(${CUSTOM_TARGET_NAME_SERVER}
PUBLIC
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(${CUSTOM_TARGET_NAME_SERVER}
    PRIVATE com-someip
    PRIVATE someip_log
    PRIVATE com_utils
    PRIVATE it::utils
)

add_dependencies(${CUSTOM_TARGET_NAME_SERVER}
    common_log_flatcfg
)

find_dependency(Threads)

install(
    TARGETS ${CUSTOM_TARGET_NAME_SERVER}
    DESTINATION ${INSTALL_FOLDER}
)


add_dependencies(${CUSTOM_TARGET_NAME_SERVER}_wrapper ${CUSTOM_TARGET_NAME_SERVER})
add_dependencies(${CURRENT_TEST_TYPE} ${CUSTOM_TARGET_NAME_SERVER})

#### Client part
set(CUSTOM_TARGET_NAME_CLIENT ${THIS_TEST_NAME}_custom_gw_client)

# Set a custom target, which can be used to build the INT test including dependencies
# Need to add this to the ALL target, because it's linked against ecucfg and dsomeip
add_custom_target(${CUSTOM_TARGET_NAME_CLIENT}_wrapper ALL)
add_executable(${CUSTOM_TARGET_NAME_CLIENT}
    custom_gw_client.cpp
)

target_include_directories(${CUSTOM_TARGET_NAME_CLIENT}
PUBLIC
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(${CUSTOM_TARGET_NAME_CLIENT}
    PRIVATE com-someip
    PRIVATE someip_log
    PRIVATE com_utils
    PRIVATE it::utils
)

add_dependencies(${CUSTOM_TARGET_NAME_CLIENT}
    common_log_flatcfg
)

find_dependency(Threads)

install(
    TARGETS ${CUSTOM_TARGET_NAME_CLIENT}
    DESTINATION ${INSTALL_FOLDER}
)


add_dependencies(${CUSTOM_TARGET_NAME_CLIENT}_wrapper ${CUSTOM_TARGET_NAME_CLIENT})
add_dependencies(${CURRENT_TEST_TYPE} ${CUSTOM_TARGET_NAME_CLIENT})

add_subdirectory(cfg)
