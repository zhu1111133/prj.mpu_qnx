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
#NOTE: vrteb_run_codeguide2.cmake supports CodeGuide_2.0.0_pilot1              #
#------------------------------------------------------------------------------#
#This script is intended to be called by the module vrteb_prepare_codeguide2   #
#It will therefore not run many sanity checks, it is expected that those       #
#have been run in vrteb_prepare_codeguide2                                     #
#                                                                              #
#It takes the following arguments (Position sensitive):                        #
# CMAKE_ARGV4                            : CodeGuide.ini file                  #
# CMAKE_ARGV5                            : .ini Code Guide Version             #
# CMAKE_ARGV6                            : .ini Business Unit Name             #
# CMAKE_ARGV7                            : .ini Workspace Path                 #
# CMAKE_ARGV8                            : .ini SCA Standards                  #
# CMAKE_ARGV9                            : .ini Project path                   #
# CMAKE_ARGV10                           : .ini Source file list path          #
# CMAKE_ARGV11                           : .ini Source components              #
# CMAKE_ARGV12                           : .ini Component ids                  #
# CMAKE_ARGV13                           : .ini Exclude file list path         #
# CMAKE_ARGV14                           : .ini Define                         #
# CMAKE_ARGV15                           : .ini Ulf path                       #
# CMAKE_ARGV16                           : .ini Report types                   #
# CMAKE_ARGV17                           : .ini Report path                    #
# CMAKE_ARGV18                           : .ini Target                         #
# CMAKE_ARGV19                           : Report Backup location              #
# CMAKE_ARGV20                           : Build Artifact XML                  #
# CMAKE_ARGV21                           : ${CMAKE_PARENT_LIST_FILE}           #
# CMAKE_ARGV22                           : VRTEB_CODEGUIDE_HOME Variable       #
# CMAKE_ARGV23                           : Create .ini only mode               #
# CMAKE_ARGV${CMAKE_ARGC} (last argument): Verbosity                           #
#                                                                              #
#The tasks of this script are:                                                 #
# * Generate a CodeGuide.ini if no ini is provided                             #
#                                                                              #
# * Run CodeGuide2 and give feedback about its exit code                       #
#                                                                              #
# * Create the backup report copy                                              #
################################################################################


################################################################################
#vrteb_run_codeguide2_check_args                                               #
#------------------------------------------------------------------------------#
#This functions checks if the script was called with expected number of        #
#arguments and set some script global parameters                               #
################################################################################
function(vrteb_run_codeguide2_check_args)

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
    
    if(NOT ${CMAKE_ARGC} STREQUAL "24" AND NOT "${I_COE}" STREQUAL "true")
        message(FATAL_ERROR "Script supplied with wrong number of arguments.\n"
            "Supplied: ${CMAKE_ARGC}\n"
            "Expected: 24\n"
            "HINT: Make sure codeguide is loaded in tini and "
            "TB_CODEGUIDE_HOME is set.")
    elseif(NOT ${CMAKE_ARGC} STREQUAL "24" AND "${I_COE}" STREQUAL "true")
        message(WARNING "Script supplied with wrong number of arguments.\n"
            "Supplied: ${CMAKE_ARGC}\n"
            "Expected: 24\n"
            "HINT: Make sure codeguide is loaded in tini and "
            "TB_CODEGUIDE_HOME is set.\n"
            "Continue on error is set, returning gracefully.\n")
        return()
    endif()


    ################################################################################
    #Parse create ini mode argument                                                #
    ################################################################################
    if("${CMAKE_ARGV23}" STREQUAL "True")
        set(CREATE_INI_MODE "True")
    else() 
        set(CREATE_INI_MODE "False")
    endif()


    ################################################################################
    #Var needed in parent scope                                                    #
    ################################################################################
    set(I_COE "${I_COE}" PARENT_SCOPE)
    set(VERBOSE "${VERBOSE}" PARENT_SCOPE)
    set(CREATE_INI_MODE "${CREATE_INI_MODE}" PARENT_SCOPE)

endfunction(vrteb_run_codeguide2_check_args)

       

