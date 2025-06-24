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
#NOTE: vrteb_run_codeguide.cmake supports CodeGuide_1.0.0                      #
#------------------------------------------------------------------------------#
#This script is intended to be called by the module vrteb_prepare_codeguide    #
#It will therefore not run many sanity checks, it is expected that those       #
#have been run in vrteb_prepare_codeguide                                      #
#                                                                              #
#It takes the following arguments (Position sensitive):                        #
# CMAKE_ARGV4                            : CodeGuide.ini file                  #
# CMAKE_ARGV5                            : .ini Workspace path                 #
# CMAKE_ARGV6                            : .ini Project path                   #
# CMAKE_ARGV7                            : .ini Source files                   #
# CMAKE_ARGV8                            : .ini Source folder name             #
# CMAKE_ARGV9                            : .ini Project defines                #
# CMAKE_ARGV10                           : .ini Report type                    #
# CMAKE_ARGV11                           : Backup report location              #
# CMAKE_ARGV12                           : Generated id for current target     #
# CMAKE_ARGV13                           : ${CMAKE_PARENT_LIST_FILE}           #
# CMAKE_ARGV14                           : VRTEB_CODEGUIDE_HOME Variable       #
# CMAKE_ARGV15                           : SCA Standards                       #
# CMAKE_ARGV${CMAKE_ARGC} (last argument): Verbosity                           #
#                                                                              #
#The tasks of this script are:                                                 #
# * Generate a CodeGuide.ini if no ini is provided                             #
#                                                                              #
# * Run CodeGuide and give feedback about its exit code                        #
#                                                                              #
# * Create the backup report copy                                              #
################################################################################

################################################################################
#Decrement ARGC by 1 since ARGV starts at 0 and ARGC does not                  #
################################################################################
MATH(EXPR CMAKE_ARGC "${CMAKE_ARGC}-1")

################################################################################
#Parse verbosity argument                                                      #
################################################################################
set(LAST_ARG CMAKE_ARGV${CMAKE_ARGC})
if(${${LAST_ARG}} STREQUAL "True")
    set(VERBOSE "True")
else()
    set(VERBOSE "False")
endif()

################################################################################
#Show arguments of the script call if verbose                                  #
#Do not resolve CMAKE_ARGV0 in CURRENT_ARG, otherwise number                   #
#can not be replaced later on to point to the next argument                    #
#CURRENT_ARG then needs to be resolved twice to get the value                  #
################################################################################
if(DEFINED VERBOSE)
    if(${VERBOSE} STREQUAL "True")
        set(CURRENT_ARG CMAKE_ARGV0)
        foreach(ARG_NUM RANGE ${CMAKE_ARGC})
            message(STATUS "Argument CMAKE_ARGV${ARG_NUM}: ${${CURRENT_ARG}}")
            MATH(EXPR NEXT_ARG "${ARG_NUM}+1")
            STRING(REPLACE ${ARG_NUM} ${NEXT_ARG} CURRENT_ARG ${CURRENT_ARG})
        endforeach(ARG_NUM)
    endif()
endif()


################################################################################
#Check that the correct number of arguments is given.                          #
#This has been moved after the verbose print to make debugging easier.         #
################################################################################
string(REGEX REPLACE "\"" "" I_COE "${continueOnError}")
string(TOLOWER "${I_COE}" I_COE)

if(NOT ${CMAKE_ARGC} STREQUAL "16" AND NOT "${I_COE}" STREQUAL "true")
    message(FATAL_ERROR "Script supplied with wrong number of arguments.\n"
        "Supplied: ${CMAKE_ARGC}\n"
        "Expected: 15\n"
        "HINT: Make sure codeguide is loaded in tini and "
        "TB_CODEGUIDE_HOME is set.")
elseif(NOT ${CMAKE_ARGC} STREQUAL "16" AND "${I_COE}" STREQUAL "true")
    message(WARNING "Script supplied with wrong number of arguments.\n"
        "Supplied: ${CMAKE_ARGC}\n"
        "Expected: 15\n"
        "HINT: Make sure codeguide is loaded in tini and "
        "TB_CODEGUIDE_HOME is set.\n"
        "Continue on error is set, returning gracefully.\n")
    return()
endif()

