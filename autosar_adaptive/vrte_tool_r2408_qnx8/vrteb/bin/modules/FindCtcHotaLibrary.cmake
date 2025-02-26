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

#####################################################################################################
#  Find package for ctc library generation for the  CTC++                                           #
#                                                                                                   #
# ------------------------------------------------------------------------------                    #
#                                                                                                   #
# This module generates the ctc hota library and links the generated library to the build directory #
#                                                                                                   #
# Note: This module should include to the CMake before creating the target to call the CTC++        #
#                                                                                                   #
# ------------------------------------------------------------------------------                    #
#                                                                                                   #
# Manually specify path setting CTCHOME                                                             #
#                                                                                                   #
# CTC_HOTA_TARGET_LINK: Used to link the ctchota library specific to target and variable needs to   #
#                       define before invoking of CtcHotaLibrary find module(Default: FALSE)        #
#####################################################################################################



#####################################################################################################
# Check for the CTC environmental variables before start the ctc instrumentation					#
#####################################################################################################
if((NOT DEFINED ENV{CTCHOME}) OR (NOT DEFINED ENV{CTC}))
   message(STATUS "'CTCHOME' or 'CTC' environment variable not set or unavialable.")
   message(STATUS "CTC instrumentation is disabled")
   return()
endif()


#####################################################################################################    
# CTC Hota Library Generation    																	#
#####################################################################################################

message(STATUS "CTC Hota library generation")
set(CTC_HOTA_FOLDER $ENV{CTCHOME}/hota)
file (TO_CMAKE_PATH "${CTC_HOTA_FOLDER}" CTC_HOTA_FOLDER_CMAKE)
file(GLOB CTC_HOTA_SRCS "${CTC_HOTA_FOLDER_CMAKE}/*.c" "${CTC_HOTA_FOLDER_CMAKE}/*.h")
add_library(ctchota SHARED "${CTC_HOTA_SRCS}")

# link the ctchota library if the CTC_HOTA_TARGET_LINK not defined or not set TRUE
if(NOT((DEFINED CTC_HOTA_TARGET_LINK) AND (${CTC_HOTA_TARGET_LINK})))
    link_libraries(ctchota)
endif()    