#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(libloghook
    SHARED
    ${PROJECT_SOURCE_DIR}/tests/common/loghook.cpp
    ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
)

target_link_libraries(libloghook PRIVATE ${CMAKE_DL_LIBS})
target_include_directories(libloghook
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
        ${PROJECT_SOURCE_DIR}/include/
        ${CORE_TYPES_INCLUDE_DIRS}
)
install(TARGETS libloghook
        LIBRARY DESTINATION share/test/VRTE_BT/${PROJECT_NAME}/lib
        COMPONENT BT
    )

function(build_test NAME CONFIG_PATH ADD_TRACER)
    add_executable(${NAME} ${NAME}.cpp)

    target_include_directories(${NAME}
        PRIVATE
            ${log-dlt-lib_INCLUDE_DIRS}
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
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

build_test(FileLoggingAllWithCtx_BT configAllWithCtx TRUE)
build_test(FileLoggingAllNoCtx_BT configAllNoCtx TRUE)
build_test(FileLoggingConsoleFileWithCtx_BT configConsoleFileWithCtx TRUE)
build_test(FileLoggingConsoleFileNoCtx_BT configConsoleFileNoCtx TRUE)
build_test(FileLoggingRemoteFileWithCtx_BT configRemoteFileWithCtx TRUE)
build_test(FileLoggingRemoteFileNoCtx_BT configRemoteFileNoCtx TRUE)
build_test(FileLoggingFileOnlyWithCtx_BT configFileOnlyWithCtx TRUE)
build_test(FileLoggingFileOnlyNoCtx_BT configFileOnlyNoCtx TRUE)
build_test(FileLoggingAllWithDiffLogLevels_BT configAllWithDiffLogLevels TRUE)
