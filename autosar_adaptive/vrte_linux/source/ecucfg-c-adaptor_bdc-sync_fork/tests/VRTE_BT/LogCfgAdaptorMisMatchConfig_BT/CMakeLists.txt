# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

file(RELATIVE_PATH BT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_BT ${CMAKE_CURRENT_SOURCE_DIR})

find_package(core-types REQUIRED)

add_executable(${BT_NAME}
        ${BT_NAME}.cpp
    )

add_test(${BT_NAME} ${BT_NAME})

target_include_directories(${BT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        ${flatcfg-lib_INCLUDE_DIRS}
    )

target_include_directories(${BT_NAME} SYSTEM
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include/bosch/vrte/${ARA_VERSION}
        $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
    )

target_link_libraries(${BT_NAME} PRIVATE
        ${flatcfg-lib_LIBRARIES}
        ${LIB_NAME}
        ${GTEST_BOTH_LIBRARIES}
    )

install(TARGETS ${BT_NAME}
        RUNTIME DESTINATION share/test/VRTE_BT/${PROJECT_NAME}
        COMPONENT BT
    )

set(LOADINGECUCFG_ENV
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_SOURCE_DIR}/etc/
    )

set_tests_properties(${BT_NAME} PROPERTIES ENVIRONMENT "${LOADINGECUCFG_ENV}")
