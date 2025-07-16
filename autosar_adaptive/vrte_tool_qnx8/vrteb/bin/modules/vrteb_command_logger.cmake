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
# This modules provides functionality to log the build commands from tool used during the build     #
#                                                                                                   #
#####################################################################################################
include(CMakeParseArguments)
#####################################################################################################
# function vrteb_command_logger for logging the commands used during the build						#
#---------------------------------------------------------------------------------------------------#
# Mandatory Parameters: 																			#
#  TOOL_NAME : Name of the tool command need to log													#
#  COMMAND : Used command of the tool using during the build                                        #
# Optional Parameters:																				#
#  LOGGER_PATH : Absolute path to the command logger												#
#	Default : $ENV{VRTEB_CURRENT_LOG_VRTEB_DIR}/build_cmd.log										#
#####################################################################################################
function(vrteb_command_logger)
	cmake_parse_arguments(ARGS
			""
			"TOOL_NAME;LOGGER_PATH"
			"COMMAND"
			${ARGN})

	if(DEFINED ARGS_LOGGER_PATH)
		get_filename_component(LOG_PATH "${ARGS_LOGGER_PATH}" ABSOLUTE)
	else()
		set(log_path "${CMAKE_BINARY_DIR}/_log/build_connector/buildCommands.log")	
	endif()
	
	list(JOIN ARGS_COMMAND " " log_command)	
	vrteb_command_writer(TOOL_NAME "${ARGS_TOOL_NAME}:" LOGGER_PATH ${log_path} COMMAND ${log_command})
	
endfunction(vrteb_command_logger)

#####################################################################################################
# function vrteb_command_writer for writes the given command in specified file						#
#---------------------------------------------------------------------------------------------------#
# Mandatory Parameters: 																			#
#  TOOL_NAME : Name of the tool command need to log													#
#  COMMAND : Used command of the tool using during the build                                        #
#  LOGGER_PATH : Absolute path to the command logger												#
#####################################################################################################
function(vrteb_command_writer)
	cmake_parse_arguments(ARGS
			""
			"TOOL_NAME;LOGGER_PATH"
			"COMMAND"
			${ARGN})
	
	list(APPEND logger_content ${ARGS_TOOL_NAME}\n)
	list(APPEND logger_content ${ARGS_COMMAND}\n)
	
	## In order to skip writing the command while running the cmake in server mode. ##
	if(NOT SkipCommandLogger)
		file(APPEND ${ARGS_LOGGER_PATH} ${logger_content})
	endif()
		
endfunction(vrteb_command_writer)