################################################################################
#It appears that the toolbase environment variables are not available in this  #
#separate cmake script mode environment.                                       #
#My assumption is that cmake -P script mode will execute in a new environment  #
#which did not load the toolbase / vrteb environment                           #
#ARGV14 will pass the variable from the vrteb cmake environment                #
#CODEGUIDE_DRIVE_LETTER is used to fix a bug where codeguide could only be run #
#from the toolbase drive.                                                      #
#Instead of just using the first two characters, I will play it safe and look  #
#for the first appearance of ":"                                               #
################################################################################

if(${CMAKE_ARGV14} MATCHES "codeguide")
    string(FIND ${CMAKE_ARGV14} ":" FIRST_FOUND_COLON)
    string(SUBSTRING ${CMAKE_ARGV14} 0 ${FIRST_FOUND_COLON}
        CODEGUIDE_DRIVE_LETTER)
    if(${VERBOSE} STREQUAL "True")
        message(STATUS "Detected codeguide drive letter: "
            "${CODEGUIDE_DRIVE_LETTER}")
    endif()
    set(CODEGUIDE_HOME ${CMAKE_ARGV14})
endif()

################################################################################
#Parse ini file argument and adjust paths for Windows                          #
################################################################################
if(NOT "${CMAKE_ARGV4}" STREQUAL "--")
    set(INI_FILE ${CMAKE_ARGV4})
    string(REPLACE "/" "\\" INI_FILE ${INI_FILE})
endif()

################################################################################
#Set current source dir to where this script was called from                   #
#Since it breaks the CMake command chain because of the custom command,        #
#the current source dir for this script was set to the actual cmake binary dir,#
#which is the directory it will be located in when executed.                   #
#                                                                              #
#Setting a variable to ARGV13 is done for readability purposes ,as it allows   #
#to understand the meaning of the variable/ARGV13                              #
################################################################################
if(NOT "${CMAKE_ARGV13}" STREQUAL "--")
    if(EXISTS ${CMAKE_ARGV13})
        set(PARENT_LIST_FILE ${CMAKE_ARGV13})
        get_filename_component(CMAKE_CURRENT_SOURCE_DIR ${PARENT_LIST_FILE}
            DIRECTORY)
    endif()
endif()

################################################################################
#Replace Pathseparators again, they will probably have been reset because this #
#is a new invocation of the CMake command.                                     #
#CodeGuide does not like mixed path separators / and \ in some cases           #
################################################################################
string(REPLACE "/" "\\" CMAKE_CURRENT_SOURCE_DIR
    ${CMAKE_CURRENT_SOURCE_DIR})
string(REPLACE "/" "\\" CMAKE_CURRENT_BINARY_DIR
    ${CMAKE_CURRENT_BINARY_DIR})
if(${VERBOSE} STREQUAL "True")
    message(STATUS "Re-set CMAKE_CURRENT_SOURCE_DIR to
    ${CMAKE_CURRENT_SOURCE_DIR}")
endif()

################################################################################
#Parse unique suffix                                                           #
#Has to be done before parsing report destination                              #
################################################################################
if(NOT "${CMAKE_ARGV12}" STREQUAL "--")
    set(UNIQUE_SUFFIX ${CMAKE_ARGV12})
endif()

################################################################################
#Parse INI_ arguments if not supplied with an .ini file                        #
################################################################################
if(NOT DEFINED INI_FILE)
    if(NOT ${CMAKE_ARGV5} STREQUAL "--")
        set(INI_WORKSPACE_PATH ${CMAKE_ARGV5})
    endif()

    if(NOT ${CMAKE_ARGV6} STREQUAL "--")
        set(INI_PROJECT_PATH ${CMAKE_ARGV6})
    endif()

    if(NOT ${CMAKE_ARGV7} STREQUAL "--")
        set(INI_SOURCE_FILES ${CMAKE_ARGV7})
    endif()

    if(NOT ${CMAKE_ARGV8} STREQUAL "--")
        set(INI_SOURCE_COMPONENTS ${CMAKE_ARGV8})
    endif()

    if(NOT ${CMAKE_ARGV9} STREQUAL "--")
        set(INI_PROJECT_DEFINES ${CMAKE_ARGV9})
    endif()

    if(NOT ${CMAKE_ARGV10} STREQUAL "--")
        set(INI_REPORT_TYPE ${CMAKE_ARGV10})
    endif()
    
    if(NOT ${CMAKE_ARGV15} STREQUAL "--")
        set(INI_SCA_STANDARDS ${CMAKE_ARGV15})
    endif()

    ############################################################################
    #External ini is not defined, generate one                                 #
    ############################################################################
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}\\_gen\\sca\\\
CodeGuide.${UNIQUE_SUFFIX}.ini"
        "WorkspacePath=${INI_WORKSPACE_PATH}\n"
        "ScaStandards=${INI_SCA_STANDARDS}\n"
        "ProjectPath=${INI_PROJECT_PATH}\n"
        "SourcePath=${INI_SOURCE_FILES}\n"
        "SourceComponents=${INI_SOURCE_COMPONENTS}\n"
        "ProjectDefine=${INI_PROJECT_DEFINE}\n"
        "ReportType=${INI_REPORT_TYPE}"
    )
