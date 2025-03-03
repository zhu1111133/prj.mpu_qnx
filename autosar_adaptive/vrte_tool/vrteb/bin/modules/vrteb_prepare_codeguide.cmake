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


################################################################################
#vrteb_prepare_codeguide()                                                     #
#------------------------------------------------------------------------------#
#This function prepares the build system to create a static code analysis      #
#report by running the CodeGuide tool.                                         #
#It then adds the make target "gen-codeguide_<arg_target_name>" to be built    #
#with "make gen-codeguide_<arg_target_name>".                                  #
#NOTE: vrteb_prepare_codeguide.cmake supports CodeGuide_1.0.0                  #
#CHANGES                                                                       #
#                                                                              #
#   * INI_SCA_STANDARDS was added to support the new parameter.                #
#                                                                              #
#   * INI_SOURCE_COMPONENTS was renamed to INI_SOURCE_COMPONENTS acc. to the   #
#     CodeGuide.ini template.                                                  #
#                                                                              #
#   * .ini generator now uses capital first letters for options acc. to the    #
#     CodeGuide.ini template.                                                  #
#                                                                              #
#   * .ini generator no longer places a "-" in front of an option.             #
#                                                                              #
#NOTE: INI_SOURCE_FILES was !NOT! renamed to INI_SOURCE_PATH, because the old  #
#      name was descriptive enough and the new one is misleading.              #
#------------------------------------------------------------------------------#
#Mandatory parameters:                                                         #
#=====================                                                         #
#                                                                              #
# - TARGET_NAME                : Target to depend on. Ensures post-build run   #
#                                and unique naming.                            #
#                                Also used to get relevant sourcefiles if not  #
#                                otherwise provided.                           #
#                                Should be a "real" target (Custom targets and #
#                                interface libraries do not ensure post build  #
#                                execution of relevant steps).                 #
#                                                                              #
#Optional parameters:                                                          #
#====================                                                          #
#                                                                              #
# - INI_SCA_STANDARDS          : Analysis standards to be executed             #
#    default: "MISRA_C_2012 + CERT_C + MISRA_CPP_2008 + AUTOSAR_CPP14"         #
#                                                                              #
# - INI_SOURCE_FILES           : Relative path from INI_PROJECT_PATH to source #
#                                files. Separated by ",".                      #
#    default: get_property(INI_SOURCE_FILES TARGET ${ARG_TARGET_NAME}          #
#                  PROPERTY SOURCES)                                           #
#                                                                              #
# - USE_INI_FILE               : Provide a CodeGuide.ini file.                 #
#                                Can use @CMAKE_VARIABLES@.                    #
#    default: "--"                                                             #
#                              Note: Specifying this option will set all other #
#                                    INI_ options to "--".                     #
#                                    If not specified, an .ini fille will be   #
#                                    generated. Generated ini files have the   #
#                                    suffix "_${ARG_TARGET_NAME}.ini"          #
#                                                                              #
# - INI_WORKSPACE_PATH         : CodeGuide workspace location.                 #
#    default: ${CMAKE_BINARY_DIR}/_gen/sca/codeguide_workspace                 #
#                                                                              #
# - INI_PROJECT_PATH           : Path to project to run CodeGuide on.          #
#    default: ${CMAKE_CURRENT_SOURCE_DIR}                                      #
#                                                                              #
# - INI_SOURCE_COMPONENTS     : List of source folders separated by ",".       #
#    default: "--"                                                             #
#                                                                              #
# - INI_PROJECT_DEFINE         : List of defines used separated by ",".        #
#    default: "--"                                                             #
#                                                                              #
# - INI_REPORT_TYPE            : Type of output. Currently only Excel.         #
#    default: EXCEL                                                            #
#                                                                              #
# - REPORT_BACKUP_LOCATION     : Report copy to be created.                    #
#    default: ${CMAKE_CURRENT_SOURCE_DIR}\report_backups\                      #
#             CodeGuide_Report_${ARG_TARGET_NAME}.xlsx                         #
#                                                                              #
# - RUN_WITH_MAKE_ALL           : If set to true, yes or 1, CodeGuide will be  #
#                                 executed when make's "all" target is built.  #
#                                 Case insensitive.                            #
#                                                                              #
# - VERBOSE                    : Print additional status messages.             #
#    default: False                                                            #
#                                                                              #
#Notes:                                                                        #
#======                                                                        #
# When supplying a CMake list, do this first:                                  #
# string(REPLACE ";" "," VAR "${VAR}")                                         #
# as codeguide uses "," as separator.                                          #
# Also allows passing a list to a non-multivalue argument.                     #
#                                                                              #
# "--" as default value is used to have defined variables, as the script call  #
# uses positional arguments. "" will be ignored as an argument by cmake.       #
################################################################################
include(vrteb_command_logger)

# check for the codeguide tool is set
if(NOT DEFINED ENV{VRTEB_CODEGUIDE_HOME})
  message(FATAL_ERROR "'VRTEB_CODEGUIDE_HOME' environmental variable not set or unavailable.")
endif(NOT DEFINED ENV{VRTEB_CODEGUIDE_HOME})



