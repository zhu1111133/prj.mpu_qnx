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


#############################################################################
# vrteb_rb_exec_tool()                                                      #
#---------------------------------------------------------------------------#
# This functions calls a tool using an given command parameter that         #
# has been passed as argument. The function will abort with an fatal error  #
# if the tool finishes with an error.                                       #
# The function expects the command to be passed as single string at last    #
# position of ARGV. The string should be a list with the command args.      #
#                                                                           #
# Example usage:                                                            #
#                                                                           #
# set(EXE_CMD "echo" "Hello Workd")                                         #
# add_custom_command(                                                       #
#    OUTPUT my_file                                                         #
#    COMMAND ${CMAKE_COMMAND} -DNAME_TOOL="vrte_fs_processor_cli"           #
#     -DCONTINUE_ON_ERROR="${VRTEB_CONTINUE_ON_ERROR}"                      #
#     -P "${VRTEB_FS_CLI_HOME}/../scripts/vrteb_exec_tool.cmake"            #
#     "${EXE_CMD}"                                                          #
#    DEPENDS ${arxml_files}                                                 #
#    COMMENT "Starting proxy skeleton generation"                           #
#    VERBATIM                                                               #
# )                                                                         #
#                                                                           #
# Using VERBATIM is important since oherwise os specific escaping could     #
# happen (on windows there some special handling when there's a path given  #
# with c: or the parameter contains spaces). See also                       #
# https://gitlab.kitware.com/cmake/cmake/issues/18062                       #
#                                                                           #
#---------------------------------------------------------------------------#
# Mandatory parameters:                                                     #
# -Last ARGV         : The command to be executed as String where the       #
#                      single args are seperated by semicolon, e.g.         #
#                      "echo;Hello World" will be executed as               #
#                      echo Hello World                                     #
# Optional named -D                                                         #
# -NAME_TOOL         : The name of the tool to be executed                  #
# -CONTINUE_ON_ERROR : True no aborting in case of an error                 #
#############################################################################
function(vrteb_rb_exec_tool)
 
    # The last arg is expected to be a list with the command
    math(EXPR ARG_LAST_INDEX "${CMAKE_ARGC}-1")
    set(EXEC_COMMAND ${CMAKE_ARGV${ARG_LAST_INDEX}})
   
    execute_process(
        COMMAND ${EXEC_COMMAND}
        RESULT_VARIABLE RETURN_CODE
    )


    # Check if the program has been properly finished. If the return code is different than 0, abort with
    # a fatal error. All arguments should passed VERBATIM and the var will have additional quotes. Passing without
    # VERBATIM will cause issues with CMake policy CMP0012
    string(REGEX REPLACE "\"" "" I_COE "${CONTINUE_ON_ERROR}")
    string(TOLOWER "${I_COE}" I_COE)    
    if("${I_COE}" STREQUAL "true")
        message(STATUS "Continue with execution, tool ${NAME_TOOL} return code was ${RETURN_CODE}")
    elseif(RETURN_CODE) 
        message(FATAL_ERROR "The tool ${NAME_TOOL} has been returned with an error, return code was ${RETURN_CODE}")
    endif()

endfunction()


# Call the vrte_fs_processor_cli
vrteb_rb_exec_tool()
