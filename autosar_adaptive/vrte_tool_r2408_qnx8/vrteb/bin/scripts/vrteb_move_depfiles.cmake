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


#########################################################################################
#This script is a helper to move dependency files.                                      #
#Since complex projects can have them in different locations,                           #
#they are recursively looked up and moved here                                          #
#########################################################################################

#########################################################################################
#If globbed dependency files are in depfiles_ folder, do not add them to the list       #
#because the contents of the list get removed afterwards. This would break rebuilds.    #
#If, however, the rebuild produced a new depfile, multiple matches will be found.       #
#In that case, the file in the Depfiles directory will be obsolete and overwritten.     #
#Does the script find more than the two assumed depfiles (obsolete inside _depfiles and #
#updated outside _depfiles), a warning is printed, but the last found depfile is used.  #
#########################################################################################
message(STATUS "checkDepFiles: ${checkDepFiles}\n"
        "-- copyDestination: ${copyDestination}")
string(REPLACE "," ";" checkDepFiles "${checkDepFiles}")
foreach(SRCSFILE IN LISTS checkDepFiles)
    file(GLOB_RECURSE DEPFILE RELATIVE ${CMAKE_CURRENT_BINARY_DIR} ${SRCSFILE})
    list(LENGTH DEPFILE AMOUNT_FOUND)
    if("${DEPFILE}" STREQUAL "")
        message(WARNING "Did not find dep file to move for ${SRCSFILE}")
    else()              
        if("${AMOUNT_FOUND}" GREATER "2")
            message(WARNING "Found more than 2 depfiles for ${SRCSFILE}.\n"
            "This was not expected. The last found file outside a depfiles_ "
            "directory will overwrite all the others.")
        endif()
        
        foreach(DFILE IN LISTS DEPFILE)                  
            message(STATUS "FOUND : ${DFILE} for ${SRCSFILE}.")
            if(NOT "${DFILE}" MATCHES "depfiles_")    
                # Avoid adding duplicates, can be the case when there are source files with the same name. 
                # Since ${CMAKE_CURRENT_BINARY_DIR}/${DFILE} contains parent dirs, no dep file will be missed.           
                list(FIND FOUND_DEPFILES "${CMAKE_CURRENT_BINARY_DIR}/${DFILE}" IS_DUPLICATE)            
                if("${IS_DUPLICATE}" STREQUAL  "-1")
                    list(APPEND FOUND_DEPFILES ${CMAKE_CURRENT_BINARY_DIR}/${DFILE})
                    message(STATUS "Not inside depfiles_ directory. Moving.")
                    list(APPEND DEPFILES_FOR_SRC ${CMAKE_CURRENT_BINARY_DIR}/${DFILE})  
                endif()
            else()
                message(STATUS "Already inside depfiles_ directory. Skipping.")
            endif()             
        endforeach(DFILE)
        
        # There has been more than one dep file outside depfiles_ for the source file found
        list(LENGTH DEPFILES_FOR_SRC DEP_FOR_SRC_FOUND)   
        if("${DEP_FOR_SRC_FOUND}" GREATER "1")
            foreach(DFILE_SRC IN LISTS DEPFILES_FOR_SRC)
                list(FIND FOUND_DEPFILES_DUPLICATE_NAMES "${DFILE_SRC}" IS_DUPLICATE)            
                if("${IS_DUPLICATE}" STREQUAL  "-1")
                    list(APPEND FOUND_DEPFILES_DUPLICATE_NAMES ${DFILE_SRC})
                 endif()
            endforeach(DFILE_SRC)
        endif()     
        # Clear dep for source
        unset(DEPFILES_FOR_SRC)   
                
    endif()
endforeach(SRCSFILE)

#########################################################################################
#Somehow cmake -e commands do not respect order of execution in multicore.              #
#Using copy and remove instead of move because it allows specifying multiple files.     #
#                                                                                       #
#file COPY uses relative file paths in relation to cmake current source dir.            #
#Since this script is being copied into cmake current binary dir of the module, the     #
#binary becomes the source dir when this script is called. Therefore dependency files   #
#will be found. But since there might be source files with same names in which case     #
#the filename needs to be adjusted. Therefore, using configure_file to copy the dep     #
#files instead of file(COPY..) as before                                                #
#########################################################################################
if(DEFINED FOUND_DEPFILES)
    file(MAKE_DIRECTORY ${copyDestination})  
    foreach(DFILE IN LISTS FOUND_DEPFILES)      
        get_filename_component(F_NAME ${DFILE} NAME)      
        set(DFILE_DEST "${copyDestination}/${F_NAME}")   
                        
        # Check if there's a dep file with the same namme
        list(FIND FOUND_DEPFILES_DUPLICATE_NAMES "${DFILE}" IS_FOUND)            
        if(NOT "${IS_FOUND}" STREQUAL  "-1")
            # There is more than one dep file with that filename. Get a hash over the path and append it to 
            # the filename. Just enumerating will not support incremental behviour.  
            string(SHA1 PATH_HASH ${DFILE})
            string(REGEX REPLACE ".d$" "" DFILE_DEST_WE ${DFILE_DEST})
            set(DFILE_DEST "${DFILE_DEST_WE}.${PATH_HASH}.d") 
        endif()   
        
        # The codeguide 1.0.0 by default refer to .dep from the workspace
        # so Replacing .d with with .dep             
        string(REGEX REPLACE ".d$" ".dep" DFILE_DEST_DEP ${DFILE_DEST})  
              
        configure_file(${DFILE} ${DFILE_DEST_DEP} COPYONLY)      
    endforeach(DFILE) 
    file(REMOVE ${FOUND_DEPFILES})
else()
    message(STATUS "No dependency files to move")
endif()
