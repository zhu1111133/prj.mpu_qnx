#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

if(WITH_TSYNC_LIB)
   add_subdirectory(Lib_SynchronizedTimeBaseConsumer_BT)
   add_subdirectory(Lib_SynchronizedTimeBaseProvider_BT)
   add_subdirectory(TypeExistence_BT)
   add_subdirectory(TsyncDaemonConfig_BT)
endif()
