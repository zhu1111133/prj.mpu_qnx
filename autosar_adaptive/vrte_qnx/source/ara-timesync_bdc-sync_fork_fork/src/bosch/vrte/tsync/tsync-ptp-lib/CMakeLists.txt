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

add_custom_target(build_ptp_library)
add_custom_target(install_ptp_library
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=ptp-library
        COMMENT "Install PTP Library"
        DEPENDS build_ptp_library
    )

set(TSYNC_PTP_LIB_SRCS
        tsync_config.cpp
        tsync_data_broker.cpp
        tsync_ptp_lib.cpp
    )

add_library(${PTP_LIB_NAME} SHARED ${TSYNC_PTP_LIB_SRCS})

target_include_directories(${PTP_LIB_NAME} BEFORE
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/src/ara/tsync
    )

set_target_properties(${PTP_LIB_NAME}
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
)

target_link_libraries(${PTP_LIB_NAME}
    PRIVATE
        $<$<PLATFORM_ID:Linux>:rt>
        Threads::Threads
    PUBLIC
        ${UTILITY_LIB_NAME}
    )

 install(TARGETS ${PTP_LIB_NAME}
         LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
         COMPONENT ptp-library
    )

 install(TARGETS ${PTP_LIB_NAME}
         LIBRARY DESTINATION share/test/lib/${PROJECT_NAME}
         COMPONENT ptp-library
    )

 install(DIRECTORY
            ${CMAKE_SOURCE_DIR}/include/bosch/vrte/tsync/tsync-ptp-lib
         DESTINATION
            ${CMAKE_INSTALL_INCLUDEDIR}/bosch/vrte/tsync
         COMPONENT ptp-library
         PATTERN "include/bosch/vrte/tsync/tsync-ptp-lib/internal" EXCLUDE
    )

# Add dependency to install_library, so it is built correctly
add_dependencies(build_ptp_library ${PTP_LIB_NAME})
