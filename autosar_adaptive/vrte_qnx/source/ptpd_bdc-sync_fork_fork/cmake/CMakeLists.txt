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

string(TIMESTAMP BUILD_DATE "%Y%m%d")

INCLUDE(CheckIncludeFiles)

# Configure header files
# ##### PCAP Configuration Starts ######
# Check if the header files are available and accordingly generate the config.h
CHECK_INCLUDE_FILES( pcap.h HAVE_PCAP_H)
CHECK_INCLUDE_FILES( pcap/pcap.h HAVE_PCAP_PCAP_H)

if ( HAVE_PCAP_H AND HAVE_PCAP_PCAP_H)
    option(PTPD_PCAP
    "PCAP support is enabled"
    ON)
else()
    option(PTPD_PCAP "PCAP support is disabled" OFF)
    message(WARNING  "Cannot build with PCAP support due to missing dependencies. Please note that the 'ethernet' transport mode needs PCAP to be enabled.")
endif()
# ###### PCAP Configuration ends######


# Based on the environment, QNX or Linux the config.h files were generated on the fly in the
# legacy autotools environment. However, in cmake we decided to have these configurations
# statically defined, individually for qnx and linux.
# Therefore,
# - the individual config.h is generated from autotools for qnx and linux
# - Convert it to cmake config template - (input files)
if (CMAKE_SYSTEM_NAME STREQUAL "QNX" )
    configure_file(config_qnx.h.in ${CMAKE_BINARY_DIR}/config.h)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    configure_file(config_linux.h.in ${CMAKE_BINARY_DIR}/config.h)
endif()

