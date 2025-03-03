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
#                                                                                                   #
# This modules is designed to have stripping debug information                                      #
#                                                                                                   #
#                                                                                                   #
# Reference for Design Doc: Stripping function                                                      #
# https://cdgsvn.apps.intranet.bosch.com:4080/esmrepo/work/02_Topics/280_VRTE_SWB/10_Working_Products/060_Specification/AD_SPEC/VRTEB_AD_Spec.docx #
#                                                                                                   #
#                                                                                                   #
#####################################################################################################
include(CMakeParseArguments)
find_package(objcopy) 
##################################################################################################
# This function define everything needed strip debug information.
# You have to call it with the right arguments and then strip debug can be achieved. The function
# adds an install rule for the stripped target and the seperated debug information.
###########################
# Functions
# ------------
# vrteb_strip_debug()
#
# Parameters
# ------------
# Mandatory:
#   TARGET_NAME                 : Name of the target for which stripping is supposed to be achieved.
#
# Optional:
#   INSTALL_DEBUG_SYMBOLS_DIR   : The install path for the targets with debug symbols to be placed,
#                                 e.g. opt/debug. Default: stripDebug/debugSymbols
#   INSTALL_STRIPPED_DIR        : The install path for the targets stripped of debug symbols to be 
#                                 palced, e.g. opt/stripped. Default: stripDebug/release
#   DEBUG_SYMBOLS_POSTFIX       : The postfix to append at the name of the targets with debug 
#                                 symbols. For none specify "". Default: _debug
#   STRIPPED_POSTFIX            : The postfix to append at the name of the stripped targets. 
#                                 Default: ""
#   BUILD_DEBUG_SYMBOLS_DIR     : The build dir for the targets with debug symbols to use.
#                                 Default: stripDebug/debugSymbols
#   BUILD_STRIPPED_DIR          : The build dir for the targets stripped of debug symbols to use
#                                 Default: stripDebug/release
#
# Return value
# ------------
# ${f_TARGET_NAME}${DEBUG_SYMBOLS_POSTFIX} :     Generated Debug Only file.
# ${f_TARGET_NAME}                         :     Generated Stripped target file.
##################################################################################################
function(vrteb_strip_debug)

  set(l_Options REQUIRED )
  set(l_OneValueArgs TARGET_NAME INSTALL_DEBUG_SYMBOLS_DIR INSTALL_STRIPPED_DIR DEBUG_SYMBOLS_POSTFIX 
        BUILD_DEBUG_SYMBOLS_DIR BUILD_STRIPPED_DIR STRIPPED_POSTFIX)
  set(l_MultiValueArgs)
  cmake_parse_arguments(f "${l_Options}" "${l_OneValueArgs}" "${l_MultiValueArgs}" ${ARGN})

  # Params and Default paths
  if("${f_INSTALL_DEBUG_SYMBOLS_DIR}" STREQUAL "")
    set(I_INSTALL_DEBUG_SYMBOLS_DIR "stripDebug/debugSymbols")
  else()
    set(I_INSTALL_DEBUG_SYMBOLS_DIR "${f_INSTALL_DEBUG_SYMBOLS_DIR}")
  endif()

  if("${f_INSTALL_STRIPPED_DIR}" STREQUAL "")
    set(I_INSTALL_STRIPPED_DIR "stripDebug/release")
  else()
    set(I_INSTALL_STRIPPED_DIR "${f_INSTALL_STRIPPED_DIR}")
  endif()

  if("${f_BUILD_DEBUG_SYMBOLS_DIR}" STREQUAL "")
    set(I_BUILD_DEBUG_SYMBOLS_DIR "stripDebug/debugSymbols")    
  else()
    set(I_BUILD_DEBUG_SYMBOLS_DIR "${f_BUILD_DEBUG_SYMBOLS_DIR}")    
  endif()

  if("${f_BUILD_STRIPPED_DIR}" STREQUAL "")
    set(I_BUILD_STRIPPED_DIR "stripDebug/release")
  else()
    set(I_BUILD_STRIPPED_DIR "${f_BUILD_STRIPPED_DIR}")
  endif()

  # Handle postfix
  if(NOT DEFINED f_DEBUG_SYMBOLS_POSTFIX)
    set(I_DEBUG_SYMBOLS_POSTFIX "_debug")    
  else()
    set(I_DEBUG_SYMBOLS_POSTFIX "${f_DEBUG_SYMBOLS_POSTFIX}")    
  endif()

  if(NOT DEFINED f_STRIPPED_POSTFIX)
    set(I_STRIPPED_POSTFIX "")    
  else()
    set(I_STRIPPED_POSTFIX "${f_STRIPPED_POSTFIX}")    
  endif()


  # Support behaviour to overwrite defaults and set install dir globally for all calls of strip debug
  if(NOT "${VRTEB_INSTALL_DEBUG_SYMBOLS_DIR}" STREQUAL "")
    set(I_INSTALL_DEBUG_SYMBOLS_DIR "${VRTEB_INSTALL_DEBUG_SYMBOLS_DIR}")
  endif()

  if(NOT "${VRTEB_INSTALL_STRIPPED_TARGET_DIR}" STREQUAL "")
    set(I_INSTALL_STRIPPED_DIR "${VRTEB_INSTALL_STRIPPED_TARGET_DIR}")
  endif()
    
  if(DEFINED VRTEB_DEBUG_SYMBOLS_POSTFIX)
    set(I_DEBUG_SYMBOLS_POSTFIX "${VRTEB_DEBUG_SYMBOLS_POSTFIX}")
  endif()

  if(DEFINED VRTEB_STRIPPED_POSTFIX)
    set(I_STRIPPED_POSTFIX "${VRTEB_STRIPPED_POSTFIX}")
  endif()


  # When there's no postfix, with debug symbols and sripped can't be in the same directory
  if("${I_DEBUG_SYMBOLS_POSTFIX}" STREQUAL "" AND (
     "${I_INSTALL_DEBUG_SYMBOLS_DIR}" STREQUAL "${I_INSTALL_STRIPPED_DIR}" OR 
     "${I_BUILD_DEBUG_SYMBOLS_DIR}" STREQUAL "${I_BUILD_STRIPPED_DIR}"))  
    set(I_DEBUG_SYMBOLS_POSTFIX "_debug")
    message(WARNING "When directory for targets with debugs symbols and stripped are equals, a postfix is required. Using default postfix.")
  endif()



  set(DEBUG_SYMBOLS_DIR $ENV{VRTEB_CURRENT_GEN_DIR}/${I_BUILD_DEBUG_SYMBOLS_DIR})
  
  set(STRIPPED_TARGET_DIR $ENV{VRTEB_CURRENT_GEN_DIR}/${I_BUILD_STRIPPED_DIR})
   
  #Custom target which is called POST BUILD of given target to strip it.
  add_custom_command(TARGET ${f_TARGET_NAME}
                      POST_BUILD
                      COMMAND ${CMAKE_COMMAND} -E make_directory ${DEBUG_SYMBOLS_DIR}
                      COMMAND ${CMAKE_COMMAND} -E make_directory ${STRIPPED_TARGET_DIR}
                      COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_BINARY_DIR} ${OBJCOPY_EXE} --only-keep-debug  $<TARGET_FILE:${f_TARGET_NAME}> ${DEBUG_SYMBOLS_DIR}/$<TARGET_FILE_NAME:${f_TARGET_NAME}>${I_DEBUG_SYMBOLS_POSTFIX}
                      COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_BINARY_DIR} ${OBJCOPY_EXE} --strip-debug $<TARGET_FILE:${f_TARGET_NAME}> ${STRIPPED_TARGET_DIR}/$<TARGET_FILE_NAME:${f_TARGET_NAME}>${I_STRIPPED_POSTFIX}
                      COMMENT "STRIP COMMAND: Strip the debug information"
                      VERBATIM
                      )
                             
  install(FILES ${DEBUG_SYMBOLS_DIR}/$<TARGET_FILE_NAME:${f_TARGET_NAME}>${I_DEBUG_SYMBOLS_POSTFIX}             
          DESTINATION ${I_INSTALL_DEBUG_SYMBOLS_DIR}
          PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
  
  install(FILES ${STRIPPED_TARGET_DIR}/$<TARGET_FILE_NAME:${f_TARGET_NAME}>${I_STRIPPED_POSTFIX}
          DESTINATION ${I_INSTALL_STRIPPED_DIR}
          PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
  
endfunction()
#####Program ends here#####