else()
    ############################################################################
    #External ini is defined, copy it to the build dir and use it from there   #
    #Then set the variable to the new file to use the generated one from now on#
    #                                                                          #
    #Also set the workspace and project path again, so it can be used later on #
    #without differentiating between supplied and generated ini                #
    #(When the ini file is given, these arguments would have been "--"         #
    ############################################################################
    configure_file(${INI_FILE}
      ${CMAKE_CURRENT_BINARY_DIR}\\_gen\\sca\\CodeGuide.${UNIQUE_SUFFIX}.ini
      @ONLY
    )
    set(INI_FILE
      ${CMAKE_CURRENT_BINARY_DIR}\\_gen\\sca\\CodeGuide.${UNIQUE_SUFFIX}.ini
    )

    file(STRINGS ${INI_FILE} INI_WORKSPACE_PATH REGEX "WorkspacePath=")
    string(SUBSTRING ${INI_WORKSPACE_PATH} 14 -1 INI_WORKSPACE_PATH)

    file(STRINGS ${INI_FILE} INI_PROJECT_PATH REGEX "ProjectPath=")
    string(SUBSTRING ${INI_PROJECT_PATH} 12 -1 INI_PROJECT_PATH)
endif()

################################################################################
#Parse report destination                                                      #
#                                                                              #
#If no . is found in the name, it is assumed that only a path is given.        #
#The found \ location is increased by one, as substringing includes the start  #
#position in the resulting substring, but we do not want the \ in the substring#
#If the result is empty, it is assumed that the path uses /, not \             #
#                                                                              #
#INI_PROJ_PATH_LAST_SLASH is increased to exclude the slash from the name      #
#                                                                              #
#RESULT_EXCEL_NAME contains the name CodeGuide gives the excel.                #
#BACKUP_NAME contains the name this script copies it to                        #
################################################################################
if(NOT "${CMAKE_ARGV11}" STREQUAL "--")
################################################################################
#Retrieve project name from ini                                                #
################################################################################
    string(FIND ${INI_PROJECT_PATH} "\\" INI_PROJ_PATH_LAST_SLASH REVERSE)
    if("${INI_PROJ_PATH_LAST_SLASH}" STREQUAL "-1")
        string(FIND ${INI_PROJECT_PATH} "/" INI_PROJ_PATH_LAST_SLASH REVERSE)
    endif()
    MATH(EXPR INI_PROJ_PATH_LAST_SLASH "${INI_PROJ_PATH_LAST_SLASH}+1")
    string(SUBSTRING ${INI_PROJECT_PATH} ${INI_PROJ_PATH_LAST_SLASH} -1
        RESULT_EXCEL_NAME)

