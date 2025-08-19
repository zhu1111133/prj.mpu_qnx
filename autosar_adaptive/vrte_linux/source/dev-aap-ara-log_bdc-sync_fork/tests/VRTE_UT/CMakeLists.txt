#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# To avoid logger being included into unit test build, for logger unit testing add definition in utest cmake of logger
remove_definitions(-DENABLE_LOGGER)

# Specifying directory to manually executed xml test results
set(UT_RESULT_DIR "${CMAKE_SOURCE_DIR}/data/${ARA_VERSION}")

if (DO_COVERAGE)
    message(STATUS "Coverage instrumentation is enabled. [DO_COVERAGE: ${DO_COVERAGE}]")
    find_package(CtcHotaLibrary REQUIRED)
else()
    message(STATUS "Coverage instrumentation is disabled. [DO_COVERAGE: ${DO_COVERAGE}]")
endif()

add_subdirectory(consumerthread_UT)
add_subdirectory(fifo_error_domain_UT)
add_subdirectory(fifo_transport_UT)
add_subdirectory(log_channel_config_flatcfg_UT)
add_subdirectory(log_channel_UT)
add_subdirectory(log_config_default_UT)
add_subdirectory(log_config_flatcfg_UT)
add_subdirectory(logchannel_config_default_UT)
add_subdirectory(logger_UT)
add_subdirectory(loglevel_change_handler_UT)
add_subdirectory(logmanager_UT)
add_subdirectory(logmessage_UT)
add_subdirectory(logmessagedata_UT)
add_subdirectory(logmocks_UT)
add_subdirectory(logsemaphore_UT)
add_subdirectory(logstate_change_handler_UT)
add_subdirectory(logstreamimpl_UT)
add_subdirectory(logstream_UT)
add_subdirectory(message_dispatcher_UT)
add_subdirectory(receiver_thread_UT)
add_subdirectory(remotesink_UT)
add_subdirectory(ringbuffer_UT)
add_subdirectory(streamsink_UT)
add_subdirectory(logmanagerbase_UT)

if (DO_COVERAGE)
    get_target_property(CTC_TARGETS ut-coverage INTERFACE_INCLUDE_DIRECTORIES)

    if(NOT CTC_TARGETS)
        message(FATAL "CTC_TARGETS is empty")
    endif()
    message(STATUS "CTC_TARGETS: ${CTC_TARGETS}")

    # Instrument the UT executables to get codecoverage metrics
    include(vrteb_instrument_ctc)
    vrteb_instrument_ctc(
        TARGETS ${CTC_TARGETS}
        SYM "_allInOne"
        VERBOSE False
        )

    if(TARGET ctchota)
        install(TARGETS ctchota
                DESTINATION tests/UT_lib
                OPTIONAL
        )
    endif()

    install(FILES ../../_build/ALL.sym DESTINATION tests/unit/coverage OPTIONAL)
endif()

if(COV_CHECK)
    # Collect source-files of all binaries generated
    get_target_property(CORE_SRCS rb-aralog-core SOURCES)
    get_target_property(IFACE_SRCS rb-aralog-if SOURCES)
    set(LOG_BIN_SRCS ${CORE_SRCS} ${IFACE_SRCS})

    # Coverage check, if all used files also covered by UTs
    log_ut_check_tested_sources(
        USED_SOURCES
            ${LOG_BIN_SRCS}
        ABORT
    )
else()
    message(STATUS "Checking for presence of UTs for all files was skipped!")
endif()

set(fbs_dir "${PROJECT_SOURCE_DIR}/model")
install(FILES
     ${fbs_dir}/log_flatcfg.fbs
     DESTINATION tests/etc/fbs
)