################################################################################
#vrteb_prepare_run_codeguide2                                                  #
#------------------------------------------------------------------------------#
#This functions prepares the execution of codeguide and create the ini         #
#                                                                              #
#Exported varariables to parent scope:                                         #
#  CODEGUIDE_HOME                                                              #              
#  INI_FILE                                                                    #
#  INI_PROJECT_PATH                                                            #
#  INI_WORKSPACE_PATH                                                          #
################################################################################
function(vrteb_prepare_run_codeguide2) 


    ################################################################################                          
    #ARGV21 will pass the variable from the vrteb cmake environment                #
    ################################################################################    
    if(EXISTS ${CMAKE_ARGV22})
        set(CODEGUIDE_HOME ${CMAKE_ARGV22})
    else()
        message(FATAL_ERROR "The path to codeguide home doesn't exist:"
                "'${CMAKE_ARGV22}'\n" "Is TB_CODEGUIDE_HOME set?")
    endif()
    
    
    ################################################################################
    #Parse ini file argument and adjust paths for Windows                          #
    ################################################################################
    if(NOT "${CMAKE_ARGV4}" STREQUAL "--")
        set(INI_FILE ${CMAKE_ARGV4})
    endif()
    
    
    ################################################################################
    #Parse Build Artifact XML argument and adjust paths for Windows                #
    ################################################################################
    if(NOT "${CMAKE_ARGV20}" STREQUAL "--")
        set(BUILD_ARTIFACT_XML ${CMAKE_ARGV20})
    endif()
    

    ################################################################################
    #Set current source dir to where this script was called from                   #
    #Since it breaks the CMake command chain because of the custom command,        #
    #the current source dir for this script was set to the actual cmake binary dir,#
    #which is the directory it will be located in when executed.                   #
    #                                                                              #
    #Setting a variable to ARGV21 is done for readability purposes ,as it allows   #
    #to understand the meaning of the variable/ARGV21                              #
    ################################################################################
    if(NOT "${CMAKE_ARGV21}" STREQUAL "--")
        if(EXISTS ${CMAKE_ARGV21})
            set(PARENT_LIST_FILE ${CMAKE_ARGV21})
            get_filename_component(CMAKE_CURRENT_SOURCE_DIR ${PARENT_LIST_FILE}
                DIRECTORY)
        endif()
    endif()


    ################################################################################
    #Build Artifact XML supplied                                                   #
    ################################################################################
    if(DEFINED BUILD_ARTIFACT_XML)
        # TODO once codeguide supports specifying the build xml
    endif()


    ################################################################################
    #Parse INI_ arguments if not supplied with an .ini file                        #
    ################################################################################
    if(NOT DEFINED INI_FILE)
        if(NOT ${CMAKE_ARGV5} STREQUAL "--")
            set(INI_CODEGUIDE_VERSION ${CMAKE_ARGV5})
            list(APPEND INI_CONTENT "CodeGuideVersion=${INI_CODEGUIDE_VERSION}\n")
        endif()
    
        if(NOT ${CMAKE_ARGV6} STREQUAL "--")
            set(INI_BU_NAME ${CMAKE_ARGV6})
            list(APPEND INI_CONTENT "BuName=${INI_BU_NAME}\n")
        endif()
    
        if(NOT ${CMAKE_ARGV7} STREQUAL "--")
            set(INI_WORKSPACE_PATH ${CMAKE_ARGV7})
            file(TO_NATIVE_PATH "${INI_WORKSPACE_PATH}" INI_WORKSPACE_PATH)
            list(APPEND INI_CONTENT "WorkspacePath=${INI_WORKSPACE_PATH}\n")
        endif()
    
        if(NOT ${CMAKE_ARGV8} STREQUAL "--")
            set(INI_SCA_STANDARDS ${CMAKE_ARGV8})
            list(APPEND INI_CONTENT "ScaStandards=${INI_SCA_STANDARDS}\n")
        endif()
    
        if(NOT ${CMAKE_ARGV9} STREQUAL "--")
            set(INI_PROJECT_PATH ${CMAKE_ARGV9})
            file(TO_NATIVE_PATH "${INI_PROJECT_PATH}" INI_PROJECT_PATH)
            list(APPEND INI_CONTENT "ProjectPath=${INI_PROJECT_PATH}\n")
        endif()
    
        if(NOT ${CMAKE_ARGV10} STREQUAL "--")
            set(INI_SOURCE_FILE_LIST_PATH ${CMAKE_ARGV10})
            file(TO_NATIVE_PATH "${INI_SOURCE_FILE_LIST_PATH}" INI_SOURCE_FILE_LIST_PATH)
            list(APPEND INI_CONTENT "SourceFileListPath=${INI_SOURCE_FILE_LIST_PATH}\n")
        endif()
        
        if(NOT ${CMAKE_ARGV11} STREQUAL "--")
            set(INI_SOURCE_COMPONENTS ${CMAKE_ARGV11})
            list(APPEND INI_CONTENT "SourceComponents=${INI_SOURCE_COMPONENTS}\n")
        endif()
        
        if(NOT ${CMAKE_ARGV12} STREQUAL "--")
            set(INI_COMPONENT_IDS ${CMAKE_ARGV12})
            list(APPEND INI_CONTENT "ComponentIds=${INI_COMPONENT_IDS}\n")
        endif()
        
        if(NOT ${CMAKE_ARGV13} STREQUAL "--")
            set(INI_EXCLUDE_FILE_LIST_PATH ${CMAKE_ARGV13})
            file(TO_NATIVE_PATH "${INI_EXCLUDE_FILE_LIST_PATH}" INI_EXCLUDE_FILE_LIST_PATH)
            list(APPEND INI_CONTENT "ExcludeFileListPath=${INI_EXCLUDE_FILE_LIST_PATH}\n")
        endif()
        
        if(NOT ${CMAKE_ARGV14} STREQUAL "--")
            set(INI_DEFINES ${CMAKE_ARGV14})
            list(APPEND INI_CONTENT "Defines=${INI_DEFINES}\n")
        endif()
        
        if(NOT ${CMAKE_ARGV15} STREQUAL "--")
            set(INI_ULF_PATH ${CMAKE_ARGV15})
            file(TO_NATIVE_PATH "${INI_ULF_PATH}" INI_ULF_PATH)
            list(APPEND INI_CONTENT "UlfPath=${INI_ULF_PATH}\n")
        endif()
        
        if(NOT ${CMAKE_ARGV16} STREQUAL "--")
            set(INI_REPORT_TYPES ${CMAKE_ARGV16})
            list(APPEND INI_CONTENT "ReportTypes=${INI_REPORT_TYPES}\n")
        endif()

        if(NOT ${CMAKE_ARGV17} STREQUAL "--")
            set(INI_REPORT_PATH ${CMAKE_ARGV17})
            file(TO_NATIVE_PATH "${INI_REPORT_PATH}" INI_REPORT_PATH)
            list(APPEND INI_CONTENT "ReportPath==${INI_REPORT_PATH}\n")
        endif()
        
        if(NOT ${CMAKE_ARGV18} STREQUAL "--")
            set(INI_TARGET ${CMAKE_ARGV18})
            list(APPEND INI_CONTENT "Target=${INI_TARGET}\n")
        endif()
        
        # One line for a parameter
        string(REPLACE ";" "" INI_CONTENT "${INI_CONTENT}")
        
        
        ############################################################################
        #External ini is not defined, generate one                                 #
        ############################################################################
        set(INI_FILE "$ENV{VRTEB_CURRENT_GEN_DIR}/sca/CodeGuide2.ini")
        file(WRITE "${INI_FILE}" "${INI_CONTENT}")
    else()
        ############################################################################
        #External ini is defined, copy it to the build dir and use it from there   #
        #Then set the variable to the new file to use the generated one from now on#
        #                                                                          #
        #Also set the workspace and project path again, so it can be used later on #
        #without differentiating between supplied and generated ini                #
        #(When the ini file is given, these arguments would have been "--"         #
        ############################################################################
        set(INI_FILE_COPY "$ENV{VRTEB_CURRENT_GEN_DIR}/sca/CodeGuide2.ini")
        configure_file(${INI_FILE} ${INI_FILE_COPY} @ONLY)
        set(INI_FILE ${INI_FILE_COPY})
    
        file(STRINGS ${INI_FILE} INI_WORKSPACE_PATH REGEX "WorkspacePath=")
        string(SUBSTRING ${INI_WORKSPACE_PATH} 14 -1 INI_WORKSPACE_PATH)
    
        file(STRINGS ${INI_FILE} INI_PROJECT_PATH REGEX "ProjectPath=")
        string(SUBSTRING ${INI_PROJECT_PATH} 12 -1 INI_PROJECT_PATH)
    endif()

    ########################################################################
    #Var needed in parent scope                                            #
    ########################################################################
    # CODEGUIDE_HOME, INI_FILE, INI_PROJECT_PATH, INI_WORKSPACE_PATH, I_COE


    set(CODEGUIDE_HOME "${CODEGUIDE_HOME}" PARENT_SCOPE)
    set(INI_FILE "${INI_FILE}" PARENT_SCOPE)
    set(INI_PROJECT_PATH "${INI_PROJECT_PATH}" PARENT_SCOPE)
    set(INI_WORKSPACE_PATH "${INI_WORKSPACE_PATH}" PARENT_SCOPE)

