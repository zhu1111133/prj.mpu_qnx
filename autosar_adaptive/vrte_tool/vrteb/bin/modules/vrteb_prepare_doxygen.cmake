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

########################################################################################################################
#vrteb_prepare_doxygen()                                                                                               #
#----------------------------------------------------------------------------------------------------------------------#
#This function prepares the build system to generate documentation by running the Doxygen tool.                        #
#It adds the make target "gen-codeguide_<target_name>" to be built with "make gen-codeguide_<target_name>".            #
#----------------------------------------------------------------------------------------------------------------------#
#Mandatory parameters:                                                                                                 #
#=====================                                                                                                 #
#                                                                                                                      #
# - TARGET_NAME                 : Target name to use for unique identification of build targets and files.             #
#                                                                                                                      #
# - IN_FILE                     : The path to the Doxyfile. Can contain CMake variables in the @VARIABLE@ notation.    #
#                                                                                                                      #
#Optional parameters:                                                                                                  #
#====================                                                                                                  #
#                                                                                                                      #
# - OUT_PATH                    : The path where the individual Doxyfile should be placed.                             #
#                                 If the input Doxyfile uses the CMake variable @DOXY_OUT_PATH@ as output,             #
#                                 the path for the generated documentation will also be controlled by this parameter.  #
#                                 The line in the IN_FILE to affect this: OUTPUT_DIRECTORY       = @DOXY_OUT_PATH@     #
#   Default                     : $ENV{VRTEB_CURRENT_GEN_DIR}/Doxygen/${TARGET_NAME}                                                   #
#                                                                                                                      #
# - RUN_WITH_MAKE_ALL           : If set to true, yes or 1, Doxygen will be executed when make's "all" target is built.#
#                                 Case insensitive.                                                                    #
#   Default: False                                                                                                     #
#                                                                                                                      #
# - VERBOSE                     : If set to true, yes or 1, the module will print additional output.                   #
#                                 This includes the output of Doxygen itself. Case insensitive.                        #
#   Default: False                                                                                                     #
########################################################################################################################
include(vrteb_command_logger)
find_package(Doxygen QUIET)
if(NOT DOXYGEN_FOUND)
    ####################################################################################################################
    #This will likely only be the case on Windows in non-toolbase builds, but just to be sure check the fileextension. #
    #Only needed because EXISTS checks the fileextension too....                                                       #
    #After that, check if TB_DOXYGEN_HOME exists. This should be set by vrteb.bat in case of a non-toolbase build.     #
    ####################################################################################################################
    message(STATUS "Doxygen was not found, assuming non-toolbase setup.")
    if("${CMAKE_HOST_SYSTEM_NAME}" STREQUAL "Windows")
        set(exe_fileextension ".exe")
    endif()
    if(DEFINED ENV{TB_DOXYGEN_HOME} AND EXISTS $ENV{TB_DOXYGEN_HOME}/bin/doxygen${exe_fileextension})
        set(DOXYGEN_EXECUTABLE $ENV{TB_DOXYGEN_HOME}/bin/doxygen${exe_fileextension})
    else()
        message(FATAL_ERROR "Doxygen was not found using find_package.\n"
                   "Additionally, TB_DOXYGEN_HOME is either not set, or TB_DOXYGEN_HOME/bin/doxygen does not exist.")
    endif()
endif()

