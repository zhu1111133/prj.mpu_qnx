#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# flatcfg header and bin files generator helper
function(cfgs_generator)
    cmake_parse_arguments(CFG
        ""
        "NAME;ARXML_PATH;SWCL_NAME;MACHINE_NAME"
        ""
        ${ARGN}
    )

    message(STATUS ">>>> NAME:                 ${CFG_NAME}")
    message(STATUS ">>>> ARXML_PATH:           ${CFG_ARXML_PATH}")
    message(STATUS ">>>> SWCL_NAME:            ${CFG_SWCL_NAME}")
    message(STATUS ">>>> MACHINE_NAME:         ${CFG_MACHINE_NAME}")

    # load vrte_fs cmake library for ecucfg gen
    include(vrteb_fs_cli)

    file(GLOB ARXML_FILES ${CFG_ARXML_PATH}/*.arxml)
    set(VRTEB_DIR "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${CFG_NAME}")

    # variables for machine config
    string(TOLOWER ${CFG_MACHINE_NAME} MACHINE_DIR)
    set(FC_MACHINE_NAME "tsync")
    set(MACHINE_FBS_BIN "${VRTEB_DIR}/machine/${FC_MACHINE_NAME}_flatcfg.fbs")
    set(DSL_MACHINE "${CMAKE_SOURCE_DIR}/src/ecucfgdsl/TSYNC_MACHINE.ecucfgdsl")
    set(MACHINE_JSON_BIN "${VRTEB_DIR}/machine/${MACHINE_DIR}/${FC_MACHINE_NAME}__${CFG_MACHINE_NAME}_flatcfg.json")

    vrteb_generate_ecucfg(
        OUTDIR
            ${VRTEB_DIR}/machine
        ECUCFG_LIB
            ${CFG_NAME}_machine_config
        ARXML
            ${ARXML_FILES}
        DSL
            ${DSL_MACHINE}
        ECUCFG_COMMAND
            "flatbuffers"
        HEADER_SCHEMA
            ${MACHINE_FBS_BIN}
        BINARY_SCHEMA
            ${MACHINE_FBS_BIN}
        BINARY_JSON_DATA
            ${MACHINE_JSON_BIN}
    )

    target_link_libraries(${CFG_NAME}
                PRIVATE ${CFG_NAME}_machine_config
    )

    add_dependencies(${CFG_NAME} ${CFG_NAME}_machine_config)

    set(MACHINE_CFG_FILE "${VRTEB_DIR}/machine/flatc/${FC_MACHINE_NAME}__${CFG_MACHINE_NAME}_flatcfg.bin")

    install(
        FILES
            ${MACHINE_CFG_FILE}
        DESTINATION tests/etc/${CFG_NAME}/tsyncd
    )
endfunction()
