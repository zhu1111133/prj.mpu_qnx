#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================
#
# Connecting Applications to tsync-ptp-lib CMake config
#
# Exported variables are:
# TSYNC_PTP_LIB_VERSION         TSYNC_PTP_LIB Version
# PACKAGE_VERSION_COMPATIBLE    Information if package version is compatible
 
set (PACKAGE_VERSION "1.0.0")
 
# Check whether the requested PACKAGE_FIND_VERSION is compatible
if ("${PACKAGE_VERSION}" VERSION_LESS "${PACKAGE_FIND_VERSION}")
    set (PACKAGE_VERSION_COMPATIBLE FALSE)
else ()
    set (PACKAGE_VERSION_COMPATIBLE TRUE)
    if ("${PACKAGE_VERSION}" VERSION_EQUAL "${PACKAGE_FIND_VERSION}")
        set (PACKAGE_VERSION_EXACT TRUE)
    endif ()
endif ()