function(vrteb_prepare_codeguide)

    ############################################################################
    #Parse the arguments                                                       #
    #Weirdly CMake ignores RUN_WITH_MAKE_ALL when I linebreak it and VERBOSE   #
    #into a fourth line. VERBOSE is not ignored though......                   #
    #Therefore ignoring column amount                                          #
    ############################################################################
    cmake_parse_arguments(ARG "" "TARGET_NAME;INI_SCA_STANDARDS;INI_SOURCE_FILES;USE_INI_FILE;\
INI_WORKSPACE_PATH;INI_PROJECT_PATH;INI_SOURCE_COMPONENTS;\
INI_PROJECT_DEFINE;INI_REPORT_TYPE;REPORT_BACKUP_LOCATION;RUN_WITH_MAKE_ALL;VERBOSE"
"" ${ARGN}
    )

    ############################################################################
    #Check host operating system                                               #
    #CodeGuide only runs on Windows                                            #
    #Everything else is done in here                                           #
    ############################################################################
    if(${CMAKE_HOST_SYSTEM_NAME} STREQUAL "Windows")

        ########################################################################
        #Modify CMake Paths because CodeGuide does not like mixed / and \      #
        ########################################################################
        string(REPLACE "/" "\\" CMAKE_CURRENT_SOURCE_DIR
            ${CMAKE_CURRENT_SOURCE_DIR})
        string(REPLACE "/" "\\" CMAKE_CURRENT_BINARY_DIR
            ${CMAKE_CURRENT_BINARY_DIR})

        ########################################################################
        #Lowercase reduces amount of checks needed                             #
        ########################################################################
        if(DEFINED ARG_VERBOSE)
            STRING(TOLOWER ${ARG_VERBOSE} ARG_VERBOSE)
        endif()

        ########################################################################
        #Check Verbose argument and set default value if needed                #
        #Also check if defined to prevent crashing                             #
        ########################################################################
        if(NOT DEFINED ARG_VERBOSE)
            set(VERBOSE "False")
        elseif(${ARG_VERBOSE} MATCHES "true" OR ${ARG_VERBOSE} MATCHES "yes"
                OR ${ARG_VERBOSE} MATCHES "1")
            set(VERBOSE "True")
            message("---------- BEGIN VERBOSE OUTPUT OF THIS RUN ----------")
        else()
            set(VERBOSE "False")
        endif()

        ########################################################################
        #Check that mandatory arguments are provided                           #
        #Check if the provided target is an actual CMake target                #
        #Create unique suffix variable. Duplicate of target name, but it is    #
        #more explanatory for somebody reading the code                        #
        ########################################################################
        if(NOT DEFINED ARG_TARGET_NAME)
            message(FATAL_ERROR "You need to specify a valid target with ARG_TARGET_NAME.")
        endif()
        if(NOT TARGET ${ARG_TARGET_NAME})
                message(FATAL_ERROR "Target name: ${ARG_TARGET_NAME} could not be "
                    "confirmed as an actual target ... \n"
                    "You need to specify a valid target with ARG_TARGET_NAME."
                )
        endif()
        set(UNIQUE_SUFFIX ${ARG_TARGET_NAME})
        

        ########################################################################
        #Add make all switch. this being a function, EXEC_SCOPE should not be  #
        #causing problem with vrteb_prepare_doxygen also using EXEC_SCOPE      #
        ########################################################################
        if(DEFINED ARG_RUN_WITH_MAKE_ALL)
            string(TOLOWER ${ARG_RUN_WITH_MAKE_ALL} RUN_WITH_MAKE_ALL)

            if(${RUN_WITH_MAKE_ALL} MATCHES "true" OR ${RUN_WITH_MAKE_ALL} MATCHES "yes"
            OR ${RUN_WITH_MAKE_ALL} MATCHES "1")
                set(EXEC_SCOPE ALL)
            endif()
        endif()

        ########################################################################
        #Check ini file argument                                               #
        #If ini file is provided, ignore other INI_ arguments                  #
        ########################################################################
        if(DEFINED ARG_USE_INI_FILE)
            if(EXISTS ${ARG_USE_INI_FILE})
                set(USE_INI_FILE ${ARG_USE_INI_FILE})
                ################################################################
                #Define variables as empty to ensure positional values of args #
                ################################################################
                set(INI_WORKSPACE_PATH "--")
                set(INI_SCA_STANDARDS "--")
                set(INI_PROJECT_PATH "--")
                set(INI_SOURCE_FILES "--")
                set(INI_SOURCE_COMPONENTS "--")
                set(INI_PROJECT_DEFINE "--")
                set(INI_REPORT_TYPE "--")
            else()
                message(WARNING "Given USE_INI_FILE does not exist. "
                    "Will generate one.")
            endif()
        endif()

        ########################################################################
        #No input ini. Use provided INI_ parameters                            #
        ########################################################################
        if(NOT DEFINED USE_INI_FILE)
            set(USE_INI_FILE "--")

            if(${VERBOSE} STREQUAL "True")
                message(STATUS "Going to generate a CodeGuide.ini. "
                    "Parsing INI_ arguments now.")
            endif()

            ####################################################################
            #Check ini workspace argument. Set default if needed               #
            ####################################################################
            if(NOT DEFINED ARG_INI_WORKSPACE_PATH)
                set(INI_WORKSPACE_PATH "${CMAKE_BINARY_DIR}\\_gen\\sca\\codeguide_workspace_${UNIQUE_SUFFIX}")
            else()
                set(INI_WORKSPACE_PATH ${ARG_INI_WORKSPACE_PATH})
                if(${VERBOSE} STREQUAL "True")
                    message(STATUS "Using custom INI_WORKSPACE_PATH.\n"
                        "To ensure removing when cleaning, make sure the "
                        "location is inside the _build* directory.")
                endif()
            endif()
            
            ####################################################################
            #Check sca standards argument                                      #
            ####################################################################
            if(NOT DEFINED ARG_INI_SCA_STANDARDS)
                set(INI_SCA_STANDARDS "MISRA_C_2012 + CERT_C + MISRA_CPP_2008 + AUTOSAR_CPP14")
            else()
                set(INI_SCA_STANDARDS ${ARG_INI_SCA_STANDARDS})
            endif()

            ####################################################################
            #Check ini project path                                            #
            ####################################################################
            if(NOT DEFINED ARG_INI_PROJECT_PATH)
                set(INI_PROJECT_PATH ${CMAKE_CURRENT_SOURCE_DIR})
            elseif(EXISTS ${ARG_INI_PROJECT_PATH})
                set(INI_PROJECT_PATH ${ARG_INI_PROJECT_PATH})
            else()
                message(WARNING "Supplied project path does not exist. "
                    "Using default."
                )
                set(INI_PROJECT_PATH ${CMAKE_CURRENT_SOURCE_DIR})
            endif()

            ####################################################################
            #Check source files argument                                       #
            ####################################################################
            if(NOT DEFINED ARG_INI_SOURCE_FILES)
                if(${VERBOSE} STREQUAL "True")
                    message(STATUS "Using sources of provided target")
                endif()
                get_property(INI_SOURCE_FILES TARGET ${ARG_TARGET_NAME}
                    PROPERTY SOURCES
                )

                if(NOT "${INI_SOURCE_FILES}" STREQUAL "")
                    ############################################################
                    #Replace CMake style with CodeGuide/Windows specifics      #
                    ############################################################
                    string(REPLACE ";" "," INI_SOURCE_FILES
                        "${INI_SOURCE_FILES}")
                    string(REPLACE "/" "\\" INI_SOURCE_FILES
                        "${INI_SOURCE_FILES}")
                else()
                    message(WARNING "The given target does not appear to "
                        "have source files. This run could fail.\n"
                        "Source files variable will remain empty."
                    )
                endif()
            else()
                ################################################################
                #Source files have been provided.                              #
                #Replacing CMake list separator for CodeGuide list separator   #
                #In case a CMake ";" separated list was used to pass them.     #
                #This is unlikely, since cmake will probably only pass the     #
                #first argument in such a case, but just to be sure...         #
                #                                                              #
                #Replaced content is directly stored in INI_SOURCE_FILES       #
                ################################################################
                string(REPLACE ";" "," INI_SOURCE_FILES
                    "${ARG_INI_SOURCE_FILES}")
            endif()

            ####################################################################
            #Check source folders argument                                     #
            #Replacing list separator again just to be sure                    #
            #Not exactly sure how this is correctly used in codeguide          #
            #Replaced content is directly stored in INI_SOURCE_COMPONENTS     #
            ####################################################################
            if(NOT DEFINED ARG_INI_SOURCE_COMPONENTS)
                set(INI_SOURCE_COMPONENTS "--")
            else()
                string(REPLACE ";" "," INI_SOURCE_COMPONENTS
                    "${ARG_INI_SOURCE_COMPONENTS}")
            endif()

            ####################################################################
            #Check project defines argument                                    #
            #Replacing list separator again just to be sure                    #
            #Replaced content is directly stored in INI_PROJECT_DEFINE         #
            ####################################################################
            if(NOT DEFINED ARG_INI_PROJECT_DEFINE)
                set(INI_PROJECT_DEFINE "--")
            else()
                string(REPLACE ";" "," INI_PROJECT_DEFINE
                    "${ARG_INI_PROJECT_DEFINE}")
            endif()

            ####################################################################
            #Check report type argument                                        #
            #lowercase reduces amount of checks needed                         #
            #Implementation is overkill in favor of future expansion of types  #
            ####################################################################
            if(DEFINED ARG_INI_REPORT_TYPE)
                string(TOLOWER ${ARG_INI_REPORT_TYPE} ARG_INI_REPORT_TYPE)
            endif()
            if(NOT DEFINED ARG_INI_REPORT_TYPE)
                set(INI_REPORT_TYPE EXCEL)
            elseif(${ARG_INI_REPORT_TYPE} STREQUAL "excel")
                set(INI_REPORT_TYPE EXCEL)
            else()
                message(WARNING "Invalid INI_REPORT_TYPE specified. "
                "Using Excel.")
                set(INI_REPORT_TYPE EXCEL)
            endif()
            ####################################################################
            #Finished parsing the INI_ arguments                               #
            ####################################################################
        endif()

        ########################################################################
        #Parse Report backup argument                                          #
        #This will be passed to the script running after compilation           #
        #Parsing and creating directory is not needed, will be done by the     #
        #script.                                                               #
        ########################################################################
        if(NOT DEFINED ARG_REPORT_BACKUP_LOCATION)
            set(REPORT_BACKUP_LOCATION
          "${CMAKE_CURRENT_SOURCE_DIR}\\report_backups\\\
CodeGuide_Report_${UNIQUE_SUFFIX}.xlsx")
        else()
            set(REPORT_BACKUP_LOCATION ${ARG_REPORT_BACKUP_LOCATION})
        endif()
        
        ########################################################################
        #Done parsing all arguments.                                           #
        #Print the arguments that were given                                   #
        #Print the arguments that were parsed and will be used                 #
        #Useful for finding out if errors occur in module or your code         #
        ########################################################################
        if(${VERBOSE} STREQUAL "True")
            message(STATUS "Given arguments:\n"
                "ARG_TARGET_NAME:            ${ARG_TARGET_NAME}\n"
                "ARG_USE_INI_FILE:           ${ARG_USE_INI_FILE}\n"
                "ARG_INI_SCA_STANDARDS:      ${ARG_INI_SCA_STANDARDS}\n"
                "ARG_INI_WORKSPACE_PATH:     ${ARG_INI_WORKSPACE_PATH}\n"
                "ARG_INI_PROJECT_PATH:       ${ARG_INI_PROJECT_PATH}\n"
                "ARG_INI_SOURCE_FILES:       ${ARG_INI_SOURCE_FILES}\n"
                "ARG_INI_SOURCE_COMPONENTS:  ${ARG_INI_SOURCE_COMPONENTS}\n"
                "ARG_INI_PROJECT_DEFINE:     ${ARG_INI_PROJECT_DEFINE}\n"
                "ARG_INI_REPORT_TYPE:        ${ARG_INI_REPORT_TYPE}\n"
                "ARG_REPORT_BACKUP_LOCATION: ${ARG_REPORT_BACKUP_LOCATION}\n"
                "ARG_VERBOSE:                ${ARG_VERBOSE}\n"
            )
            message(STATUS "Parsed arguments:\n"
                "TARGET_NAME:               ${ARG_TARGET_NAME}\n"
                "USE_INI_FILE:              ${USE_INI_FILE}\n"
                "INI_SCA_STANDARDS:         ${INI_SCA_STANDARDS}\n"
                "INI_WORKSPACE_PATH:        ${INI_WORKSPACE_PATH}\n"
                "INI_PROJECT_PATH:          ${INI_PROJECT_PATH}\n"
                "INI_SOURCE_FILES:          ${INI_SOURCE_FILES}\n"
                "INI_SOURCE_COMPONENTS:     ${INI_SOURCE_COMPONENTS}\n"
                "INI_PROJECT_DEFINE:        ${INI_PROJECT_DEFINE}\n"
                "INI_REPORT_TYPE:           ${INI_REPORT_TYPE}\n"
                "REPORT_BACKUP_LOCATION:    ${REPORT_BACKUP_LOCATION}\n"
                "UNIQUE_SUFFIX:             ${UNIQUE_SUFFIX}\n"
                "VERBOSE:                   ${VERBOSE}\n"
            )
        endif()

        ########################################################################
        #Set up extra target to call codeguide explicitly in a script          #
        #Pass arguments to the script                                          #
        #Copy the script to binary dir before running just to be in a safe     #
        #environment                                                           #
        #NOTE: make gen-codeguide_${ARG_TARGET_NAME} will build everytime, as CMake#
        #always considers custom targets out of date.                          #
        #                                                                      #
        #Sca standards still uses the old way to pass args as to not break it  #
        ########################################################################
        set(POST_BUILD_SCRIPT_LOCATION
            ${CMAKE_BINARY_DIR}\\_gen\\sca\\vrteb_run_codeguide.cmake
        )
        set(POST_BUILD_SCRIPT_ARGS "${USE_INI_FILE}" "${INI_WORKSPACE_PATH}"
            "${INI_PROJECT_PATH}" "${INI_SOURCE_FILES}"
            "${INI_SOURCE_COMPONENTS}" "${INI_PROJECT_DEFINE}"
            "${INI_REPORT_TYPE}" "${REPORT_BACKUP_LOCATION}"
            "${UNIQUE_SUFFIX}" "${CMAKE_PARENT_LIST_FILE}"
            "$ENV{VRTEB_CODEGUIDE_HOME}" "${INI_SCA_STANDARDS}" "${VERBOSE}"
        )

        file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}\\_gen\\sca)
        get_filename_component(script_file "${CMAKE_CURRENT_FUNCTION_LIST_DIR}\\..\\scripts\\vrteb_run_codeguide.cmake" ABSOLUTE)
        configure_file(${script_file} ${POST_BUILD_SCRIPT_LOCATION} COPYONLY)

		# Log the CodeGuiude tool command used during the build. #
		vrteb_command_logger(TOOL_NAME "CodeGuide" COMMAND ${CMAKE_COMMAND} -DcontinueOnError="${VRTEB_CONTINUE_ON_ERROR}" -P ${POST_BUILD_SCRIPT_LOCATION} ${POST_BUILD_SCRIPT_ARGS})
        
        add_custom_target(gen-codeguide_${UNIQUE_SUFFIX} ${EXEC_SCOPE}
            DEPENDS ${ARG_TARGET_NAME};move_dependency_files_${UNIQUE_SUFFIX}
            COMMAND ${CMAKE_COMMAND}
            -DcontinueOnError="${VRTEB_CONTINUE_ON_ERROR}"
            -P ${POST_BUILD_SCRIPT_LOCATION} ${POST_BUILD_SCRIPT_ARGS}            
            COMMENT "Calling the CodeGuide script."
            USES_TERMINAL
            VERBATIM
        )
        ########################################################################
        #Gather list of .d files relevant for the current run.                 #
        #Priorities for gathering .d files into a list:                        #
        #                                                                      #
        #1.INI_SOURCE_FILES.                                                   #
        #If INI_SOURCE_FILES is provided, use those and add o.d                #
        #                                                                      #
        #2.CodeGuide.ini SourcePath                                            #
        #If a CodeGuide.ini is provided, use the sources listed                #
        #under "SourcePath=" and add o.d                                       #
        ########################################################################

        ########################################################################
        #Case no ini was provided                                              #
        #Replacing , with ; is done to be able to use CMake's foreach          #
        ########################################################################
        if(NOT ${INI_SOURCE_FILES} STREQUAL "--")
            set(_intermediate_DEP_FILES_TO_MOVE ${INI_SOURCE_FILES})
            string(REPLACE "," ";" _intermediate_DEP_FILES_TO_MOVE
                "${_intermediate_DEP_FILES_TO_MOVE}")
            foreach(INI_SRC_FILE IN LISTS _intermediate_DEP_FILES_TO_MOVE)
                get_filename_component(INI_SRC_FILE_NAME ${INI_SRC_FILE} NAME)
                list(APPEND DEP_FILES_TO_MOVE ${INI_SRC_FILE_NAME}.o.d)
            endforeach(INI_SRC_FILE)
            string(REPLACE ";" "," DEP_FILES_TO_MOVE "${DEP_FILES_TO_MOVE}")
            unset(_intermediate_DEP_FILES_TO_MOVE)
            if(${VERBOSE} STREQUAL "True")
                message(STATUS "Using source files from function or "
                    "from target to list expected .d files:\n"
                    "${DEP_FILES_TO_MOVE}")
            endif()
        ########################################################################
        #Case ini was provided. (exists is already checked when variable is set#
        #Replacing , with ; is done to be able to use CMake's foreach          #
        #                                                                      #
        #Note: "8" is the position to start substringing (after SourcePath=)   #
        #-1 is rest of string                                                  #
        ########################################################################
        elseif(NOT ${USE_INI_FILE} STREQUAL "--")
            file(STRINGS ${USE_INI_FILE} SOURCE_LINE_FROM_INI
                REGEX "SourcePath=")
            string(SUBSTRING ${SOURCE_LINE_FROM_INI} 11 -1 SOURCES_FROM_INI)

            if(NOT "${SOURCES_FROM_INI}" STREQUAL "")
                set(_intermediate_DEP_FILES_TO_MOVE ${SOURCES_FROM_INI})
                string(REPLACE "," ";" _intermediate_DEP_FILES_TO_MOVE
                    "${_intermediate_DEP_FILES_TO_MOVE}")
                foreach(INI_SRC_FILE IN LISTS _intermediate_DEP_FILES_TO_MOVE)
                    get_filename_component(INI_SRC_FILE_NAME ${INI_SRC_FILE}
                        NAME)
                    list(APPEND DEP_FILES_TO_MOVE ${INI_SRC_FILE_NAME}.o.d)
                endforeach(INI_SRC_FILE)
                string(REPLACE ";" "," DEP_FILES_TO_MOVE "${DEP_FILES_TO_MOVE}")
                unset(_intermediate_DEP_FILES_TO_MOVE)
                if(${VERBOSE} STREQUAL "True")
                    message(STATUS "Using source files of provided .ini "
                    "to gather a list of expected dependency files:\n"
                    "${DEP_FILES_TO_MOVE}")
                endif()
            else()
                message(FATAL_ERROR "No source files listed in specified "
                    ".ini. Unable to copy correct .d files")
            endif()
        else()
            message(FATAL_ERROR "Could not detect sources variable or "
                "SourcePath= in ini to generate expected .d file list")
        endif()

        ########################################################################
        #Adding a custom command to move dependency files to expected folder:  #
        #$ENV{VRTEB_CURRENT_BUILD_DIR}\\depfiles_${UNIQUE_SUFFIX}                #
        #                                                                      #
        #This folder is also added to make clean files which might not be      #
        #needed because of vrteb but is still done for compatibility reasons   #
        ########################################################################
        set(COPY_DESTINATION
            ${CMAKE_BINARY_DIR}\\_gen\\sca\\depfiles_${UNIQUE_SUFFIX})
        set_property(DIRECTORY PROPERTY ADDITIONAL_MAKE_CLEAN_FILES
            ${COPY_DESTINATION}
        )

        ########################################################################
        #Move dependency files to a target specific folder. This has no effect #
        #on running CodeGuide but it is the clean way to do it.                #
        #                                                                      #
        #Since this custom target always runs, it will not cause FATAL_ERROR   #
        #instead it will use warnings in order to not interrupt builds that do #
        #not use it.                                                           #
        #                                                                      #
        #Note: using a custom target here means the provided arg_target_name   #
        #could possibly also be a custom target again.                         #
        ########################################################################

        get_filename_component(script_file "${CMAKE_CURRENT_FUNCTION_LIST_DIR}\\..\\scripts\\vrteb_move_depfiles.cmake" ABSOLUTE)
        configure_file(
            ${script_file}
            ${CMAKE_BINARY_DIR}\\_gen\\sca\\vrteb_move_depfiles.cmake COPYONLY
        )

        add_custom_target(
            move_dependency_files_${UNIQUE_SUFFIX} ALL
            DEPENDS ${ARG_TARGET_NAME}
            COMMAND ${CMAKE_COMMAND}
            -DcheckDepFiles=${DEP_FILES_TO_MOVE}
            -DcopyDestination=${COPY_DESTINATION}
            -P ${CMAKE_BINARY_DIR}\\_gen\\sca\\vrteb_move_depfiles.cmake
            COMMENT "Triggering move of dependency files for ${TARGET_NAME}"
            USES_TERMINAL
            VERBATIM
        )
   
        ########################################################################
        #Copy make_codeguide.in to build and make it .bat                      #
        #This is a script that allows building all gen-codeguide targets       #
        #                                                                      #
        #Note: Running CodeGuide for every target can take a lot of time.      #
        #To cover all files, prefer running it on some target, but             #
        #supplying this module with all .cpp files in INI_SOURCE_FILES.        #
        ########################################################################
        #configure_file(${CMAKE_CURRENT_SOURCE_DIR}\\make_codeguide.in
        #    $ENV{VRTEB_CURRENT_BUILD_DIR}\\make_codeguide.bat COPYONLY)

        #TODO: if needed generate this script.
        #for /f "usebackq tokens=2" %%i in (`mingw32-make help ^| findstr gen-codeguide_`) do mingw32-make %%i

        ########################################################################
        #Modify CMake back to how they were.                                   #
        ########################################################################
        string(REPLACE "\\" "/" CMAKE_CURRENT_SOURCE_DIR
            ${CMAKE_CURRENT_SOURCE_DIR})
        string(REPLACE "\\" "/" CMAKE_CURRENT_BINARY_DIR
            ${CMAKE_CURRENT_BINARY_DIR})
    else()
        message(WARNING "CodeGuide is only supported on Windows. Returning.")
        return()
    endif()
    if(${VERBOSE} STREQUAL "True")
        message("---------- END VERBOSE OUTPUT OF THIS RUN -----------")
    endif()

