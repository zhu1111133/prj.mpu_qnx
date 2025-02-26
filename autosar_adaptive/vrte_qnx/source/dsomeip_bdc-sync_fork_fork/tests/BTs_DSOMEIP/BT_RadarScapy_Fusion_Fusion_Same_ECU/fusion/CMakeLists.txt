# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

set(TARGET_NAME1 "${THIS_TEST_NAME}_Fusion1")
set(TARGET_NAME2 "${THIS_TEST_NAME}_Fusion2")

add_executable(${TARGET_NAME1}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../common_cpp/main_fusion.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/fusion_activity.cpp
    )

target_compile_definitions(${TARGET_NAME1} PRIVATE PORT=31338)

target_include_directories(${TARGET_NAME1}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        )

target_link_libraries(${TARGET_NAME1}
        ${THIS_TEST_NAME}_comapi
        it::utils)

add_dependencies(${THIS_TEST_NAME}
        ${TARGET_NAME1})

add_executable(${TARGET_NAME2}
        ${CMAKE_CURRENT_SOURCE_DIR}/../../common_cpp/main_fusion.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/fusion_activity.cpp
        )

target_compile_definitions(${TARGET_NAME2} PRIVATE PORT=31337)

target_include_directories(${TARGET_NAME2}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        )

target_link_libraries(${TARGET_NAME2}
        ${THIS_TEST_NAME}_comapi
        it::utils)

add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME2})

install(
        PROGRAMS ${CMAKE_BINARY_DIR}/bin/${TARGET_NAME1}_BTs_DSOMEIP
        DESTINATION ${INSTALL_FOLDER}/bin/FS2
        RENAME "${THIS_TEST_NAME}_Fusion_BTs_DSOMEIP"
        COMPONENT ${THIS_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

install(
    PROGRAMS ${CMAKE_BINARY_DIR}/bin/${TARGET_NAME2}_BTs_DSOMEIP
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    RENAME "${THIS_TEST_NAME}_Fusion2_BTs_DSOMEIP"
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