endfunction(vrteb_prepare_run_codeguide2)



################################################################################
#vrteb_prepare_run_codeguide2                                                  #
#------------------------------------------------------------------------------#
#This functions prepares the copying of the codeguide report to a backup       #
#location                                                                      #
#                                                                              #
#Exported varariables to parent scope:                                         #
#  MISRA_REPORT_EXCEL_PATH                                                     #              
#  MISRA_REPORT_EXCEL_NAME                                                     #
#  BACKUP_DESTINATION                                                          #
#  BACKUP_NAME                                                                 #
################################################################################
function(vrteb_prepare_backup_codeguide2) 


    ################################################################################
    #Retrieve project name from ini                                                #
    #RESULT_EXCEL_NAME contains the name CodeGuide gives the excel.                #
    ################################################################################
    # Remove a tailing slash
    get_filename_component(INI_PROJ_PATH_NO_LAST_SLASH "${INI_PROJECT_PATH}" ABSOLUTE)
    # Get the dir name
    get_filename_component(RESULT_EXCEL_NAME "${INI_PROJ_PATH_NO_LAST_SLASH}" NAME)
    set(MISRA_REPORT_EXCEL_NAME_PROJECT "SCA_${RESULT_EXCEL_NAME}_project_report.xlsx")
    set(MISRA_REPORT_EXCEL_NAME_COMPONENT "SCA_${RESULT_EXCEL_NAME}_component_report.xlsx")
    if(NOT "${CMAKE_ARGV17}" STREQUAL "--")
        set(MISRA_REPORT_EXCEL_PATH_PROJECT "${INI_REPORT_PATH}/SCA_${RESULT_EXCEL_NAME}_project_report.xlsx")
        set(MISRA_REPORT_EXCEL_PATH_COMPONENT "${INI_REPORT_PATH}/SCA_${RESULT_EXCEL_NAME}_component_report.xlsx")
    else()
        set(MISRA_REPORT_EXCEL_PATH_PROJECT "${INI_WORKSPACE_PATH}/out/Report/SCA_${RESULT_EXCEL_NAME}_project_report.xlsx")
        set(MISRA_REPORT_EXCEL_PATH_COMPONENT "${INI_WORKSPACE_PATH}/out/Report/SCA_${RESULT_EXCEL_NAME}_component_report.xlsx")
    endif()
    file(TO_CMAKE_PATH  "${MISRA_REPORT_EXCEL_PATH_PROJECT}" MISRA_REPORT_EXCEL_PATH_PROJECT)
    file(TO_CMAKE_PATH  "${MISRA_REPORT_EXCEL_PATH_COMPONENT}" MISRA_REPORT_EXCEL_PATH_COMPONENT)




    ################################################################################
    #Parse report destination                                                      #
    #                                                                              #
    #If no . is found in the name, it is assumed that only a path is given.        #
    #The found \ location is increased by one, as substringing includes the start  #
    #position in the resulting substring, but we do not want the \ in the substring#
    #If the result is empty, it is assumed that the path uses /, not \             #
    #                                                                              #                                                                            #
    #BACKUP_NAME contains the name this script copies it to                        #
    ################################################################################ 
    if(NOT "${CMAKE_ARGV19}" STREQUAL "--")

        ################################################################################
        #Check if filename or just path was provided                                   #
        #The second check of BACKUP_IS_EXCEL is to make sure a found "."               #
        #was not just part of the path but actually part of the filename.              #
        ################################################################################
        string(TIMESTAMP CURRENT_TIME %Y_%m_%d_%H_%M_%S)
        string(FIND ${CMAKE_ARGV19} ".xlsx" BACKUP_IS_EXCEL)
    
        if(NOT "${BACKUP_IS_EXCEL}" STREQUAL "-1")
            string(FIND ${CMAKE_ARGV19} "\\" BACKSLASH_IN_BACKUPPATH)
            string(FIND ${CMAKE_ARGV19} "/" SLASH_IN_BACKUPPATH)
            if("${BACKSLASH_IN_BACKUPPATH}" STREQUAL "-1"
            AND "${SLASH_IN_BACKUPPATH}" STREQUAL "-1")
                ################################################################
                #ARGV19 is only a file.                                        #
                ################################################################               
                set(BACKUP_DESTINATION
                    "${CMAKE_CURRENT_SOURCE_DIR}/report_backups")
                file(TO_CMAKE_PATH "${BACKUP_DESTINATION}" BACKUP_DESTINATION)
                set(BACKUP_NAME_PROJECT project_${CMAKE_ARGV19})
                set(BACKUP_NAME_COMPONENT component_${CMAKE_ARGV19})
            else()
                ################################################################
                #ARGV19 is path + file.                                        #
                ################################################################
                get_filename_component(BACKUP_DESTINATION ${CMAKE_ARGV19} DIRECTORY)
                get_filename_component(BACKUP_NAME ${CMAKE_ARGV19} NAME)
                set(BACKUP_NAME_PROJECT ${CURRENT_TIME}_project_${BACKUP_NAME})
                set(BACKUP_NAME_COMPONENT ${CURRENT_TIME}_component_${BACKUP_NAME})
            endif()
        else()
            ########################################################################
            #ARGV18 is only a path                                                 #
            ########################################################################
            message(WARNING "The provided backup location appears to be a path."
                "This could end up in the _build directory and be deleted with "
                "vrteb clean")
            set(BACKUP_DESTINATION ${CMAKE_ARGV19})
            set(BACKUP_NAME_PROJECT
                CodeGuide_Report_project_${CURRENT_TIME}.xlsx)
            set(BACKUP_NAME_COMPONENT 
                CodeGuide_Report_component_${CURRENT_TIME}.xlsx)
        endif()
     endif()
    
    if(DEFINED BACKUP_DESTINATION AND NOT EXISTS ${BACKUP_DESTINATION})
        file(MAKE_DIRECTORY ${BACKUP_DESTINATION})
    endif()
    
    ########################################################################
    #Var needed in parent scope to run                                     #
    ########################################################################
    # MISRA_REPORT_EXCEL_PATH, MISRA_REPORT_EXCEL_NAME,  
    # BACKUP_DESTINATION, BACKUP_NAME
    
    set(MISRA_REPORT_EXCEL_PATH_PROJECT "${MISRA_REPORT_EXCEL_PATH_PROJECT}" PARENT_SCOPE)
    set(MISRA_REPORT_EXCEL_PATH_COMPONENT "${MISRA_REPORT_EXCEL_PATH_COMPONENT}" PARENT_SCOPE)
    set(MISRA_REPORT_EXCEL_NAME_PROJECT "${MISRA_REPORT_EXCEL_NAME_PROJECT}" PARENT_SCOPE)
    set(MISRA_REPORT_EXCEL_NAME_COMPONENT "${MISRA_REPORT_EXCEL_NAME_COMPONENT}" PARENT_SCOPE)
    set(BACKUP_DESTINATION "${BACKUP_DESTINATION}" PARENT_SCOPE)
    set(BACKUP_NAME_PROJECT "${BACKUP_NAME_PROJECT}" PARENT_SCOPE)
    set(BACKUP_NAME_COMPONENT "${BACKUP_NAME_COMPONENT}" PARENT_SCOPE)
    
