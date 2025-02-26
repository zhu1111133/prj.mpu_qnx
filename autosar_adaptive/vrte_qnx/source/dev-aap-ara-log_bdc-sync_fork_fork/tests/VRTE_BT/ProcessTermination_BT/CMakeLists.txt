#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=====================================================================================

set(NAME ProcessTermination_BT)
set(APID "PTBT")
set(LOG_FILE_DIR_NAME "DLC_logTraceFilePath")

add_executable(${NAME} ${NAME}.cpp)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${NAME}_M
)
