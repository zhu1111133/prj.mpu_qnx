#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# BT test target addition helper macro
macro(log_bt test_name)
    install(TARGETS ${test_name}
            RUNTIME DESTINATION share/test/VRTE_BT/${PROJECT_NAME}
            COMPONENT BT
    )

    add_dependencies(build_BT ${test_name})
endmacro()


add_subdirectory(ArgumentWrapperType_BT)
add_subdirectory(Concurrency_BT)
add_subdirectory(Conversion_BT)
add_subdirectory(CreateLogger_BT)
add_subdirectory(CustomTypes_BT)
add_subdirectory(FileLogging_BT)
add_subdirectory(FileLoggingSync_BT)
add_subdirectory(Flush_BT)
add_subdirectory(IPCPerformance_BT)
add_subdirectory(Injection_BT)
add_subdirectory(InjectionMulSinkDiffLvl_BT)
add_subdirectory(LibQueueSize_BT)
add_subdirectory(LoggingWithDefaultConfig_BT)
add_subdirectory(LoggingWithMultipleSinks_BT)
add_subdirectory(LogState_BT)
add_subdirectory(Logger_BT)
add_subdirectory(LogStream_BT)
add_subdirectory(Public_Interface_BT)
add_subdirectory(RemoteSink_BT)
add_subdirectory(RemoteSinkCustomIPC_BT)
add_subdirectory(ReadConfigWithCreateLogger_BT)
add_subdirectory(StringTypes_BT)
add_subdirectory(Sync_BT)
