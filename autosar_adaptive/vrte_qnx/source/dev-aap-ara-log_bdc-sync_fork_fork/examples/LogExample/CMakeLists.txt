#========================================================================================
# C O P Y R I G H T
#----------------------------------------------------------------------------------------
# [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#========================================================================================

set(NAME LogExample)
find_package(log-cfg-adaptor REQUIRED) # Contains the LOG DSL files, to build flatbuffers cfg bin file below

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME} PRIVATE
                           ${core-types_INCLUDE_DIRS}
)

target_link_libraries(${NAME}
    PRIVATE
        ${CMAKE_THREAD_LIBS_INIT}
        rb-aralog-if
)

set(EXAMPLE_INSTALL_DIR "share/test/example/${NAME}")

install(TARGETS ${NAME}
        DESTINATION "${EXAMPLE_INSTALL_DIR}/deploy"
)

# load vrte_fs cmake library for ecucfg gen
include(vrteb_fs_cli)

set(CFG_ARXML_PATH ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION})
file(GLOB ARXML_FILES ${CFG_ARXML_PATH}/*.arxml)
set(VRTEB_DIR "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${NAME}")


string(TOLOWER ${NAME} NAME_LOWER)

set(FC_NAME "log")
set(FBS_BIN "${VRTEB_DIR}/${FC_NAME}_flatcfg.fbs")
set(DSL_SWCL "${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_SWCL.ecucfgdsl")
set(SWCL "swcl")
set(PROCESS_NAME "logtoconsoleexample")
set(DLT_JSON "${VRTEB_DIR}/${SWCL}/${FC_NAME}_dltd__${SWCL}_flatcfg.json")
set(PROCESS_JSON "${VRTEB_DIR}/${SWCL}/log_${PROCESS_NAME}__${SWCL}_flatcfg.json")

vrteb_generate_ecucfg(
        GENERATE_CPP TRUE
        OUTDIR
            ${VRTEB_DIR}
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

set(PROCESS_CFG_FILE "${VRTEB_DIR}/flatc/log_${PROCESS_NAME}__${SWCL}_flatcfg.bin")
install(FILES ${PROCESS_CFG_FILE}
        DESTINATION "${EXAMPLE_INSTALL_DIR}/deploy"
)
