#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# SCT test target addition helper macro
macro(log_sct test_name)
    vrte_display_generating(${test_name} ${CMAKE_CURRENT_SOURCE_DIR})

    install(TARGETS ${test_name}
	        RUNTIME DESTINATION share/test/VRTE_SCT/${PROJECT_NAME}
	        COMPONENT SCT
    )

    # Add test as a dependency to the SCT build target
    add_dependencies(build_SCT ${test_name})
endmacro()


add_subdirectory(ConsoleEquivalence_SCT)
add_subdirectory(core_fifo_SCT)
add_subdirectory(core_flatcfg_SCT)
add_subdirectory(DisableLogging_SCT)
add_subdirectory(flatcfg_SCT)
add_subdirectory(Injection_SCT)
add_subdirectory(RemoteSink_SCT)





