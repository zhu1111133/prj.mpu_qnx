#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# CT test target addition helper macro
macro(log_ct test_name)
    if (ADDRESS_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The address sanitizer is not available under QNX")
        else()
            target_compile_options(${test_name} PUBLIC -fsanitize=address -g -DSHA1DC_FORCE_ALIGNED_ACCESS) # -DSHA1DC_FORCE_ALIGNED_ACCESS is for libgit2 optimizations issue when address sanitizer is enable
            target_link_options(${test_name} PRIVATE -fsanitize=address -DSHA1DC_FORCE_ALIGNED_ACCESS)
        endif()
    else()
        target_compile_options(${test_name} PUBLIC -g)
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
            target_compile_options(${test_name} PUBLIC -fsanitize=leak -g)
            target_link_options(${test_name} PRIVATE -fsanitize=leak)
        endif()
    endif()

    if(UNDEFINED_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The undefined sanitizer is not available under QNX")
        else()
            target_compile_options(${test_name} PUBLIC -fsanitize=undefined -g)
            target_link_options(${test_name} PRIVATE -fsanitize=undefined)
        endif()
    endif()

    vrte_display_generating(${test_name} ${CMAKE_CURRENT_SOURCE_DIR})

    install(TARGETS ${test_name}
	        RUNTIME DESTINATION share/test/VRTE_CT/${PROJECT_NAME}
	        COMPONENT CT
    )

    # Add test as a dependency to the CT build target
    add_dependencies(build_CT ${test_name})
endmacro()

add_subdirectory(ConsoleEquivalence_CT)
add_subdirectory(core_fifo_CT)
add_subdirectory(core_flatcfg_CT)
add_subdirectory(DisableLogging_CT)
add_subdirectory(Flatcfg_CT)
add_subdirectory(Injection_CT)
add_subdirectory(RemoteSink_CT)