endfunction(vrteb_prepare_backup_codeguide2)



################################################################################
#vrteb_run_internal_codeguide2                                                 #
#------------------------------------------------------------------------------#
#This functions calls codeguide and handles the return code                    #
#                                                                              #
################################################################################
function(vrteb_run_internal_codeguide2) 


    ################################################################################
    #Call CodeGuide                                                                #
    #Line column limit is not used here, because line breaks in commands have weird#
    #results sometimes                                                             #
    ################################################################################
    file(TO_NATIVE_PATH "${CODEGUIDE_HOME}" CODEGUIDE_HOME_OS)
    
    if(${CMAKE_HOST_SYSTEM_NAME} STREQUAL "Windows")
      set(CODEGUIDE_EXE "CodeGuide.bat")
      list(APPEND SHELL_EXE "cmd" "/c")
    else()
      set(CODEGUIDE_EXE "CodeGuide.sh")
      list(APPEND SHELL_EXE "sh" "-c")
    endif()
    
    file(TO_NATIVE_PATH "${CODEGUIDE_HOME}/${CODEGUIDE_EXE}" CODEGUIDE_HOME_EXEC_OS)
    file(TO_NATIVE_PATH "${INI_FILE}" INI_FILE_OS) 
      if(${VERBOSE} STREQUAL "True")
         message("Command to run codeguide:\n"
          "execute_process(COMMAND ${SHELL_EXE} 'cd ${CODEGUIDE_HOME_OS} && ${CODEGUIDE_HOME_EXEC_OS} ${INI_FILE_OS}' RESULT_VARIABLE EXIT_CODEGUIDE)")
      endif()
      execute_process(COMMAND ${SHELL_EXE} "cd ${CODEGUIDE_HOME_OS} && ${CODEGUIDE_HOME_EXEC_OS} ${INI_FILE_OS}" RESULT_VARIABLE EXIT_CODEGUIDE)
    
    if("${EXIT_CODEGUIDE}" STREQUAL "0")  
        message(STATUS "CodeGuide returned with 0\n")
        if((EXISTS "${MISRA_REPORT_EXCEL_PATH_PROJECT}") AND (EXISTS "${MISRA_REPORT_EXCEL_PATH_COMPONENT}"))
            if(NOT "${CMAKE_ARGV19}" STREQUAL "--")        
                message(STATUS "Copying backup report to ${BACKUP_DESTINATION}\n")
                file(COPY ${MISRA_REPORT_EXCEL_PATH_PROJECT} DESTINATION ${BACKUP_DESTINATION})
                file(COPY ${MISRA_REPORT_EXCEL_PATH_COMPONENT} DESTINATION ${BACKUP_DESTINATION})      
                file(RENAME "${BACKUP_DESTINATION}/${MISRA_REPORT_EXCEL_NAME_PROJECT}" "${BACKUP_DESTINATION}/${BACKUP_NAME_PROJECT}")
                file(RENAME "${BACKUP_DESTINATION}/${MISRA_REPORT_EXCEL_NAME_COMPONENT}" "${BACKUP_DESTINATION}/${BACKUP_NAME_COMPONENT}")
            endif()           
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

endfunction(vrteb_run_internal_codeguide2)



################################################################################
#vrteb_run_codeguide2                                                          #
#------------------------------------------------------------------------------#
#This is the main function that controlls the mode                             #
#                                                                              #
################################################################################
function(vrteb_run_codeguide2) 

    # Create the ini
    vrteb_prepare_run_codeguide2()

    if("${CREATE_INI_MODE}" STREQUAL "False")
        
        # Prepare copying a backup report
        vrteb_prepare_backup_codeguide2()
        
        # Call codeguide2
        vrteb_run_internal_codeguide2()
    endif()

endfunction(vrteb_run_codeguide2)




vrteb_run_codeguide2_check_args()
vrteb_run_codeguide2()
