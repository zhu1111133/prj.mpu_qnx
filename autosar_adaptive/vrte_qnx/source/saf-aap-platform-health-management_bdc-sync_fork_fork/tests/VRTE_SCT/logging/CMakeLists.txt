#===================================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------------
# Copyright (c) 2022 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#===================================================================================

set (NAME_SCT Logging_SCT)

phm_sct(NAME ${NAME_SCT}
    SRC_FILES 
        ${NAME_SCT}.cpp
    LINKS
        vrte::log-framework-if
        logging
)


include(vrteb_fs_cli)

set(ct_logging_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_SCT/Logging)
set(ct_logging_arxml_dir ${CMAKE_SOURCE_DIR}/tests/VRTE_SCT/logging/model_${ARA_VERSION})

find_package(log-cfg-adaptor CONFIG REQUIRED)

set (NAME ${NAME_SCT})
file(GLOB ARXML_FILES ${ct_logging_arxml_dir}/*.arxml)
set(SWCL_NAME "Logging_SCT_SWCL")
string(TOLOWER ${SWCL_NAME} SWCL_NAME_LOWER)
set(FC_NAME "log")
set(FLATCFG_DIR "${ct_logging_gen_dir}/flatc")
string(TOLOWER ${NAME} NAME_LOWER)
set(FBS_BIN "${ct_logging_gen_dir}/${FC_NAME}_flatcfg.fbs")
set(PROCESS_JSON "${ct_logging_gen_dir}/${SWCL_NAME_LOWER}/log_${NAME_LOWER}_process__${SWCL_NAME}_flatcfg.json")

vrteb_generate_ecucfg(
    GENERATE_CPP TRUE
    OUTDIR
        ${ct_logging_gen_dir}
    ECUCFG_LIB
        ${NAME}_config
    ARXML
        ${ARXML_FILES}
    ECUCFG_COMMAND
        "flatc"
    TOOL_CMD_OPTIONS 
        -fbs -json
    DSL 
        ${LOG_CFG_ADAPTOR_SWCL_DSL}
    HEADER_SCHEMA
        ${FBS_BIN}
    BINARY_SCHEMA
        ${FBS_BIN}
    BINARY_JSON_DATA
        ${PROCESS_JSON}
)

add_dependencies(${NAME} ${NAME}_config)
set(PROCESS_CFG_FILE "${FLATCFG_DIR}/logging_sct_swcl/log_${NAME_LOWER}_process__${SWCL_NAME}_flatcfg.bin")
set(DLT_CFG_FILE "${FLATCFG_DIR}/log__${SWCL_NAME}_flatcfg.bin")


install(FILES ${PROCESS_CFG_FILE}
    DESTINATION "tests/phm/component/etc/ecu-cfg/logging"
    COMPONENT package_test_ct
    OPTIONAL
)