################################################################################
#Check if filename or just path was provided                                   #
#The second check of BACKUP_IS_EXCEL is to make sure a found "."               #
#was not just part of the path but actually part of the filename.              #
################################################################################
    string(TIMESTAMP CURRENT_TIME %Y_%m_%d_%H_%M_%S)
    string(FIND ${CMAKE_ARGV11} ".xlsx" BACKUP_IS_EXCEL)

    if(NOT "${BACKUP_IS_EXCEL}" STREQUAL "-1")
        string(FIND ${CMAKE_ARGV11} "\\" BACKSLASH_IN_BACKUPPATH)
        string(FIND ${CMAKE_ARGV11} "/" SLASH_IN_BACKUPPATH)
        if("${BACKSLASH_IN_BACKUPPATH}" STREQUAL "-1"
        AND "${SLASH_IN_BACKUPPATH}" STREQUAL "-1")
            ################################################################
            #ARGV11 is only a file.                                        #
            ################################################################
            set(BACKUP_DESTINATION
                "${CMAKE_CURRENT_SOURCE_DIR}\\report_backups")
            set(BACKUP_NAME ${CMAKE_ARGV11})
        else()
            ################################################################
            #ARGV11 is path + file.                                        #
            ################################################################
            get_filename_component(BACKUP_DESTINATION ${CMAKE_ARGV11} DIRECTORY)
            get_filename_component(BACKUP_NAME ${CMAKE_ARGV11} NAME)
            set(BACKUP_NAME ${CURRENT_TIME}_${BACKUP_NAME})
        endif()
    else()
        ########################################################################
        #ARGV11 is only a path                                                 #
        ########################################################################
        message(WARNING "The provided backup location appears to be a path."
            "This could end up in the _build directory and be deleted with "
            "vrteb clean")
        set(BACKUP_DESTINATION ${CMAKE_ARGV11})
        set(BACKUP_NAME
            CodeGuide_Report_${UNIQUE_SUFFIX}_${CURRENT_TIME}.xlsx)
    endif()
 endif()

if(DEFINED BACKUP_DESTINATION AND NOT EXISTS ${BACKUP_DESTINATION})
    file(MAKE_DIRECTORY ${BACKUP_DESTINATION})
endif()

################################################################################
#Call CodeGuide                                                                #
#Line column limit is not used here, because line breaks in commands have weird#
#results sometimes                                                             #
#NOT USING ENV{CODEGUIDE_HOME} ON PURPOSE, SEE COMMENT FOR PARSING ARGV14      #
################################################################################
if(${VERBOSE} STREQUAL "True")
    message("Command to run codeguide:\n"
    "execute_process(COMMAND 'cmd' '/c' '${CODEGUIDE_DRIVE_LETTER}: && cd ${CODEGUIDE_HOME} && ${CODEGUIDE_HOME}/CodeGuide.bat ${CMAKE_CURRENT_BINARY_DIR}\\_gen\\sca\\CodeGuide.${UNIQUE_SUFFIX}.ini' RESULT_VARIABLE exit_${UNIQUE_SUFFIX})")
endif()
execute_process(COMMAND "cmd" "/c" "${CODEGUIDE_DRIVE_LETTER}: && cd ${CODEGUIDE_HOME} && ${CODEGUIDE_HOME}/CodeGuide.bat ${CMAKE_CURRENT_BINARY_DIR}\\_gen\\sca\\CodeGuide.${UNIQUE_SUFFIX}.ini" RESULT_VARIABLE exit_${UNIQUE_SUFFIX})

set(RESULTCHECK exit_${UNIQUE_SUFFIX})
if("${${RESULTCHECK}}" STREQUAL "0")
    if(EXISTS
    "${INI_WORKSPACE_PATH}\\out\\Report\\Misra_Report_${RESULT_EXCEL_NAME}.xlsx")
       message(STATUS "CodeGuide returned exit 0, "
       "copying backup report to ${BACKUP_DESTINATION}\n")

        file(COPY
          ${INI_WORKSPACE_PATH}\\out\\Report\\Misra_Report_${RESULT_EXCEL_NAME}.xlsx
          DESTINATION ${BACKUP_DESTINATION}
        )
        file(RENAME
            ${BACKUP_DESTINATION}\\Misra_Report_${RESULT_EXCEL_NAME}.xlsx
            ${BACKUP_DESTINATION}\\${BACKUP_NAME}
        )
    elseif("${I_COE}" STREQUAL "true")
        message(WARNING "CodeGuide did not create a report, "
        "but CONTINUE ON ERROR is set.\n"
        "Returning gracefully.")
    else()
        message(FATAL_ERROR "CodeGuide did not create a report. Aborting.")
    endif()
elseif("${I_COE}" STREQUAL "true")
    message(WARNING "CodeGuide did not return 0, "
        "but CONTINUE ON ERROR is set.\n"
        "Returning gracefully.")
else()
    message(FATAL_ERROR "CodeGuide did not return 0. Aborting")
endif()