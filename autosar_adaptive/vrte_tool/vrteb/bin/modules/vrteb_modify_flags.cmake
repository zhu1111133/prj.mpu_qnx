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
# This modules provides functionality to add, delete and repalces the C/CXX Compiler,Assembler and  #
# linker flag options                                                                               #
#                                                                                                   #
#                                                                                                   #
#####################################################################################################

#####################################################################################################
# functions vrteb_add_c/cxx/asm/linker_flags for adding the specific flags to the                   #
# default flag options                                                                              #
#---------------------------------------------------------------------------------------------------#
# Mandatory Parameters:                                                                             #
#  FLAGS : list of flags need to be add in the specific flag options                                #
# Optional Flags:                                                                                   #
#  GLOBAL : If defines, sets the modified flags to globally                                         #
#####################################################################################################

function(vrteb_add_c_flags)
    cmake_parse_arguments(ARGS
        "GLOBAL"
        ""
        "FLAGS"
        ${ARGN})     
    set(flags ${ARGS_FLAGS})
    set(global ${ARGS_GLOBAL})
    vrteb_add_flags(ADD_FLAGS ${flags} TARGET_FLAGS ${CMAKE_C_FLAGS} RESULT modifiedFlags)
    if(${global})
       set(CMAKE_C_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_C_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()   
endfunction(vrteb_add_c_flags)
 
function(vrteb_add_cxx_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        ""
        "FLAGS"
        ${ARGN})
   set(flags ${ARGS_FLAGS})
   set(global ${ARGS_GLOBAL})
   vrteb_add_flags(ADD_FLAGS ${flags} TARGET_FLAGS ${CMAKE_CXX_FLAGS} RESULT modifiedFlags)   
   if(${global})
       set(CMAKE_CXX_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_CXX_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()   
endfunction(vrteb_add_cxx_flags)

function(vrteb_add_asm_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        ""
        "FLAGS"
        ${ARGN})
   set(flags ${ARGS_FLAGS})
   set(global ${ARGS_GLOBAL})
   vrteb_add_flags(ADD_FLAGS ${flags} TARGET_FLAGS ${CMAKE_ASM_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_ASM_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_ASM_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()   
endfunction(vrteb_add_asm_flags)

function(vrteb_add_linker_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        ""
        "FLAGS"
        ${ARGN})
   set(flags ${ARGS_FLAGS})
   set(global ${ARGS_GLOBAL})
   vrteb_add_flags(ADD_FLAGS ${flags} TARGET_FLAGS ${CMAKE_EXE_LINKER_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_EXE_LINKER_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_EXE_LINKER_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()   
endfunction(vrteb_add_linker_flags)

#####################################################################################################
# functions vrteb_del_c/cxx/asm/linker_flags for delete the specific flags                          #
# to the default flag options                                                                       #
#---------------------------------------------------------------------------------------------------#
# Mandatory Parameters:                                                                             #
#  FLAGS : list of flags need to be deleted in the specific flag options                            #
# Optional Flags:                                                                                   #
#  GLOBAL : If defines, sets the modified flags to globally                                         #
#####################################################################################################

function(vrteb_delete_c_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        ""
        "FLAGS"
        ${ARGN})     
    set(flags ${ARGS_FLAGS})
    set(global ${ARGS_GLOBAL})
    vrteb_del_flags(DEL_FLAGS ${flags} TARGET_FLAGS ${CMAKE_C_FLAGS} RESULT modifiedFlags)
    if(${global})
       set(CMAKE_C_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_C_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()   
endfunction(vrteb_delete_c_flags)

function(vrteb_delete_cxx_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        ""
        "FLAGS"
        ${ARGN})
   set(flags ${ARGS_FLAGS})
   set(global ${ARGS_GLOBAL})
   vrteb_del_flags(DEL_FLAGS ${flags} TARGET_FLAGS ${CMAKE_CXX_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_CXX_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_CXX_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()   
endfunction(vrteb_delete_cxx_flags)

function(vrteb_delete_asm_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        ""
        "FLAGS"
        ${ARGN})
   set(flags ${ARGS_FLAGS})
   set(global ${ARGS_GLOBAL})
   vrteb_del_flags(DEL_FLAGS ${flags} TARGET_FLAGS ${CMAKE_ASM_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_ASM_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_ASM_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()   
endfunction(vrteb_delete_asm_flags)

function(vrteb_delete_linker_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        ""
        "FLAGS"
        ${ARGN})
   set(flags ${ARGS_FLAGS})
   set(global ${ARGS_GLOBAL})
   vrteb_del_flags(DEL_FLAGS ${flags} TARGET_FLAGS ${CMAKE_EXE_LINKER_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_EXE_LINKER_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_EXE_LINKER_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()    
endfunction(vrteb_delete_linker_flags)

#####################################################################################################
# functions vrteb_replace_c/cxx/asm/linker_flags for replace the specific flags to                  #
# the default flag options                                                                          #
#---------------------------------------------------------------------------------------------------#
# Mandatory Parameters:                                                                             #
#  ORIGINAL_FLAG :  Already existing flag                                                           #
#  REPLACE_FLAG  :  Replace flag for the already existing flag                                      #
# Optional Flags:                                                                                   #
#  GLOBAL : If defines, sets the modified flags to globally                                         #
#####################################################################################################


function(vrteb_replace_c_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        "ORIGINAL_FLAG;REPLACE_FLAG"
        ""
        ${ARGN})
   set(original_flag ${ARGS_ORIGINAL_FLAG})
   set(replace_flag ${ARGS_REPLACE_FLAG})
   set(global ${ARGS_GLOBAL})
   vrteb_replace_flags(OLD_FLAG ${original_flag} NEW_FLAG ${replace_flag} TARGET_FLAGS ${CMAKE_C_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_C_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_C_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()
endfunction(vrteb_replace_c_flags)

function(vrteb_replace_cxx_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        "ORIGINAL_FLAG;REPLACE_FLAG"
        ""
        ${ARGN})
   set(original_flag ${ARGS_ORIGINAL_FLAG})
   set(replace_flag ${ARGS_REPLACE_FLAG})
   set(global ${ARGS_GLOBAL})
   vrteb_replace_flags(OLD_FLAG ${original_flag} NEW_FLAG ${replace_flag} TARGET_FLAGS ${CMAKE_CXX_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_CXX_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_CXX_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()
endfunction(vrteb_replace_cxx_flags)

function(vrteb_replace_asm_flags)
   cmake_parse_arguments(ARGS
        "GLOBAL"
        "ORIGINAL_FLAG;REPLACE_FLAG"
        ""
        ${ARGN})
   set(original_flag ${ARGS_ORIGINAL_FLAG})
   set(replace_flag ${ARGS_REPLACE_FLAG})
   set(global ${ARGS_GLOBAL})
   vrteb_replace_flags(OLD_FLAG ${original_flag} NEW_FLAG ${replace_flag} TARGET_FLAGS ${CMAKE_ASM_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_ASM_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_ASM_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()
endfunction(vrteb_replace_asm_flags)

function(vrteb_replace_linker_flags)
   cmake_parse_arguments(ARGS
        "global"
        "ORIGINAL_FLAG;REPLACE_FLAG"
        ""
        ${ARGN})
   set(original_flag ${ARGS_ORIGINAL_FLAG})
   set(replace_flag ${ARGS_REPLACE_FLAG})
   set(global ${ARGS_GLOBAL})
   vrteb_replace_flags(OLD_FLAG ${original_flag} NEW_FLAG ${replace_flag} TARGET_FLAGS ${CMAKE_EXE_LINKER_FLAGS} RESULT modifiedFlags)
   if(${global})
       set(CMAKE_EXE_LINKER_FLAGS ${modifiedFlags} CACHE STRING "" FORCE)
    else()
       set(CMAKE_EXE_LINKER_FLAGS ${modifiedFlags} PARENT_SCOPE)
    endif()
endfunction(vrteb_replace_linker_flags)

#####################################################################################################
# functions vrteb_add_flags for adding the specific flags to the default flag options               #
# and returns the modified flag options                                                             #
#---------------------------------------------------------------------------------------------------#
# Mandatory Parameters:                                                                             #
#  ADD_FLAGS : list of flags need to be add to the specific flag options                            #
#  TARGET_FLAGS : Existing default flags                                                            #
#  RESULT : parameter for store the added flags                                                     #
#                                                                                                   #
#####################################################################################################

function(vrteb_add_flags)
    cmake_parse_arguments(ARGS
        ""
        ""
        "ADD_FLAGS;TARGET_FLAGS;RESULT"
        ${ARGN})
    set(add_flags ${ARGS_ADD_FLAGS})
    set(target_flags ${ARGS_TARGET_FLAGS})
    set(retVariable ${ARGS_RESULT})
    
    separate_arguments(target_flags)
    
    foreach(flag_option ${add_flags})
    list(FIND target_flags ${flag_option} _index)
       if(${_index} STRGREATER "-1")
          message(WARNING "'${flag_option}' option already exists")
       else()
          list(APPEND target_flags ${flag_option})
       endif()
    endforeach()
    
    list(JOIN target_flags " " temp)
    set(${retVariable} ${temp} PARENT_SCOPE)
endfunction(vrteb_add_flags)

#####################################################################################################
# functions vrteb_del_flags for adding the specific flags to the                                    #
# default flag options and returns the modified flag options                                        #
#---------------------------------------------------------------------------------------------------#
# Mandatory Parameters:                                                                             #
#  DEL_FLAGS : list of flags need to be add to the specific flag options                            #
#  TARGET_FLAGS : Existing default flags                                                            #
#  RESULT : parameter for store the deleted flags                                                   #
#                                                                                                   #
#####################################################################################################

function(vrteb_del_flags)
    cmake_parse_arguments(ARGS
        ""
        ""
        "DEL_FLAGS;TARGET_FLAGS;RESULT"
        ${ARGN})
    set(del_flags ${ARGS_DEL_FLAGS})
    set(target_flags ${ARGS_TARGET_FLAGS})
    set(retVariable ${ARGS_RESULT})
    
    separate_arguments(target_flags)
    foreach(flag_option ${del_flags})
    list(FIND target_flags ${flag_option} _index)
       if(${_index} STRGREATER "-1")
          list(REMOVE_ITEM target_flags ${flag_option})
       else()
          message(WARNING "'${flag_option}' option does not exists")
       endif()
    endforeach()
    
    list(JOIN target_flags " " temp)
    set(${retVariable} ${temp} PARENT_SCOPE)
endfunction(vrteb_del_flags)

#####################################################################################################
# functions vrteb_replace_flags for replacing the specific flags to the                             #
# default flag options and returns the modified flag options                                        #
#---------------------------------------------------------------------------------------------------#
# Mandatory Parameters:                                                                             #
#  OLD_FLAG :  Already existing flag                                                                #
#  NEW_FLAG  :  Replace flag for the already existing flag                                          #
#  RESULT : parameter for store the deleted flags                                                   #
#                                                                                                   #
#####################################################################################################

function(vrteb_replace_flags)
    cmake_parse_arguments(ARGS
        ""
        "OLD_FLAG;NEW_FLAG"
        "TARGET_FLAGS;RESULT"
        ${ARGN})
    set(original_flag ${ARGS_OLD_FLAG})
    set(new_flag ${ARGS_NEW_FLAG})
    set(target_flags ${ARGS_TARGET_FLAGS})
    set(retVariable ${ARGS_RESULT})

    separate_arguments(target_flags)
    list(FIND target_flags ${original_flag} _index)
    if(${_index} STRGREATER "-1")    
       list(INSERT target_flags ${_index} ${new_flag})
       MATH(EXPR index "${_index} + 1")
       list(REMOVE_AT target_flags ${index})
    else()
       message(WARNING "'${original_flag}' option does not exists")
    endif()
    
    list(JOIN target_flags " " temp)
    set(${retVariable} ${temp} PARENT_SCOPE)
endfunction(vrteb_replace_flags)