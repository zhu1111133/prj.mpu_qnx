#========================================================================================================
# C O P Y R I G H T
#--------------------------------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and  ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#========================================================================================================

# BT test target addition helper function
function(log_bt test_name)

    # add heap tracer to BT target
    target_include_directories(${test_name} PRIVATE "${CMAKE_SOURCE_DIR}/tools/heap_trace")
    target_link_libraries(${test_name} PRIVATE ${HEAP_TRACE_CTRL_TARGET})

    # Enable sanitizers
    if (ADDRESS_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The address sanitizer is not available under QNX")
        else()
            target_compile_options(${test_name} PUBLIC -fsanitize=address -g -DSHA1DC_FORCE_ALIGNED_ACCESS) # -DSHA1DC_FORCE_ALIGNED_ACCESS is for libgit2 optimizations issue when address sanitizer is enable
            target_link_options(${test_name} PRIVATE -fsanitize=address -DSHA1DC_FORCE_ALIGNED_ACCESS)
        endif()
    endif()

    if(THREAD_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The thread sanitizer is not available under QNX")
        else()
            target_compile_options(${test_name} PUBLIC -fsanitize=thread -g)
            target_link_options(${test_name} PRIVATE -fsanitize=thread)
        endif()
    endif()

    if(LEAK_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The leak sanitizer is not available under QNX")
        else()
            target_compile_options(${test_name} PUBLIC -fsanitize=leak)
            target_link_options(${test_name} PRIVATE -fsanitize=leak)
        endif()
    endif()

    if(UNDEFINED_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The undefined sanitizer is not available under QNX")
        else()
            target_compile_options(${test_name} PUBLIC -fsanitize=undefined)
            target_link_options(${test_name} PRIVATE -fsanitize=undefined)
        endif()
    endif()

    install(TARGETS ${test_name}
                RUNTIME DESTINATION share/test/VRTE_BT/${PROJECT_NAME}
                COMPONENT BT
    )

    add_dependencies(build_BT ${test_name})
endfunction()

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
add_subdirectory(NoCTXCfg_BT)
add_subdirectory(ProcessTermination_BT)
add_subdirectory(Public_Interface_BT)
add_subdirectory(RemoteSink_BT)
add_subdirectory(RemoteSinkCustomIPC_BT)
add_subdirectory(ReadConfigWithCreateLogger_BT)
add_subdirectory(StringTypes_BT)
add_subdirectory(Sync_BT)
add_subdirectory(SystemLogger_BT)
