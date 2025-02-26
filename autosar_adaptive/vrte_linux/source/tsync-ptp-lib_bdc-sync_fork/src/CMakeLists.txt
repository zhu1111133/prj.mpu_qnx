#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(TSYNC_PTP_LIB_SRCS
        tsync_ptp_lib.cpp
        tsync_data_broker.cpp
        sys_calls.cpp
    )

add_library(${LIB_NAME} SHARED ${TSYNC_PTP_LIB_SRCS})

target_include_directories(${LIB_NAME}
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
    )

target_compile_options(${LIB_NAME} PRIVATE ${COMPILER_FLAGS})

set_target_properties(${LIB_NAME}
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        CXX_STANDARD 14
)

target_link_libraries(${LIB_NAME}
    PRIVATE
        $<$<PLATFORM_ID:Linux>:rt>
        Threads::Threads
    )

install(TARGETS ${LIB_NAME}
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        COMPONENT library
    )

install(TARGETS ${LIB_NAME}
        LIBRARY DESTINATION share/test/lib/${PROJECT_NAME}
        COMPONENT library
    )

# Add dependency to install_library, so it is built correctly
add_dependencies(build_library ${LIB_NAME})

########################################### UT WORKAROUND P2 ###############################################
# See CMakeLists.txt for Part 1
if(TSYNC_ENABLE_TESTS)
    add_custom_command(TARGET ${LIB_NAME} POST_BUILD COMMAND cp -v $<TARGET_FILE:${LIB_NAME}> ${UT_LIBPATH})
endif()
############################################ UT WORKAROUND ENDS ############################################
