#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(TSYNC_LIB_SRCS
        SynchronizedTimeBaseStatusImpl.cpp
        SynchronizedTimeBaseCommon.cpp
        SynchronizedTimeBaseConsumerImpl.cpp
        SynchronizedTimeBaseProviderImpl.cpp
        TsyncIdMappingsHandler.cpp
        tsync.cpp
    )

add_library(${LIB_NAME} SHARED ${TSYNC_LIB_SRCS})
target_compile_options(${LIB_NAME} PRIVATE ${COMPILER_FLAGS})

# The link_option below is needed due to https://github.com/conan-io/conan/issues/7192
# tsync-lib --> [private] tsync-utility-lib --> [private] libcore-types, libara-exec
# TODO: Remove the below directive, once the above issue in conan is resolved
target_link_options(${LIB_NAME} PUBLIC "-Wl,--unresolved-symbols=ignore-in-shared-libs")

target_include_directories(${LIB_NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
    PUBLIC
        ${TSYNC_PTP_LIB_INCLUDE_DIRS}
        ${core-types_INCLUDE_DIRS}
    )

target_link_libraries(${LIB_NAME}
    PUBLIC
        ${TSYNC_PTP_LIB_LIBRARIES}
    PRIVATE
        $<$<PLATFORM_ID:Linux>:rt>
        ${UTILITY_LIB_NAME}
        ${core-types_LIBRARIES}
    )

set_target_properties(${LIB_NAME}
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        CXX_STANDARD 14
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
