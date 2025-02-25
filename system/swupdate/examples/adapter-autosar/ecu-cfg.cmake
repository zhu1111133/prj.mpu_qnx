# ----------------------------------------------------------------------------------
# 以下函数用于生成ecu-cfg
message(STATUS "#########################################################################")
message(STATUS  "#     ecu-cfg.cmake ")
message(STATUS "#########################################################################")
file(GLOB_RECURSE PRP_ARXML #"${WAVE3_SDK}/prpClass1_SWCluster.arxml"
        "${PROJ_ROOT}/examples/adapter-autosar/ecu_cfg_only4test/*.arxml"
        "${PROJ_ROOT}/examples/adapter-autosar/*.arxml"
        )

set(arxml ${PRP_ARXML})

message(STATUS "-----------------------------------------------------------")
message(STATUS "--- Create ecucfg ${CMAKE_CURRENT_LIST_DIR}---")
message(STATUS "-----------------------------------------------------------")
find_program(VRTE_FS
        vrte_fs
        HINTS ${CMAKE_SOURCE_DIR}/_tools/vrte_fs_processor_cli
        $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}
        $ENV{TB_VRTE_FS_PROCESSOR_CLI_HOME}
        )
if(DEFINED ${VRTE_FS-NOTFOUND})
    message(FATAL_ERROR "VRTE_FS processor not found!!!")
else(DEFINED ${VRTE_FS-NOTFOUND})
    message(STATUS "VRTE_FS processor found: ${VRTE_FS}")
endif(DEFINED ${VRTE_FS-NOTFOUND})

execute_process(
        COMMAND ${VRTE_FS}
        -b ${CMAKE_CURRENT_LIST_DIR}
        -fp **.arxml
        ecucfg
        -o ${EXECUTABLE_OUTPUT_PATH}/ar21-11/
)



