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

cmake_minimum_required(VERSION 3.4)

# Accomodate - AC_PROG_CC
project(tsync-ptp-daemon
        LANGUAGES CXX C
        )

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(PREFIX "${PROJECT_NAME}")
set(CMAKE_INCLUDE_CURRENT_DIR ON)


# Global includes
include(GNUInstallDirs)

# Populate the configuration file and add the sources
add_subdirectory(cmake)
add_subdirectory(src)
