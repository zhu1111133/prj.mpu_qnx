#####################################################################################################
##                                                                                                 ##
##                                                                                                 ##
##   ETAS GmbH                                                                                     ##
##                                                                                                 ##
##                                                                                                 ##
##   Author     : ETAS-VOS/XPC Development Team                                                    ##
##   Department : ETAS-VOS/XPC-TL                                                                  ##
##   Version    : 1.0.0                                                                            ##
##   Date       : 02.2023                                                                          ##
##                                                                                                 ##
##                                                                                                 ##
##                        Copyright (c) 2023 ETAS GmbH. All rights reserved.                       ##
## The reproduction, distribution and utilization of this document as well as the communication    ##
## of its contents to others without explicit authorization is prohibited. Offenders will be held  ##
## liable for the payment of damages. All rights reserved in the event of the grant of a patent,   ##
## utility model or design.                                                                        ##
#####################################################################################################
#.rst:
# Findntoaarch64
# ----------------
#
#
# This code sets the following variables:
#
# ::
#
#   OBJCOPY_FOUND          - TRUE if ntoaarch is found
#   OBJCOPY_EXECUTABLE     - Path to the ntoaarch executable
#
#

include(FindPackageHandleStandardArgs)

set(l_OBJCOPY_INSTALL_DIR $ENV{QNX_HOST}/usr/bin)


if(RB_OBJCOPY_INSTALL_DIR) 
    set(l_OBJCOPY_INSTALL_DIR ${RB_OBJCOPY_INSTALL_DIR}) 
endif(RB_OBJCOPY_INSTALL_DIR)


if(CMAKE_HOST_WIN32)
    set(HOST_EXECUTABLE_SUFFIX ".exe")
endif(CMAKE_HOST_WIN32)

set(EXE_NAME ${CMAKE_OBJCOPY}${HOST_EXECUTABLE_SUFFIX})
set(EXE_DOC "path to the ${CMAKE_AR} OBJCOPY")
        
find_program(
    OBJCOPY_EXE
        NAMES
            ${EXE_NAME} 
        DOC
            ${EXE_DOC}
        PATHS 
            ${l_OBJCOPY_INSTALL_DIR}
        NO_DEFAULT_PATH
            )


if(NOT OBJCOPY_EXE)
    message(FATAL_ERROR "failed to find OBJCOPY")
endif(NOT OBJCOPY_EXE)

find_package_handle_standard_args(
    OBJCOPY
    REQUIRED_VARS
        OBJCOPY_EXE
)

mark_as_advanced(OBJCOPY_EXE)
