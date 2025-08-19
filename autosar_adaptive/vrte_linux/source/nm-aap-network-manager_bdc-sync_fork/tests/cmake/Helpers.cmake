
# Helper macro to set up basic settings and variables of tests,
# also set up the INSTALL directive
############################################################
##### Function which automatically adds all folders as #####
#####       subdirectory - to be used in the test      #####
#####      subdirectories component, integration,      ##### 
#####              fc_integration                      ##### 
############################################################
function(ADD_ALL_SUBDIRS)
    FILE(GLOB SUBDIRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/*)
    message("")
    message( STATUS "Found the following tests:" ) 
    FOREACH(subdir ${SUBDIRS})
        string(CONCAT chdir ${CMAKE_CURRENT_SOURCE_DIR} "/" ${subdir})
        if(IS_DIRECTORY ${chdir})
            # If test is not allowed to run under certain conditions, specify here:
            if (
                NOT ${subdir} STREQUAL "utilities"
                AND NOT ${subdir} STREQUAL "scripts"
                AND NOT ${subdir} STREQUAL "Mocks"
                )
                    # include the tests
                    message(STATUS ${subdir})
                    add_subdirectory(${chdir})  
            endif()
        endif()
    ENDFOREACH() 
    message("")
endfunction()

############################################################
#####     Function which automatically gets the        ##### 
#####     name of the test from its folder name        ##### 
############################################################
function (GET_TEST_NAME)    
    # Get the test name and set the project name
    get_filename_component(tmp "${CMAKE_CURRENT_LIST_FILE}" PATH)
    get_filename_component(current_test_name "${tmp}" NAME)    
    set (CURRENT_TEST_NAME "${current_test_name}" PARENT_SCOPE)
endfunction()

############################################################
#####       Function that automatically sets           ##### 
#####       includes and linking for the test          ##### 
############################################################
function (SET_STD_INCLUDES_AND_LINKING EXE_NAME)    
    # Standard includes
    target_include_directories(${EXE_NAME} BEFORE PRIVATE 
        ${CMAKE_SOURCE_DIR}/include) 
    # Standard linking
    target_link_libraries(${EXE_NAME} 
        ${GTEST_LIBRARIES} 
        ${GMOCK}
        ${OTHER_LIBS}
    )
endfunction()

############################################################
#####   Function that installs the test on a target    #####
#####        specified via the given argument          #####
############################################################
function (INSTALL_EXE TEST_T FILE_SUFFIX EXE_NAME MACHINE_ARG)
    if (TEST_T STREQUAL "CTs")
        install (TARGETS ${EXE_NAME}
            COMPONENT NM_TEST_CT
            DESTINATION share/tests/${TEST_T}/${PROJECT_NAME}${FILE_SUFFIX}/bin/FS${MACHINE_ARG}
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        )
    else()
        install (TARGETS ${EXE_NAME}
            DESTINATION share/tests/${TEST_T}/${PROJECT_NAME}${FILE_SUFFIX}/bin/FS${MACHINE_ARG}
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
            )
    endif()
endfunction()

############################################################
#####   Function that installs the config files on a   #####
#####     target specified via the given argument      #####
############################################################
function (INSTALL_CFG_FILE TEST_T FILE_SUFFIX FILE_NAME MACHINE_ARG)
    if (TEST_T STREQUAL "CTs")
        install (FILES ${FILE_NAME}
            COMPONENT NM_TEST_CT
            DESTINATION share/tests/${TEST_T}/${PROJECT_NAME}${FILE_SUFFIX}/bin/FS${MACHINE_ARG}/config
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
            )
    else()
        install (FILES ${FILE_NAME}
            DESTINATION share/tests/${TEST_T}/${PROJECT_NAME}${FILE_SUFFIX}/bin/FS${MACHINE_ARG}/config
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
            )
    endif()
endfunction()

############################################################
#####   Function that installs the flatcfg_config on a #####
#####     target specified via the given argument      #####
############################################################
function (INSTALL_FLAT_CFG_FILE TEST_T FILE_SUFFIX FILE_NAME)
    install (FILES ${FILE_NAME}
        DESTINATION share/tests/${TEST_T}/${PROJECT_NAME}${FILE_SUFFIX}/flatcfg
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        )
endfunction()
