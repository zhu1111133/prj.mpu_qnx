# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================
set(TSYNC_LIB_SRCS
        SynchronizedTimeBaseStatusImpl.cpp
        SynchronizedTimeBaseCommon.cpp
        SynchronizedTimeBaseConsumerImpl.cpp
        SynchronizedTimeBaseProviderImpl.cpp
        TsyncAccessMediator.cpp
        tsync.cpp
    )

add_library(${LIB_NAME} SHARED ${TSYNC_LIB_SRCS})

target_include_directories(${LIB_NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
    PUBLIC
        ${core-types_INCLUDE_DIRS}
    )

target_link_libraries(${LIB_NAME}
    PUBLIC
        ${PTP_LIB_NAME}
        ${UTILITY_LIB_NAME}
    PRIVATE
        $<$<PLATFORM_ID:Linux>:rt>
    )

set_target_properties(${LIB_NAME}
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
    )

install(TARGETS ${LIB_NAME}
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        COMPONENT library
    )

install(DIRECTORY ${CMAKE_SOURCE_DIR}/include/ara
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        COMPONENT library
    )

# Add dependency to install_library, so it is built correctly
add_dependencies(build_library ${LIB_NAME})

if(WITH_TSYNC_ABI_CHECK)
    set(AC_INCLUDE_PATH "${CMAKE_SOURCE_DIR}/include")

    # using add_custom_target here since build artifacts are removed when add_custom_command
    # fails. This would prevent manually updating the ABI XML representation.
    add_custom_target(ABIcheck ALL
        COMMAND ${CMAKE_SOURCE_DIR}/tools/abi-check.sh $<TARGET_FILE:${LIB_NAME}> ${AC_INCLUDE_PATH} ${CMAKE_AR}
        DEPENDS ${LIB_NAME}
    )
endif()

############################################ UT WORKAROUND P2 ###############################################
# See CMakeLists.txt for Part 1

if(WITH_TSYNC_UT)
    add_custom_command(TARGET ${LIB_NAME} POST_BUILD COMMAND cp -v $<TARGET_FILE:${LIB_NAME}> ${UT_LIBPATH})
endif()
########################################### UT WORKAROUND ENDS ##############################################