if(DEFINED DOXYGEN_EXECUTABLE)
    function(vrteb_prepare_doxygen)
        #                          v No options                                                v No multiValueArgs
        cmake_parse_arguments(DOXY "" "TARGET_NAME;IN_FILE;OUT_PATH;RUN_WITH_MAKE_ALL;VERBOSE" "" ${ARGN})

        ################################################################################################################
        #Check the passed parameters                                                                                   #
        ################################################################################################################
        if(DEFINED DOXY_VERBOSE)
            string(TOLOWER ${DOXY_VERBOSE} DOXY_VERBOSE)

            if(${DOXY_VERBOSE} MATCHES "true" OR ${DOXY_VERBOSE} MATCHES "yes"
            OR ${DOXY_VERBOSE} MATCHES "1")
                set(VERBOSE True)
            else()
                set(VERBOSE False)
            endif()
        endif()

        if(NOT DEFINED DOXY_TARGET_NAME)
            message(FATAL_ERROR "No TARGET_NAME for specified for the Doxygen target. Aborting.")
        endif()

        if(NOT DEFINED DOXY_IN_FILE)
            message(FATAL_ERROR "No Doxygen configuration file specified for IN_FILE. Aborting.")
        elseif(NOT EXISTS ${DOXY_IN_FILE})
            message(FATAL_ERROR "The IN_FILE does not exist")
        endif()

        if(NOT DEFINED DOXY_OUT_PATH)
            message(WARNING "No Doxygen output path specified for OUT_PATH.\n"
            "Using: ${CMAKE_BINARY_DIR}/_gen/Doxygen/${DOXY_TARGET_NAME}.")
            set(DOXY_OUT_PATH ${CMAKE_BINARY_DIR}/_gen/Doxygen/${DOXY_TARGET_NAME})
        endif()

        if(DEFINED DOXY_RUN_WITH_MAKE_ALL)
            string(TOLOWER ${DOXY_RUN_WITH_MAKE_ALL} DOXY_RUN_WITH_MAKE_ALL)

            if(${DOXY_RUN_WITH_MAKE_ALL} MATCHES "true" OR ${DOXY_RUN_WITH_MAKE_ALL} MATCHES "yes"
            OR ${DOXY_RUN_WITH_MAKE_ALL} MATCHES "1")
                set(EXEC_SCOPE ALL)
            endif()
        endif()

        ################################################################################################################
        #Print the passed parameters for user feedback                                                                 #
        ################################################################################################################
        if("${VERBOSE}" STREQUAL "True")
            message(STATUS "Doxygen target created with")
            message(STATUS "TARGET_NAME:        ${DOXY_TARGET_NAME}")
            message(STATUS "IN_FILE:            ${DOXY_IN_FILE}")
            message(STATUS "OUT_PATH:           ${DOXY_OUT_PATH}")
            message(STATUS "RUN_WITH_MAKE_ALL:  ${DOXY_RUN_WITH_MAKE_ALL}")
            message(STATUS "VERBOSE:            ${VERBOSE}")
        endif()
        ################################################################################################################
        #Write the IN_FILE to Doxyfile_TARGET_NAME and replace @VARIABLES@                                             #
        ################################################################################################################
        configure_file(${DOXY_IN_FILE} ${DOXY_OUT_PATH}/Doxyfile_${DOXY_TARGET_NAME} @ONLY)

        ################################################################################################################
        #Copy the Doxygen executor script to build dir. Its a safe space and it allows keeping the                     #
        #${CMAKE_CURRENT_BINARY_DIR} dir value inside the script, which will then also be ${CMAKE_CURRENT_SOURCE_DIR}  #
        ################################################################################################################
        
        get_filename_component(script_file "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../scripts/vrteb_exec_tool.cmake" ABSOLUTE)
        configure_file(${script_file} ${CMAKE_BINARY_DIR}/_gen/Doxygen/vrteb_exec_tool.cmake COPYONLY)
        
        ################################################################################################################
        #Execute doxygen as script, to be able to react to exit code. Dependency to TARGET_NAME is not needed, as      #
        #Doxygen can run independently of the resulting library/executable                                             #
        ################################################################################################################
        if("${VERBOSE}" STREQUAL "True")
            set(showOutput "")
            set(showError "")
        else()
            set(showOutput OUTPUT_QUIET)
            set(showError ERROR_QUIET)
        endif()

        set(EXE_CMD ${DOXYGEN_EXECUTABLE} ${DOXY_OUT_PATH}/Doxyfile_${DOXY_TARGET_NAME}
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR} ${showOutput} ${showError})
        
        # Log the command the Doxygen command used during the build. #
        vrteb_command_logger(TOOL_NAME "Doxygen" COMMAND ${CMAKE_COMMAND} -DNAME_TOOL="Doxygen" -DCONTINUE_ON_ERROR="${VRTEB_CONTINUE_ON_ERROR}" -P "$ENV{VRTEB_CURRENT_GEN_DIR}/Doxygen/vrteb_exec_tool.cmake" "${EXE_CMD}")
        
        add_custom_target(
            gen-doxygen_${DOXY_TARGET_NAME} ${EXEC_SCOPE}
            COMMAND ${CMAKE_COMMAND}
                -DNAME_TOOL="Doxygen"
                -DCONTINUE_ON_ERROR="${VRTEB_CONTINUE_ON_ERROR}"
                -P "${CMAKE_BINARY_DIR}/_gen/Doxygen/vrteb_exec_tool.cmake"
                "${EXE_CMD}"
            COMMENT
                "Running exec_tool for Doxygen"
            USES_TERMINAL
            VERBATIM
        )
    endfunction(vrteb_prepare_doxygen)
else()
    message(WARNING "Doxygen was not found! Returning.")
    return()
endif()
