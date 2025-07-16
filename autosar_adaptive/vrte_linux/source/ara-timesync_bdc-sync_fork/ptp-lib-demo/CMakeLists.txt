#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Package dependencies
find_package(tsync-ptp-lib REQUIRED)

set(PTP_DEMO_SRCS
    demo_main.cpp
)

set(PTP_DEMO_LIBS
    ${TSYNC_PTP_LIB_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    ${core-types_LIBRARIES}
    Threads::Threads
    ${LIB_NAME}
)

add_executable(${PTP_DEMO_NAME} ${PTP_DEMO_SRCS})
target_include_directories(${PTP_DEMO_NAME}
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        PUBLIC
        ${core-types_INCLUDE_DIRS}
    )

set_target_properties(${PTP_DEMO_NAME} PROPERTIES LINKER_LANGUAGE CXX CXX_STANDARD 14)
target_link_libraries(${PTP_DEMO_NAME} ${PTP_DEMO_LIBS})

install(TARGETS ${PTP_DEMO_NAME}
        RUNTIME DESTINATION ${PROJECT_NAME}/share/tests/demo
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        COMPONENT test
    )