endfunction(vrteb_prepare_codeguide)





################################################################################
#vrteb_prepare_codeguide2()                                                    #
#------------------------------------------------------------------------------#
#This function prepares the build system to create a static code analysis      #
#report by running the CodeGuide 2.0.0 tool.                                   #
#It adds the make target "gen-codeguide_<arg_target_name>" to be built with    #
#"make gen-codeguide2".                                                        #
#                                                                              #
#In contrast to its sibling function, this one does not allow the user to      #
#specify a target, as the preparation is always done based on the current build#
#                                                                              #
#As CodeGuide2.0.0 has to be run in a second vrteb call, this function does    #
#not need an exec script. However, it will be impossible to determine if the   #
#XML file has been written during this function                                #
#Explanation: the xml is written in a vrteb post build step. CMake can never   #
#act after the postprocessor.                                                  #
#                                                                              #
#=====================                                                         #
#                                                                              #
#This function has an alternative mode that will only create the CodeGuide ini #
#file that is required for calling CodeGuide2. By spefifying the option        #
#CREATE_INI_MODE the function create the ini file during build time. Since the #
#XML file is not required for creating the ini file, this can happen during    #
#build time. in this mode a TARGET_NAME is required to depend on.              #
#                                                                              #
#------------------------------------------------------------------------------#
#Mandatory parameters:                                                         #
#=====================                                                         #
#                                                                              #
# -  None                                                                      #
#                                                                              #
#Optional parameters:                                                          #
#====================                                                          #
#                                                                              #
# - INI_CODEGUIDE_VERSION                                                      #
#    default: 2020.1.0	                                                       #
#                                                                              #
# - INI_BU_NAME                : Business unit name. (PS-EC, CAP-SST)          #
#    default: CAP-SST                                                          #
#                                                                              #
# - INI_WORKSPACE_PATH         : CodeGuide workspace location.                 #
#    default: $ENV{VRTEB_CURRENT_GEN_DIR}\sca\codeguide_workspace              #
#                                                                              #
# - INI_SCA_STANDARDS          : List of comma seperated analysis standards to #
#                                be executed as comma.                         #
#                                                                              #
#    default: "ASTREE:C:MISRA_2012,ASTREE:C:CERT,ASTREE:CPP:MISRA_2008,        #
#              ASTREE:CPP:AUTOSAR_2014"                                        #
#                                                                              #
# - INI_PROJECT_PATH           : Path to project to run CodeGuide on.          #
#    default: ${CMAKE_SOURCE_DIR}                                              #
#                                                                              #
# - INI_SOURCE_FILE_LIST_PATH  : Source file list path containing files to be  #
#    default: "--"               analysed (Absolute path).                     #
#                                                                              #
# - INI_SOURCE_COMPONENTS      : List of source folders separated by ",".      # 
#    default: "--"                                                             # 
#                                                                              #
# - INI_COMPONENT_IDS          : Component ID that needs to be displayed in    #
#    default: "--"               overview sheet                                #
#                                                                              #
#                                                                              #
# - INI_EXCLUDE_FILE_LIST_PATH : File list-containing files, which needs to be #
#    default: "--"               excluded from the analysis (Absolute path).   #
#                                                                              #
# - INI_DEFINES                : List of comma seperated project defines       #
#    default: "--"                                                             #
#                                                                              #
# - INI_ULF_PATH               : Path where the ULF file to be placed          #
#    default: "--"                                                             #
#                                                                              #
# - INI_REPORT_TYPES           : Format of the report to be generated.         #  
#    default: EXCEL              Currently only EXCEL is supported             #           
#                                                                              #
# - INI_REPORT_PATH            : Format of the report to be generated.         #  
#    default: "--"               Currently only EXCEL is supported             #           
#                                                                              #
# - USE_INI_FILE               : Provide a CodeGuide.ini file.                 #
#    default: "--"               Can use @CMAKE_VARIABLES@.                    #
#                                                                              #
#                              Note: Specifying this option will set all other #
#                                    INI_ options to "--".                     #
#                                    If not specified, an .ini fille will be   #
#                                    generated.                                # 
#                                                                              #
# - REPORT_BACKUP_LOCATION     : Report copy to be created.                    #
#    default: ${CMAKE_CURRENT_SOURCE_DIR}\report_backups\                      #
#             CodeGuide_Report_${ARG_TARGET_NAME}.xlsx                         #
#                                                                              #
#                              Note : Not supported in CREATE_INI_MODE         #
#                                                                              #
#                                                                              #
# - BUILD_ARTIFACT_XML         : Provide the path to the Build Artifact XML    #
#    default: "--"                                                             #
#                              Note: Codeguide2 does currently not support     #
#                                   specifying the build artifact xml.         #
#                                                                              #
# - CREATE_INI_MODE            : Option that will only create the codeguid2    #
#                                ini at build time.                            #
#                                                                              #
# - TARGET_NAME                : Target to depend on in CREATE_INI_MODE        #
#                                                                              #
#                              Note : Only supported in CREATE_INI_MODE        #
#                                                                              #
#                                                                              #
# - VERBOSE                    : print additional status messages              #
#     default: False                                                           #
#                                                                              #
#                                                                              #
#------------------------------------------------------------------------------#
#Notes:                                                                        #
#=====                                                                         #
# this function was developed based of the interface of CodeGuide 2020.1.0     #
#                                                                              #
# When supplying a CMake list, do this first:                                  #
# string(REPLACE ";" "," VAR "${VAR}")                                         #
# as codeguide uses "," as separator.                                          #
# Also allows passing a list to a non-multivalue argument.                     #
#                                                                              #
# "--" as default value is used to have defined variables, as the script call  #
# uses positional arguments. "" will be ignored as an argument by cmake.       #
#                                                                              #
################################################################################
function(vrteb_prepare_codeguide2)


    ############################################################################
    #Parse the arguments. Note that VERBOSE is now used as an option.          #
    ############################################################################
    cmake_parse_arguments(ARG "CREATE_INI_MODE" "INI_CODEGUIDE_VERSION;INI_BU_NAME;INI_WORKSPACE_PATH;\
INI_SCA_STANDARDS;INI_PROJECT_PATH;INI_SOURCE_FILE_LIST_PATH;INI_SOURCE_COMPONENTS;\
INI_COMPONENT_IDS;INI_EXCLUDE_FILE_LIST_PATH;INI_DEFINES;INI_ULF_PATH;\
INI_REPORT_TYPES;INI_REPORT_PATH;INI_TARGET;USE_INI_FILE;REPORT_BACKUP_LOCATION;BUILD_ARTIFACT_XML;\
TARGET_NAME;VERBOSE" "" ${ARGN}
    )


        ########################################################################
        #Lowercase reduces amount of checks needed                             #
        ########################################################################
        if(DEFINED ARG_VERBOSE)
            STRING(TOLOWER ${ARG_VERBOSE} ARG_VERBOSE)
        endif()

        ########################################################################
        #Check Verbose argument and set default value if needed                #
        #Also check if defined to prevent crashing                             #
        ########################################################################
        if(NOT DEFINED ARG_VERBOSE)
            set(VERBOSE "False")
        elseif(${ARG_VERBOSE} MATCHES "true" OR ${ARG_VERBOSE} MATCHES "yes"
                OR ${ARG_VERBOSE} MATCHES "1")
            set(VERBOSE "True")
            message("---------- BEGIN VERBOSE OUTPUT OF THIS RUN ----------")
        else()
            set(VERBOSE "False")
        endif()
        
       
        ####################################################################
        #Parse ini only mode argument                                      #
        #                                                                  #
        ####################################################################
        if(ARG_CREATE_INI_MODE)
            set(CREATE_INI_MODE "True")
        else()
            set(CREATE_INI_MODE "False")
        endif()
        
    
        ########################################################################
        #Check that in CREATE_INI_MODE the provided target is an actual        #
        #CMake target                                                          #
        ########################################################################
        if("${CREATE_INI_MODE}" STREQUAL "True")
            if(NOT DEFINED ARG_TARGET_NAME)
                message(FATAL_ERROR "You need to specify a valid target with "
                    "TARGET_NAME in CREATE_INI_MODE.")
            endif()
            if(NOT TARGET ${ARG_TARGET_NAME})
                    message(FATAL_ERROR "Target name: ${ARG_TARGET_NAME} could not be "
                        "confirmed as an actual target ... \n"
                        "You need to specify a valid target with ARG_TARGET_NAME."
                    )
            endif()
        endif()
        set(TARGET_NAME ${ARG_TARGET_NAME})
    
    
        ############################################################################
        #We check if the xml file exists. If it does not: advise next steps        #
        #The location of the file has been decided based on the folder structure by#
        #Vrteb                                                                     #
        #                                                                          #
        #We need to cut the qnx out of ${arch} to fit the agreed naming scheme     #
        ############################################################################
        if(${arch} MATCHES "aarch64")
            set(BUILD_STATUS_XML_FILE ${CMAKE_BINARY_DIR}/_gen/swb/sca/qcc_aarch64_sca.xml)
        elseif(${arch} MATCHES "x86_64")
            set(BUILD_STATUS_XML_FILE ${CMAKE_BINARY_DIR}/_gen/swb/sca/qcc_x86_64_sca.xml)
        else()
            message(FATAL_ERROR "Could not determine the architecture!")
        endif()


        ########################################################################
        #Check ini file argument                                               #
        #If ini file is provided, ignore other INI_ arguments                  #
        ########################################################################
        if(DEFINED ARG_USE_INI_FILE)
            if(EXISTS ${ARG_USE_INI_FILE})
                set(USE_INI_FILE ${ARG_USE_INI_FILE})
                ################################################################
                #Define variables as empty to ensure positional values of args #
                ################################################################
                set(INI_CODEGUIDE_VERSION "--")
                set(INI_BU_NAME "--")
                set(INI_WORKSPACE_PATH "--")
                set(INI_SCA_STANDARDS "--")
                set(INI_PROJECT_PATH "--")
                set(INI_SOURCE_FILE_LIST_PATH "--")
                set(INI_SOURCE_COMPONENTS "--")
                set(INI_COMPONENT_IDS "--")
                set(INI_EXCLUDE_FILE_LIST_PATH "--")
                set(INI_DEFINES "--")
                set(INI_ULF_PATH "--")
                set(INI_REPORT_TYPES "--")
                set(INI_REPORT_PATH "--")
                set(INI_TARGET "--")
            else()
                message(WARNING "Given USE_INI_FILE does not exist. "
                    "Will generate one.")
            endif()
        endif()


        ########################################################################
        #No input ini. Use provided INI_ parameters                            #
        ########################################################################
        if(NOT DEFINED USE_INI_FILE)
            set(USE_INI_FILE "--")

            if(${VERBOSE} STREQUAL "True")
                message(STATUS "Going to generate a CodeGuide.ini. "
                    "Parsing INI_ arguments now.")
            endif()

            ####################################################################
            #Check codeguide version argument                                  #
            ####################################################################
            if(NOT DEFINED ARG_INI_CODEGUIDE_VERSION)
                set(INI_CODEGUIDE_VERSION "2020.2.0")
            else()
                set(INI_CODEGUIDE_VERSION ${ARG_INI_CODEGUIDE_VERSION})
            endif()

            ####################################################################
            #Check BU name argument                                            #
            ####################################################################
            if(NOT DEFINED ARG_INI_BU_NAME)
                set(INI_BU_NAME "CAP-SST")
            else()
                set(INI_BU_NAME ${ARG_INI_BU_NAME})
            endif()

            ####################################################################
            #Check ini workspace argument. Set default if needed               #
            ####################################################################
            if(NOT DEFINED ARG_INI_WORKSPACE_PATH)
                set(INI_WORKSPACE_PATH "${CMAKE_BINARY_DIR}/_gen/sca/codeguide2_workspace")        
            else()
                set(INI_WORKSPACE_PATH ${ARG_INI_WORKSPACE_PATH})
                if(${VERBOSE} STREQUAL "True")
                    message(STATUS "Using custom INI_WORKSPACE_PATH.\n"
                        "To ensure removing when cleaning, make sure the "
                        "location is inside the _build* directory.")
                endif()
            endif()
            
            ####################################################################
            #Check sca standards argument                                      #
            ####################################################################
            if(NOT DEFINED ARG_INI_SCA_STANDARDS)
                set(INI_SCA_STANDARDS "ASTREE:C:MISRA_2012,ASTREE:C:CERT,ASTREE:CPP:MISRA_2008,ASTREE:CPP:AUTOSAR_2014")
            else()
                set(INI_SCA_STANDARDS ${ARG_INI_SCA_STANDARDS})
            endif()

            ####################################################################
            #Check ini project path                                            #
            ####################################################################
            if(NOT DEFINED ARG_INI_PROJECT_PATH)
                set(INI_PROJECT_PATH ${CMAKE_SOURCE_DIR})
            elseif(EXISTS ${ARG_INI_PROJECT_PATH})
                set(INI_PROJECT_PATH ${ARG_INI_PROJECT_PATH})
            else()
                message(WARNING "Supplied project path does not exist. "
                    "Using default."
                )
                set(INI_PROJECT_PATH ${CMAKE_SOURCE_DIR})
            endif()

            ####################################################################
            #Check source file list path                                       #
            ####################################################################
            if(NOT DEFINED ARG_INI_SOURCE_FILE_LIST_PATH)
                set(INI_SOURCE_FILE_LIST_PATH "--")
            elseif(EXISTS ${ARG_INI_SOURCE_FILE_LIST_PATH})
                set(INI_SOURCE_FILE_LIST_PATH ${ARG_INI_SOURCE_FILE_LIST_PATH})
            else()
                message(WARNING "Supplied source file list path does not exist. "
                    "Using default."
                )
                set(INI_SOURCE_FILE_LIST_PATH "--")
            endif()

            ####################################################################
            #Check source components argument                                  #
            #Replacing list separator again just to be sure                    #
            ####################################################################
            if(NOT DEFINED ARG_INI_SOURCE_COMPONENTS)
                set(INI_SOURCE_COMPONENTS "--")
            else()
                string(REPLACE ";" "," INI_SOURCE_COMPONENTS
                    "${ARG_INI_SOURCE_COMPONENTS}")
            endif()

            ####################################################################
            #Check component ids argument                                      #
            #Replacing list separator again just to be sure                    #
            ####################################################################
            if(NOT DEFINED ARG_INI_COMPONENT_IDS)
                set(INI_COMPONENT_IDS "--")
            else()
                string(REPLACE ";" "," INI_COMPONENT_IDS
                    "${ARG_INI_COMPONENT_IDS}")
            endif()

            ####################################################################
            #Check exclude file list path argument                             #
            #Replacing list separator again just to be sure                    #
            ####################################################################
            if(NOT DEFINED ARG_INI_EXCLUDE_FILE_LIST_PATH)
                set(INI_EXCLUDE_FILE_LIST_PATH "--")
            else()
                string(REPLACE ";" "," INI_EXCLUDE_FILE_LIST_PATH
                    "${ARG_INI_EXCLUDE_FILE_LIST_PATH}")
            endif()

            ####################################################################
            #Check defines argument                                            #
            #Replacing list separator again just to be sure                    #
            #Replaced content is directly stored in INI_PROJECT_DEFINE         #
            ####################################################################
            if(NOT DEFINED ARG_INI_DEFINES)
                set(INI_DEFINES "--")
            else()
                string(REPLACE ";" "," INI_DEFINES
                    "${ARG_INI_DEFINES}")
            endif()

            ####################################################################
            #Check ulf path argument                                           #
            #Replacing list separator again just to be sure                    #
            ####################################################################
            if(NOT DEFINED ARG_INI_ULF_PATH)
                set(INI_ULF_PATH "--")
            else()
                set(INI_ULF_PATH "${ARG_INI_ULF_PATH}")
            endif()

            ####################################################################
            #Check report type argument                                        #
            #Replacing list separator again just to be sure                    #
            ####################################################################
            if(NOT DEFINED ARG_INI_REPORT_TYPES)
                set(INI_REPORT_TYPES "EXCEL")
            else()
                string(REPLACE ";" "," INI_REPORT_TYPES
                    "${ARG_INI_REPORT_TYPES}")
            endif()
            
            ####################################################################
            #Check report path argument                                        #
            #                                                                  #
            ####################################################################
            if(NOT DEFINED ARG_INI_REPORT_PATH)
                set(INI_REPORT_PATH "--")
            elseif(EXISTS ${ARG_INI_REPORT_PATH})
                set(INI_REPORT_PATH ${ARG_INI_REPORT_PATH})
            else()
                message(WARNING "Supplied report path does not exist. "
                    "Using default."
                )
                set(INI_REPORT_PATH "--")
            endif()
                     
            ####################################################################
            #Check target argument                                             #
            #                                                                  #
            ####################################################################
            if(NOT DEFINED ARG_INI_TARGET)
                set(INI_TARGET "--")
            else()
                set(INI_TARGET "${ARG_INI_TARGET}")
            endif()
                     
                                 
            ####################################################################
            #Finished parsing the INI_ arguments                               #
            ####################################################################
        endif()


        ########################################################################
        #Parse Report backup argument                                          #
        #This will be passed to the script running after compilation           #
        #Parsing and creating directory is not needed, will be done by the     #
        #script.                                                               #
        ########################################################################
        if(NOT DEFINED ARG_REPORT_BACKUP_LOCATION)
            set(REPORT_BACKUP_LOCATION "--")
        else()
            set(REPORT_BACKUP_LOCATION ${ARG_REPORT_BACKUP_LOCATION})
        endif()


        ####################################################################
        #Parse build artifact xml argument                                 #
        #                                                                  #
        ####################################################################
        if(NOT DEFINED ARG_BUILD_ARTIFACT_XML)
            set(BUILD_ARTIFACT_XML "--")
        else()
            set(BUILD_ARTIFACT_XML "${ARG_BUILD_ARTIFACT_XML}")
        endif()


        ########################################################################
        #Done parsing all arguments.                                           #
        #Print the arguments that were given                                   #
        #Print the arguments that were parsed and will be used                 #
        #Useful for finding out if errors occur in module or your code         #
        ########################################################################
        if(${VERBOSE} STREQUAL "True")
            message(STATUS "Given arguments:\n"
                "ARG_INI_CODEGUIDE_VERSION:         ${ARG_INI_CODEGUIDE_VERSION}\n"
                "ARG_INI_BU_NAME:                   ${ARG_INI_BU_NAME}\n"
                "ARG_INI_WORKSPACE_PATH:            ${ARG_INI_WORKSPACE_PATH}\n"
                "ARG_INI_SCA_STANDARDS:             ${ARG_INI_SCA_STANDARDS}\n"
                "ARG_INI_PROJECT_PATH:              ${ARG_INI_PROJECT_PATH}\n"
                "ARG_INI_SOURCE_FILE_LIST_PATH:     ${ARG_INI_SOURCE_FILE_LIST_PATH}\n"
                "ARG_INI_SOURCE_COMPONENTS:         ${ARG_INI_SOURCE_COMPONENTS}\n"
                "ARG_INI_COMPONENT_IDS:             ${ARG_INI_COMPONENT_IDS}\n"
                "ARG_INI_EXCLUDE_FILE_LIST_PATH:    ${ARG_INI_EXCLUDE_FILE_LIST_PATH}\n"
                "ARG_INI_DEFINES:                   ${ARG_INI_DEFINES}\n"
                "ARG_INI_ULF_PATH:                  ${ARG_INI_ULF_PATH}\n"
                "ARG_INI_REPORT_TYPES:              ${ARG_INI_REPORT_TYPES}\n"
                "ARG_INI_REPORT_PATH:               ${ARG_INI_REPORT_PATH}\n"
                "ARG_INI_TARGET:                    ${ARG_INI_TARGET}\n"
                "ARG_USE_INI_FILE:                  ${ARG_USE_INI_FILE}\n"
                "ARG_REPORT_BACKUP_LOCATION:        ${ARG_REPORT_BACKUP_LOCATION}\n"
                "ARG_BUILD_ARTIFACT_XML:            ${ARG_BUILD_ARTIFACT_XML}\n"                              
                "ARG_CREATE_INI_MODE:               ${ARG_CREATE_INI_MODE}\n"                              
                "ARG_TARGET_NAME:                   ${ARG_TARGET_NAME}\n"                              
                "ARG_VERBOSE:                       ${ARG_VERBOSE}\n"
            )
            message(STATUS "Parsed arguments:\n"
                "INI_CODEGUIDE_VERSION:         ${INI_CODEGUIDE_VERSION}\n"
                "INI_BU_NAME:                   ${INI_BU_NAME}\n"
                "INI_WORKSPACE_PATH:            ${INI_WORKSPACE_PATH}\n"
                "INI_SCA_STANDARDS:             ${INI_SCA_STANDARDS}\n"
                "INI_PROJECT_PATH:              ${INI_PROJECT_PATH}\n"
                "INI_SOURCE_FILE_LIST_PATH:     ${INI_SOURCE_FILE_LIST_PATH}\n"
                "INI_SOURCE_COMPONENTS:         ${INI_SOURCE_COMPONENTS}\n"
                "INI_COMPONENT_IDS:             ${INI_COMPONENT_IDS}\n"
                "INI_EXCLUDE_FILE_LIST_PATH:    ${INI_EXCLUDE_FILE_LIST_PATH}\n"
                "INI_DEFINES:                   ${INI_DEFINES}\n"
                "INI_ULF_PATH:                  ${INI_ULF_PATH}\n"
                "INI_REPORT_TYPES:              ${INI_REPORT_TYPES}\n"
                "INI_REPORT_PATH:               ${INI_REPORT_PATH}\n"               
                "INI_Target:                    ${INI_TARGET}\n"               
                "USE_INI_FILE:                  ${USE_INI_FILE}\n"
                "REPORT_BACKUP_LOCATION:        ${REPORT_BACKUP_LOCATION}\n"
                "BUILD_ARTIFACT_XML:            ${BUILD_ARTIFACT_XML}\n"                              
                "CREATE_INI_MODE:               ${CREATE_INI_MODE}\n"                              
                "TARGET_NAME:                   ${TARGET_NAME}\n"                              
                "VERBOSE:                       ${VERBOSE}\n"
            )
        endif()

        ########################################################################
        #Set up extra gen-codeguide2 target to call codeguide explicitly in a 
        #script. 
        #Pass arguments to the script                                          #
        #Copy the script to binary dir before running just to be in a safe     #
        #environment                                                           #
        ########################################################################
        set(POST_BUILD_SCRIPT_LOCATION
            $ENV{VRTEB_CURRENT_GEN_DIR}/sca/vrteb_run_codeguide2.cmake
        )
        set(POST_BUILD_SCRIPT_ARGS "${USE_INI_FILE}" "${INI_CODEGUIDE_VERSION}" 
            "${INI_BU_NAME}" "${INI_WORKSPACE_PATH}" 
            "${INI_SCA_STANDARDS}" "${INI_PROJECT_PATH}" 
            "${INI_SOURCE_FILE_LIST_PATH}"  "${INI_SOURCE_COMPONENTS}" 
            "${INI_COMPONENT_IDS}" "${INI_EXCLUDE_FILE_LIST_PATH}" "${INI_DEFINES}" 
            "${INI_ULF_PATH}" "${INI_REPORT_TYPES}"
            "${INI_REPORT_PATH}" "${INI_TARGET}"           
            "${REPORT_BACKUP_LOCATION}" "${BUILD_ARTIFACT_XML}" 
            "${CMAKE_PARENT_LIST_FILE}" "$ENV{VRTEB_CODEGUIDE_HOME}" 
            "${CREATE_INI_MODE}" "${VERBOSE}"
        )

        file(MAKE_DIRECTORY $ENV{VRTEB_CURRENT_GEN_DIR}/sca)
        get_filename_component(script_file "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../scripts/vrteb_run_codeguide2.cmake" ABSOLUTE)
        configure_file(
            ${script_file}
            ${POST_BUILD_SCRIPT_LOCATION} COPYONLY
        )


        if("${CREATE_INI_MODE}" STREQUAL "False")
        	# Log the CodeGuiude tool command used during the build. #
        	vrteb_command_logger(TOOL_NAME "CodeGuide" COMMAND ${CMAKE_COMMAND} -DCONTINUE_ON_ERROR="${VRTEB_CONTINUE_ON_ERROR}" -P ${POST_BUILD_SCRIPT_LOCATION} ${POST_BUILD_SCRIPT_ARGS})
            
            add_custom_target(gen-codeguide2
                COMMAND ${CMAKE_COMMAND}
                    -DCONTINUE_ON_ERROR="${VRTEB_CONTINUE_ON_ERROR}"
                    -P ${POST_BUILD_SCRIPT_LOCATION} ${POST_BUILD_SCRIPT_ARGS}
                COMMENT
                    "Running codeguide2"
                USES_TERMINAL
                VERBATIM
            )
            
        else()
        	# Log the CodeGuiude tool command used during the build. #
          	vrteb_command_logger(TOOL_NAME "CodeGuide" COMMAND ${CMAKE_COMMAND} -DCONTINUE_ON_ERROR="${VRTEB_CONTINUE_ON_ERROR}" -P ${POST_BUILD_SCRIPT_LOCATION} ${POST_BUILD_SCRIPT_ARGS})
            
            add_custom_command(
                TARGET ${TARGET_NAME}
                COMMAND ${CMAKE_COMMAND}
                    -DCONTINUE_ON_ERROR="${VRTEB_CONTINUE_ON_ERROR}"
                    -P ${POST_BUILD_SCRIPT_LOCATION} ${POST_BUILD_SCRIPT_ARGS}
                COMMENT
                    "Creating codeguide2 ini"
                USES_TERMINAL
                VERBATIM
            )
        endif()

    if(${VERBOSE} STREQUAL "True")
        message("---------- END VERBOSE OUTPUT OF THIS RUN -----------")
    endif()

endfunction(vrteb_prepare_codeguide2)
