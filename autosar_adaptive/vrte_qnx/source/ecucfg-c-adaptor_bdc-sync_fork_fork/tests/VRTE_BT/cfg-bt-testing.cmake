# ******************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# ******************************************************************************************************************

# header and bin files generator helper
function(cfg_bt)
    cmake_parse_arguments(CFG_BT
        ""
        "NAME;MACHINE_NAME"
        "SRC;SWCL_LIST"
        ${ARGN}
    )

    find_package(core-types REQUIRED)

    add_executable(${CFG_BT_NAME}
            ${CFG_BT_SRC}
        )

    add_test(${CFG_BT_NAME} ${CFG_BT_NAME})

    target_include_directories(${CFG_BT_NAME}
        PRIVATE
            $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
            ${flatcfg-lib_INCLUDE_DIRS}
        )

    target_include_directories(${CFG_BT_NAME} SYSTEM
        PRIVATE
            ${CMAKE_SOURCE_DIR}/include/bosch/vrte/${ARA_VERSION}
            $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
        )

    target_link_libraries(${CFG_BT_NAME} PRIVATE
            ${flatcfg-lib_LIBRARIES}
            ${LIB_NAME}
            ${GTEST_BOTH_LIBRARIES}
        )

    log_cfgs_generator(
        NAME
            ${CFG_BT_NAME}
        ARXML_PATH
            ${CMAKE_CURRENT_SOURCE_DIR}/arxml
        TARGET_FS
            ${CFG_BT_NAME}_vrte_fs
        MACHINE_NAME
            ${CFG_BT_MACHINE_NAME}
        SWCL_LIST
            ${CFG_BT_SWCL_LIST}
    )

    install(TARGETS ${CFG_BT_NAME}
            RUNTIME DESTINATION share/test/VRTE_BT/${PROJECT_NAME}
            COMPONENT BT
        )

    # install machine bin congiuration
    set(flatcfg_dir "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${NAME}_vrte_fs/machine/flatc")
    install(DIRECTORY ${flatcfg_dir}/
        DESTINATION
            tests/etc/${NAME}/dltd
        FILES_MATCHING
            PATTERN "*.bin"
            PATTERN "*.h" EXCLUDE
    )
    set(flatcfg_dir "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${NAME}_vrte_fs/swcl/flatc")
    install(DIRECTORY ${flatcfg_dir}/
        DESTINATION
            tests/etc/${NAME}/dltd
        FILES_MATCHING
            PATTERN "*_dltd__*.bin" # log_dltd__swcl_flatcfg
            PATTERN "*.h" EXCLUDE
    )

    # install swcl bin congiuration
    set(flatcfg_dir "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${NAME}_vrte_fs/swcl/flatc")
    install(DIRECTORY ${flatcfg_dir}/
        DESTINATION
            tests/etc/${NAME}/process
        FILES_MATCHING
            PATTERN "*.bin"
            PATTERN "*.h" EXCLUDE
            PATTERN "*_dltd__*.bin" EXCLUDE # log_dltd__swcl_flatcfg
    )

    set(LOADINGECUCFG_ENV
        ECUCFG_ENV_VAR_ROOTFOLDER=${flatcfg_dir}
        )

    set_tests_properties(${CFG_BT_NAME} PROPERTIES ENVIRONMENT "${LOADINGECUCFG_ENV}")

endfunction()
