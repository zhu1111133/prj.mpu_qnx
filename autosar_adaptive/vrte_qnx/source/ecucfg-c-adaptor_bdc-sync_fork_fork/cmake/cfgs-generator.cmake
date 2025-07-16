# ******************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# ******************************************************************************************************************

# header and bin files generator helper
function(log_cfgs_generator)
    cmake_parse_arguments(CFG
        ""
        "NAME;ARXML_PATH;TARGET_FS;MACHINE_NAME"
        "SWCL_LIST"
        ${ARGN}
    )

    message(STATUS ">>>> NAME:                 ${CFG_NAME}")
    message(STATUS ">>>> ARXML_PATH:           ${CFG_ARXML_PATH}")
    message(STATUS ">>>> TARGET_FS:            ${CFG_TARGET_FS}")
    message(STATUS ">>>> MACHINE_NAME:         ${CFG_MACHINE_NAME}")
    message(STATUS ">>>> SWCL_LIST:            ${CFG_SWCL_LIST}")

    # load vrte_fs cmake library for ecucfg gen
    include(vrteb_fs_cli)

    file(GLOB arxml_files ${CFG_ARXML_PATH}/*.arxml)
    set(target_fs ${CFG_TARGET_FS})
    set(vrteb_dir "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${CFG_TARGET_FS}")

    # variables for machine config
    string(TOLOWER ${MACHINE_NAME} MACHINE_DIR)
    set(fc_machine_name "dltd")
    set(machine_fbs_bin "${vrteb_dir}/machine/${fc_machine_name}_flatcfg.fbs")
    set(dsl_machine "${CMAKE_SOURCE_DIR}/src/ecucfgdsl/LOG_MACHINE.ecucfgdsl")
    set(machine_json_bin "${vrteb_dir}/machine/${MACHINE_DIR}/${fc_machine_name}__${CFG_MACHINE_NAME}_flatcfg.json")

    vrteb_generate_ecucfg(
        GENERATE_CPP TRUE
        OUTDIR
            ${vrteb_dir}/machine
        ECUCFG_LIB
            ${CFG_TARGET_FS}_machine_vrte_fs
        ARXML
            ${arxml_files}
        DSL
            ${dsl_machine}
        ECUCFG_COMMAND
            "flatc"
        HEADER_SCHEMA
            ${machine_fbs_bin}
        BINARY_SCHEMA
            ${machine_fbs_bin}
        BINARY_JSON_DATA
            ${machine_json_bin}
        # Are fbs and json still needed?
        TOOL_CMD_OPTIONS -fbs -json
    )

    # variables for swcl config
    set(fc_name "log")
    set(fbs_bin "${vrteb_dir}/swcl/${fc_name}_flatcfg.fbs")
    set(dsl_swcl "${CMAKE_SOURCE_DIR}/src/ecucfgdsl/LOG_SWCL.ecucfgdsl")

    set(json_bin "")
    macro(ADD_JSON_BIN SWCL_NAME)
        string(TOLOWER ${SWCL_NAME} SWCL_DIR)
        list(APPEND json_bin "${vrteb_dir}/swcl/${SWCL_DIR}/${fc_name}_dltd__${SWCL_NAME}_flatcfg.json")
    endmacro()

    foreach (SWCL_NAME IN LISTS SWCL_LIST)
        ADD_JSON_BIN(${SWCL_NAME})
    endforeach()

    vrteb_generate_ecucfg(
        GENERATE_CPP TRUE
        OUTDIR
            ${vrteb_dir}/swcl
        ECUCFG_LIB
            ${CFG_TARGET_FS}_swcl_vrte_fs
        ARXML
            ${arxml_files}
        DSL
            ${dsl_swcl}
        ECUCFG_COMMAND
            "flatc"
        HEADER_SCHEMA
            ${fbs_bin}
        BINARY_SCHEMA
            ${fbs_bin}
        BINARY_JSON_DATA
            ${json_bin}
        # Are fbs and json still needed?
        TOOL_CMD_OPTIONS -fbs -json
    )

    target_link_libraries(${CFG_NAME} PUBLIC
        ${core-types_LIBRARIES}
        ${flatcfg-lib_LIBRARIES}
        ${CFG_TARGET_FS}_machine_vrte_fs
        ${CFG_TARGET_FS}_swcl_vrte_fs
        )

endfunction()
