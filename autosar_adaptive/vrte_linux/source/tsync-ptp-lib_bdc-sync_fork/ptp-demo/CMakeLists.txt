#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================


set(TSYNC_LIB_DEMO_SRCS
    demo_main.cpp
)

string(COMPARE EQUAL "${CMAKE_SYSTEM_NAME}" "Linux" IS_LINUX)

if(IS_LINUX)
    set(TSYNC_DEMO_LIBS
        ${LIB_NAME}
        pthread
    )
else()
    set(TSYNC_DEMO_LIBS
        ${LIB_NAME}
    )
endif()

add_executable(${PTP_DEMO_NAME} ${TSYNC_LIB_DEMO_SRCS})
target_include_directories(${PTP_DEMO_NAME}
            PRIVATE
            ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(${PTP_DEMO_NAME} PROPERTIES LINKER_LANGUAGE CXX CXX_STANDARD 14)
target_link_libraries(${PTP_DEMO_NAME}
                        PRIVATE
                        $<$<PLATFORM_ID:Linux>:rt>
                        ${TSYNC_DEMO_LIBS}
)

install(TARGETS ${PTP_DEMO_NAME}
        RUNTIME DESTINATION ${PROJECT_NAME}/share/tests/${PROJECT_NAME}
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        COMPONENT base
)
