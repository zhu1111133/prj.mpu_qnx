#===========================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------------
# (c)[2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#===========================================================================================

if(WITH_TSYNC_LIB_TESTS)
    add_subdirectory(Lib_SynchronizedTimeBaseConsumer_BT)
    add_subdirectory(Lib_SynchronizedTimeBaseProvider_BT)
    add_subdirectory(TypeExistence_BT)
endif(WITH_TSYNC_LIB_TESTS)

if(WITH_TSYNC_DAEMON_TESTS)
    add_subdirectory(TsyncDaemonConfig_BT)
    add_subdirectory(Daemon_TimeoutMonitoring_BT)
endif(WITH_TSYNC_DAEMON_TESTS)

if(WITH_TSYNC_PTP_LIB_TESTS)
    add_subdirectory(tsync-ptp-lib_BT)
endif(WITH_TSYNC_PTP_LIB_TESTS)
