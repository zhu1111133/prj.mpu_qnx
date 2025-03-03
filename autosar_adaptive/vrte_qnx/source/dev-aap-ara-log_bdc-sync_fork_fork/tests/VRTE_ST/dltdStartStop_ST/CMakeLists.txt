#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(CFG_NAME DltdStartStop_ST)
set(CFG_ARXML_PATH ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION})
set(CFG_SWCL_NAME swcl)
set(CFG_MACHINE_NAME ${CFG_NAME}_M)


include(vrteb_fs_cli)

file(GLOB ARXML_FILES ${CFG_ARXML_PATH}/*.arxml)
set(VRTEB_DIR "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${CFG_NAME}")
# variables for swcl config
set(FC_NAME "log")
set(FBS_BIN "${VRTEB_DIR}/swcl/${FC_NAME}_flatcfg.fbs")
set(DSL_SWCL "${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_SWCL.ecucfgdsl")
string(TOLOWER ${CFG_NAME} NAME_LOWER)
string(TOLOWER ${CFG_SWCL_NAME} SWCL_DIR)
set(DLT_JSON "${VRTEB_DIR}/swcl/${SWCL_DIR}/${FC_NAME}_dltd__${CFG_SWCL_NAME}_flatcfg.json")
set(PROCESS_JSON "${VRTEB_DIR}/swcl/${SWCL_DIR}/log_${NAME_LOWER}__${CFG_SWCL_NAME}_flatcfg.json")
vrteb_generate_ecucfg(
    GENERATE_CPP TRUE
    OUTDIR
        ${VRTEB_DIR}/swcl
    ECUCFG_LIB
        ${CFG_NAME}_swcl_config
    ARXML
        ${ARXML_FILES}
    DSL
        ${DSL_SWCL}
    ECUCFG_COMMAND
        "flatbuffers"
    HEADER_SCHEMA
        ${FBS_BIN}
    BINARY_SCHEMA
        ${FBS_BIN}
    BINARY_JSON_DATA
        ${DLT_JSON}
        ${PROCESS_JSON}
)
set(PROCESS_CFG_FILE "${VRTEB_DIR}/swcl/flatc/log_${NAME_LOWER}__${CFG_SWCL_NAME}_flatcfg.bin")
install(FILES ${PROCESS_CFG_FILE}
    DESTINATION tests/etc/${CFG_NAME}/process
)

string(TOLOWER ${CFG_MACHINE_NAME} MACHINE_DIR)
set(FC_MACHINE_NAME "dltd")
set(MACHINE_FBS_BIN "${VRTEB_DIR}/machine/${FC_MACHINE_NAME}_flatcfg.fbs")
set(DSL_MACHINE "${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_MACHINE.ecucfgdsl")
set(MACHINE_JSON_BIN "${VRTEB_DIR}/machine/${MACHINE_DIR}/${FC_MACHINE_NAME}__${CFG_MACHINE_NAME}_flatcfg.json")
vrteb_generate_ecucfg(
    GENERATE_CPP TRUE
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
set(DLT_MACHINE_CFG_FILE "${VRTEB_DIR}/machine/flatc/${FC_MACHINE_NAME}__${CFG_MACHINE_NAME}_flatcfg.bin")
set(DLT_CFG_FILE "${VRTEB_DIR}/swcl/flatc/${FC_NAME}_dltd__${CFG_SWCL_NAME}_flatcfg.bin")
install(
    FILES
        ${DLT_MACHINE_CFG_FILE}
        ${DLT_CFG_FILE}
    DESTINATION tests/etc/${CFG_NAME}/dltd
)