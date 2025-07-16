#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

add_library(loghook
    SHARED
    ${PROJECT_SOURCE_DIR}/tests/common/loghook.cpp
    ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
)

target_link_libraries(loghook PRIVATE ${CMAKE_DL_LIBS})
target_include_directories(loghook
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
        ${PROJECT_SOURCE_DIR}/include/
    PUBLIC
        ${CORE_TYPES_INCLUDE_DIRS}
)
install(TARGETS loghook
        LIBRARY DESTINATION share/test/VRTE_BT/${PROJECT_NAME}/lib
        COMPONENT BT
    )

function(build_test NAME CONFIG_PATH)
    add_executable(${NAME} ${NAME}.cpp)

    target_include_directories(${NAME}
        PRIVATE
            ${log-dlt-lib_INCLUDE_DIRS}
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
        PUBLIC
            ${CORE_TYPES_INCLUDE_DIRS}
    )

    target_link_libraries(${NAME} PRIVATE
                          rb-aralog-if
    )

    log_bt(${NAME})

    cfgs_generator(
        NAME
            ${NAME}
        ARXML_PATH
            ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${CONFIG_PATH}/${ARA_VERSION}
        SWCL_NAME
            swcl
        MACHINE_NAME
            ${NAME}_M
    )
endfunction()

build_test(FileLoggingSyncOnMsg_BT configSyncOnMsg)
build_test(FileLoggingSyncOnDaemonExit_BT configSyncOnDaemonExit)
build_test(FileLoggingSyncOnFileSize configSyncOnFileSize)
build_test(FileLoggingSyncOnSpecificSize_BT configSyncOnSpecificSize)
build_test(FileLoggingDiscardOld_BT configDiscardOld)
build_test(FileLoggingDiscardNew_BT configDiscardNew)
