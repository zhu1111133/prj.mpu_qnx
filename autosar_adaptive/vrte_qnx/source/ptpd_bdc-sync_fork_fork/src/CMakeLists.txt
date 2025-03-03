#==============================================================================================
# C O P Y R I G H T
#----------------------------------------------------------------------------------------------
# (c) 2024 ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of
# its contents to others without express authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
#==============================================================================================

set(DAEMON_NAME rb-aptpd2)

# Set the sources
set(${DAEMON_NAME}_SRCS
        arith.c
        bmc.c
        constants.h
        ptp_primitives.h
        ptp_datatypes.h
        datatypes.h
        dep/constants_dep.h
        dep/datatypes_dep.h
        dep/ipv4_acl.h
        dep/ipv4_acl.c
        dep/msg.c
        dep/net.c
        dep/ptpd_dep.h
        dep/eventtimer.h
        dep/eventtimer.c
        ptp_timers.h
        ptp_timers.c
        dep/servo.c
        dep/iniparser/dictionary.h
        dep/iniparser/iniparser.h
        dep/iniparser/dictionary.c
        dep/iniparser/iniparser.c
        dep/configdefaults.h
        dep/configdefaults.c
        dep/daemonconfig.h
        dep/daemonconfig.c
        dep/startup.c
        dep/sys.c
        display.c
        management.c
        signaling.c
        protocol.c
        dep/ntpengine/ntp_isc_md5.c
        dep/ntpengine/ntp_isc_md5.h
        dep/ntpengine/ntpdcontrol.c
        dep/ntpengine/ntpdcontrol.h
        timingdomain.h
        timingdomain.c
        dep/alarms.h
        dep/alarms.c
        ptpd.c
        ptpd.h
        bosch/src/rb_ptp_consumer.c
        bosch/src/rb_ptp_provider.c
        bosch/src/rb_ptp_common.c
        bosch/src/rb_ptp_arith.c
        bosch/src/rb_ptp_subtlv.c
        # Configurable sources : -DPTPD_PTIMERS -DPTPD_STATISTICS
        dep/eventtimer_posix.c
        dep/statistics.h
        dep/statistics.c
        dep/outlierfilter.h
        dep/outlierfilter.c)

# In CONFIG mode, CMake searches for a file called
# <lowercasePackageName>-config.cmake or <PackageName>Config.cmake.
# It would then populate tsync-ptp-lib_LIBRARIES if the library is found.
find_package(tsync-ptp-lib CONFIG REQUIRED)
find_package(vrte_crc_lib CONFIG REQUIRED)

# Compile time definitions
add_definitions(-DHAVE_CONFIG_H -DDATADIR="/share" -DPTPD_EXPERIMENTAL -DPTPD_STATISTICS  -DPTPD_PTIMERS -DPTPD_UNICAST_MAX=128)

# Add executable
add_executable(${DAEMON_NAME} ${${DAEMON_NAME}_SRCS})

# Include directory for config.h
target_include_directories(${DAEMON_NAME}
                           PUBLIC
                           ${CMAKE_BINARY_DIR}
                           ${CMAKE_CURRENT_SOURCE_DIR}/bosch
                           ${CMAKE_CURRENT_SOURCE_DIR}/dep)

# Add the libraries for the configurable modules
if (PTPD_PCAP)
    set(PCAP_LIBS -lpcap)
endif()

# Include the libraries
if (CMAKE_SYSTEM_NAME STREQUAL "QNX")
    set(${DAEMON_NAME}_LIBS
        ${VRTE_CRC_LIB_LIBRARIES}
        ${tsync-ptp-lib_LIBRARIES}
        -lsocket
        -lm
        ${PCAP_LIBS}
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(${DAEMON_NAME}_LIBS
        ${VRTE_CRC_LIB_LIBRARIES}
        ${tsync-ptp-lib_LIBRARIES}
        -lrt
        -lm
        ${PCAP_LIBS}
    )
endif()

target_link_libraries(${DAEMON_NAME} ${${DAEMON_NAME}_LIBS})

# Install the target
install(TARGETS ${DAEMON_NAME} DESTINATION bin)
