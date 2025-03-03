#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# To avoid logger being included into unit test build, for logger unit testing add definition in utest cmake of logger
remove_definitions(-DENABLE_LOGGER)

# Specifying directory to manually executed xml test results
set(UT_RESULT_DIR "${CMAKE_SOURCE_DIR}/data/${ARA_VERSION}")

if (DO_COVERAGE)
    message(STATUS "Coverage instrumentation is enabled. [DO_COVERAGE: ${DO_COVERAGE}]")
    find_package(Coverage REQUIRED)
else()
    message(STATUS "Coverage instrumentation is disabled. [DO_COVERAGE: ${DO_COVERAGE}]")
endif()

add_subdirectory(consumerthread_UT)
add_subdirectory(fifo_error_domain_UT)
add_subdirectory(fifo_transport_UT)
add_subdirectory(initcallbacks_UT)
add_subdirectory(internal_log_UT)
add_subdirectory(log_channel_config_flatcfg_UT)
add_subdirectory(log_channel_UT)
add_subdirectory(log_config_default_UT)
add_subdirectory(log_config_flatcfg_UT)
add_subdirectory(log_factory_UT)
add_subdirectory(logchannel_config_default_UT)
add_subdirectory(logger_UT)
add_subdirectory(logging_UT)
add_subdirectory(loglevel_change_handler_UT)
add_subdirectory(logmanager_UT)
add_subdirectory(logmanagerbase_Ext_UT)
add_subdirectory(logmanagerbase_UT)
add_subdirectory(logmessage_UT)
add_subdirectory(logmessagedata_UT)
add_subdirectory(logmocks_UT)
add_subdirectory(logsemaphore_UT)
add_subdirectory(logstate_change_handler_UT)
add_subdirectory(logstream_UT)
add_subdirectory(logstreamimpl_UT)
add_subdirectory(message_dispatcher_UT)
add_subdirectory(receiver_thread_UT)
add_subdirectory(remotesink_UT)
add_subdirectory(ringbuffer_Ext_UT)
add_subdirectory(ringbuffer_UT)
add_subdirectory(streamsink_UT)
add_subdirectory(sync_UT)
add_subdirectory(system_calls_UT)
add_subdirectory(utility_UT)
add_subdirectory(versioninfo_UT)

if (DO_COVERAGE)
    install(FILES ../../_build/ALL.sym DESTINATION tests/unit/coverage OPTIONAL)
endif()
