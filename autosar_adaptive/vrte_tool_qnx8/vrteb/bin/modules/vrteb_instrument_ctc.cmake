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
#vrteb_instrument_ctc()                                                                                                #
#----------------------------------------------------------------------------------------------------------------------#
#This function instruments the code of a provided CMake Target for CTC++.                                              #
#It requires you to have ctc installed and modified for QNX.                                                           #
#----------------------------------------------------------------------------------------------------------------------#
#Mandatory parameters:                                                                                                 #
#=====================                                                                                                 #
#                                                                                                                      #
# - TARGETS                     : Name of valid build targets to be instrumented as a list.                            #
#                                 Spaces will be replaced by the list separator.                                       #
#                                                                                                                      #
#Optional parameters:                                                                                                  #
#====================                                                                                                  #
#                                                                                                                      #
# - MODE                        : The instrumentation mode to be used by CTC++                                         #
#                                 Valid values are:                                                                    #
#                                 f, d, m, te, ti, fd, fdm, fte, fti                                                   #
#                                 according to the user manual of CTC++ version 9.0                                    #
#   Default: m                                                                                                         #
#                                                                                                                      #
# - SYM                         : The symbolfile option to be used by CTC++.                                           #
#                                 the value "_allInOne" will be resolved to $ENV{VRTEB_CURRENT_BUILD_DIR}/ALL.sym      #
#                                 Other values will be directly forwarded to CTC++.                                    #
#                                 Note that absolute paths will result in a combined Symbolfile (like _allInOne),      #
#                                 whereas relative paths will result in a symbolfile for each source file using the    #
#                                 specified name.                                                                      #
#   Default: "" (CTC will use MON.sym)                                                                                 #
#                                                                                                                      #
# - VERBOSE                     : If set to true, yes or 1, the module will print additional output.                   #
#                                 Case insensitive.                                                                    #
#   Default: False                  																				   #         
#   INI_FILE					: list of INI config file for the CTC++ Instrumentation.                               #
#																													   #
#	LANG						: The Language option for the CTC++ Instrumentation.								   #
#	Default: BOTH																									   #
#                                                                                                                      #
#   TEMP_FILES_PATH             : The path of temporary generated files for the CTC++ Instrumentation.                 #
#                                                                                                                      #
#   API_LIST                    : List of apis(function names) for the CTC++ Instrumentation.                          #
#                                                                                                                      #
#   OTHER_TOOL_OPTIONS          : List of CTC tool options for the CTC++ Instrumentation                               #
#                                                                                                                      #
#   Variables:(Not part of function call)                                                                              #
#   ==========                                                                                                         #
# CTC_HOTA_TARGET_LINK          : Used to link the ctchota library specific to target and variable needs to            #
#                                 define before invoking of CtcHotaLibrary find module(Default: FALSE).                #
########################################################################################################################
include(vrteb_command_logger)
#Enables target linking in differnet directories.
cmake_policy(SET CMP0079 NEW)
function(vrteb_instrument_ctc)
    cmake_parse_arguments(ARG "" "MODE;SYM;VERBOSE;LANG;TEMP_FILES_PATH" "TARGETS;INI_FILE;API_LIST;OTHER_TOOL_OPTIONS" ${ARGN})
    
    
	####################################################################################################################
	# Check for the CTC environmental variables before start the ctc instrumentation								   #
	####################################################################################################################
    if((NOT DEFINED ENV{CTCHOME}) OR (NOT DEFINED ENV{CTC}))
       message(STATUS "'CTCHOME' or 'CTC' environment variable not set or unavialable.")
       message(STATUS "CTC instrumentation is disabled")
       return()
    endif()

    ####################################################################################################################
    #Parse the passed arguments                                                                                        #
    #Note that MODE and VERBOSE and SYM do not use quotes. This is because the compiler launcher will take a ";"       #
    #separated commandline as its input. ";" will be replaced with " " by cmake. If MODE VERBOSE and SYM contains      #
    #quotes the launcher could cause problems.                                                                         #
    ####################################################################################################################
    if(DEFINED ARG_VERBOSE)
        string(TOLOWER ${ARG_VERBOSE} ARG_VERBOSE)
        if("${ARG_VERBOSE}" STREQUAL "true" OR "${ARG_VERBOSE}" STREQUAL "yes" OR "${ARG_VERBOSE}" STREQUAL "1")
            set(ARG_VERBOSE true)
            # ctc -V flag prints more console output regarding preprocessing information, license information.
            # so the flag removed in the verbose flag in VRTEB module. If user wants to use it specify the option using OTHER_TOOL_OPTIONS parameter.
            set(VERBOSE_FLAGS -v)

            message("----------BEGIN OF vrteb_instrument_ctc OUTPUT----------")
            message(STATUS "Values provided for vrteb_instrument_ctc() at ${CMAKE_PARENT_LIST_FILE}:")
            message(STATUS "TARGETS           : ${ARG_TARGETS}")
            message(STATUS "MODE              : ${ARG_MODE}")
            message(STATUS "SYM               : ${ARG_SYM}")
            message(STATUS "INI_FILE          : ${ARG_INI_FILE}")
            message(STATUS "LANGUAGE          : ${ARG_LANG}")
            message(STATUS "TEMP_FILES_PATH   : ${ARG_TEMP_FILES_PATH}")
            message(STATUS "API_LIST          : ${ARG_API_LIST}")
            message(STATUS "OTHER_TOOL_OPTIONS: ${ARG_OTHER_TOOL_OPTIONS}")
        else()
            set(VERBOSE_FLAGS "")
        endif()
    endif()

    ####################################################################################################################
    #Confirming that the target exists by retrieving its name using get_property. It makes no sense to actually        #
    #retrieve a name that we already have, but cmake will crash if the name we have does not match a real target.      #
    #We will still print a fatal error to inform the user to provide a valid target.                                   #
    #The TARGET parameter was a single value param before, supporting the old beahviour requires replacing the space   #
    #separator with a semicolon separator to make it a valid list to iterate over.                                     #
    ####################################################################################################################
    if(DEFINED ARG_TARGETS)
        STRING(REPLACE " " ";" TARGET_LIST "${ARG_TARGETS}")
        if("${ARG_VERBOSE}" STREQUAL "true")
            message(STATUS "Target list: '${TARGET_LIST}'")
        endif()              
        foreach(TRGT IN LISTS TARGET_LIST)
            if("${ARG_VERBOSE}" STREQUAL "true")
                message(STATUS "Performing validity check of provided target ${TRGT}")
            endif()

            get_property(NAMECHECK TARGET "${TRGT}" PROPERTY NAME)
            if(NOT "${NAMECHECK}" STREQUAL "${TRGT}")
                message(FATAL_ERROR "The provided target ${TRGT} could not be confirmed as an actual target.\n"
                    "You need to specify a valid target.")
            endif()
            
            # target specific linking of ctchota library 
            if((DEFINED CTC_HOTA_TARGET_LINK) AND (${CTC_HOTA_TARGET_LINK}))
                #CMake Error: All uses of target_link_libraries with a target must be either all-keyword or all-plain.
                #Use the same signature for all target_link_libraries commands for the target in the cmake.
                target_link_libraries(${TRGT} ctchota)
            endif()
            
        endforeach(TRGT)
    else()
        message(FATAL_ERROR "No target provided for instrumentation.")
    endif()
    
    ####################################################################################################################
    #Matching the provided MODE argument to all possible settings from the CTC++9.0 user guide.                        #
    #fd,fdm,fte and fti are alternative and equivalent names for f, d, m, te, or ti.                                   #
    ####################################################################################################################
    if(DEFINED ARG_MODE)
        if("${ARG_VERBOSE}" STREQUAL "true")
            message(STATUS "Matching provided mode to ctc instrumentation mode options")
        endif()
        set(VALID_MODE_REGEX "^([fdm]|(te|ti|fd|fdm|fte|fti))$")
        if("${ARG_MODE}" MATCHES "${VALID_MODE_REGEX}")
            set(ARG_MODE -i ${ARG_MODE})
        else()
            message(WARNING "Invalid mode '${ARG_MODE}' detected. Using default 'm'.")
            set(ARG_MODE -i m)
        endif()
    else()
        if("${ARG_VERBOSE}" STREQUAL "true")
            message(STATUS "Using default instrumentation mode 'm'")
        endif()
        set(ARG_MODE -i m)
    endif()

    ####################################################################################################################
    #Checking if the keyword _allInOne was used instead of a long absolute path.                                       #
    #They keyword _fileNames was not implemented, as the compiler launcher does not interpret automatic make variables.#
    ####################################################################################################################
    if(DEFINED ARG_SYM)
        if("${ARG_SYM}" STREQUAL "_allInOne")
            set(ARG_SYM -n ${CMAKE_BINARY_DIR}/ALL.sym)
        else()
            set(ARG_SYM -n ${ARG_SYM})
        endif()
        if("${VERBOSE}" STREQUAL "true")
            message(STATUS "Overwriting default symfile behavior. Using ${ARG_SYM}")
            if(IS_ABSOLUTE "${ARG_SYM}")
                message(STATUS "Symbolfile will be a combined file.")
            else()
                message(STATUS "Symbolfiles will be separate.")
            endif()
        endif()
    endif()
    
    ####################################################################################################################
    #Checking if the INI_FILE is defined then configure to the CTC++ call along with the default INI_FILE              #
    ####################################################################################################################
    if(DEFINED ARG_INI_FILE)
    	foreach(INI_CONFIG IN LISTS ARG_INI_FILE)
       		list(APPEND INI_FILE -c ${INI_CONFIG})
   		endforeach()
    endif()
    # Includes the default INI config file to the CTC++ instrumentation   
    list(APPEND INI_FILE -c $ENV{CTCHOME}/RB_compiler_configs/ctc_qcc.ini)

    
    ####################################################################################################################
    # Validating the ARG_LANG parameter and if it is not defined set to default Language as BOTH(C and CXX)            #
    ####################################################################################################################
    if(DEFINED ARG_LANG)
       string(TOUPPER ${ARG_LANG} ARG_LANG)
       if("${ARG_LANG}" STREQUAL "C" OR "${ARG_LANG}" STREQUAL "CXX" 
            OR "${ARG_LANG}" STREQUAL "BOTH")
          set(ARG_LANG ${ARG_LANG})
       else()
          message(FATAL_ERROR "\n'${ARG_LANG}' not supported LANG. Permissible languages are 'C', 'CXX' and 'BOTH'.\n")   
       endif()
    else()
       set(ARG_LANG "BOTH")
       message(STATUS "Used Language: '${ARG_LANG}'")
    endif()
    
    ####################################################################################################################
    # Including the ctc.h file located directory for ctc instrumentation in Linux   								   #
    ####################################################################################################################
    if(${CMAKE_HOST_SYSTEM_NAME} STREQUAL "Linux")
       get_filename_component(CTCHEADER "$ENV{CTCHOME}/../../include" ABSOLUTE)    
       set(CTCHEADER -C OPT_ADD_COMPILE+-I${CTCHEADER})
    endif()
    
    ####################################################################################################################
    # Validating the ARG_TEMP_FILES_PATH parameter and if it is defined then -k option is include to CTC call and also #
    # overide the default value of parameter TMP_DIRECTORY in .ini files                                               #
    ####################################################################################################################
    
    if(DEFINED ARG_TEMP_FILES_PATH)
        get_filename_component(TEMP_FILES_PATH "${ARG_TEMP_FILES_PATH}" ABSOLUTE)
        if(NOT EXISTS ${TEMP_FILES_PATH})
           ## In case if the given folder doesn't exists ctc will not work. In order to make it operational VRTEB will 
           ## check whether the folder is exists if it is not module will create the folder.
           file(MAKE_DIRECTORY ${TEMP_FILES_PATH})    
        endif()
        set (CTCTEMPFILES -k -C TMP_DIRECTORY=${TEMP_FILES_PATH})
    endif()
    
    ####################################################################################################################
    # Validating the ARG_API_LIST parameter and if it is defined then EMBED_FUNCTION_NAME parameter is appened         #
    # with the given api-list with help -C option.                                                                     #
    ####################################################################################################################
    if(DEFINED ARG_API_LIST)
        list(JOIN ARG_API_LIST "," API_LIST)
        set(CTCAPILIST -C EMBED_FUNCTION_NAME+${API_LIST})
    endif()
    
    ####################################################################################################################
    #Set the compiler launcher for each target that was provided.                                                      #
    #In case the default values are used, VERBOSE_FLAGS and ARG_SYM are empty. Passing empty variables with quotes will#
    #result in CTC++ error 13: Erroneous command line, unknown command. Therefore arguments are passed without quotes. #
    #                                                                                                                  #
    #libctc library has to creat manually and linking to the build directoryan update in the new CTC++ version)        #
    #Note: If an libctc library manually then linker error will occurs.                                                #
    #Update: Finding out the linker language of a target allows instrumenting CXX and C targets without the users input#
    #Sadly the linker language is not yet set by cmake at this point. Therefore we will add launchers for C and CXX.   #
    #Since CMake will determine the language to use later on, the correct launcher (and thus compiler)will be used.    #
    #The other one remains unused.                                                                                     #
    ####################################################################################################################
    foreach(TRGT IN LISTS TARGET_LIST)
        if("${ARG_VERBOSE}" STREQUAL "true")
            message(STATUS "Adding compiler launchers to target: ${TRGT}")
        endif()
        if("${ARG_LANG}" STREQUAL "CXX" OR "${ARG_LANG}" STREQUAL "BOTH")
           set_property(TARGET ${TRGT} PROPERTY CXX_COMPILER_LAUNCHER "$ENV{CTC}" ${VERBOSE_FLAGS}
                ${ARG_MODE} ${ARG_SYM} ${INI_FILE} ${CTCHEADER} ${CTCTEMPFILES} ${CTCAPILIST} ${ARG_OTHER_TOOL_OPTIONS})
           get_property(l_command TARGET ${TRGT} PROPERTY CXX_COMPILER_LAUNCHER)
        endif()
        if("${ARG_LANG}" STREQUAL "C" OR "${ARG_LANG}" STREQUAL "BOTH")
           set_property(TARGET ${TRGT} PROPERTY C_COMPILER_LAUNCHER "$ENV{CTC}" ${VERBOSE_FLAGS}
              ${ARG_MODE} ${ARG_SYM} ${INI_FILE} ${CTCHEADER} ${CTCTEMPFILES} ${CTCAPILIST} ${ARG_OTHER_TOOL_OPTIONS})
           get_property(l_command TARGET ${TRGT} PROPERTY C_COMPILER_LAUNCHER)
        endif()
        
        # Log the command used for CTC++ instrumentation during the build. #
        vrteb_command_logger(TOOL_NAME "ctc++" COMMAND ${l_command})
    endforeach(TRGT)

    if("${ARG_VERBOSE}" STREQUAL "true")
        message(STATUS "----------END OF vrteb_instrument_ctc OUTPUT----------")
    endif()
endfunction(vrteb_instrument_ctc)
