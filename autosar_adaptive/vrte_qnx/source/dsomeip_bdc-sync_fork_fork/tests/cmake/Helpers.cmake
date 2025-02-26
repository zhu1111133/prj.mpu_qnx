
# Helper macro to set up basic settings and variables of an unit test,
# also set up the INSTALL directive
macro(setup_unit_test_base)
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
endmacro()

# Helper macro to set up basic settings and variables of a component test,
# also set up the INSTALL directive
macro(setup_component_test_base)
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

    # Common settings, which are used in subdirectories of the test
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(INSTALL_FOLDER "share/tests/${CURRENT_TEST_TYPE}/${THIS_TEST_NAME}")
    set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

    # Set a custom target, which can be used to build the INT test including dependencies
    # Need to add this to the ALL target, because it's linked against ecucfg and dsomeip
    add_custom_target(${THIS_TEST_NAME} ALL)
    add_dependencies(${CURRENT_TEST_TYPE} ${THIS_TEST_NAME})
endmacro()

# Helper macro to set basic variables of an INT test.
#
# This macro sets a couple of common variables of an INT test, which will
# be used in subfolders.
macro(setup_int_test_base_custom_gw)
    
    # Common settings, which are used in subdirectories of the test
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(INSTALL_FOLDER "share/tests/${CURRENT_TEST_TYPE}/${THIS_TEST_NAME}")
    set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

    # Set a custom target, which can be used to build the INT test including dependencies
    # Need to add this to the ALL target, because it's linked against ecucfg and dsomeip
    add_custom_target(${THIS_TEST_NAME} ALL)
    
    # TODO: Add someip gw dependency only for some/ip tests
    add_dependencies(${THIS_TEST_NAME}
        arapipcd
        someip_domain_gateway
        common_log_flatcfg)

    # Add the current test to the list of all INT tests
    add_dependencies(${CURRENT_TEST_TYPE}
        ${THIS_TEST_NAME})

    ############################################
    # Install the log cfgs for com binaries
    ############################################

    ## TODO: log file installation can be removed when using pete everywhere!
    ## Rationale: Common log file does not need to be installed to all tests independently.
    list(APPEND LOG_FLATCFG_PATHS
        "${CMAKE_BINARY_DIR}/tests/common/flatcfg/swcl/log_generic_process__SWCL_flatcfg.bin")

    # Use generic log config log_generic_process__SWCL_flatcfg.bin that is used by all binaries using aralog
    install(
        FILES ${LOG_FLATCFG_PATHS}
        DESTINATION ${INSTALL_FOLDER}/flatcfg
        COMPONENT ${THIS_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)
        
    install(
        FILES ${LOG_FLATCFG_PATHS}
        DESTINATION ${INSTALL_FOLDER}/flatcfg
        COMPONENT COM_TEST_IT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)

endmacro()


# Helper macro to set basic variables of an INT test.
#
# This macro sets a couple of common variables of an INT test, which will
# be used in subfolders.
macro(setup_int_test_base)
    
    # Common settings, which are used in subdirectories of the test
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(INSTALL_FOLDER "share/tests/${CURRENT_TEST_TYPE}/${THIS_TEST_NAME}")
    set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

    # Set a custom target, which can be used to build the INT test including dependencies
    # Need to add this to the ALL target, because it's linked against ecucfg and dsomeip
    add_custom_target(${THIS_TEST_NAME} ALL)
    
    # TODO: Add someip gw dependency only for some/ip tests
    add_dependencies(${THIS_TEST_NAME}
        arapipcd
        someip_domain_gateway
        common_log_flatcfg)

    # Add the current test to the list of all INT tests
    add_dependencies(${CURRENT_TEST_TYPE}
        ${THIS_TEST_NAME})

    ############################################
    # Install the log cfgs for com binaries
    ############################################

    ## TODO: log file installation can be removed when using pete everywhere!
    ## Rationale: Common log file does not need to be installed to all tests independently.
    list(APPEND LOG_FLATCFG_PATHS
        "${CMAKE_BINARY_DIR}/tests/common/flatcfg/swcl/log_generic_process__SWCL_flatcfg.bin")

    # Use generic log config log_generic_process__SWCL_flatcfg.bin that is used by all binaries using aralog
    install(
        FILES ${LOG_FLATCFG_PATHS}
        DESTINATION ${INSTALL_FOLDER}/flatcfg
        COMPONENT ${THIS_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)
        
    install(
        FILES ${LOG_FLATCFG_PATHS}
        DESTINATION ${INSTALL_FOLDER}/flatcfg
        COMPONENT COM_TEST_IT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)

endmacro()

macro(install_flatbuffers component source destination)
    install(
        DIRECTORY ${source}
        DESTINATION ${destination}
        COMPONENT ${THIS_TEST_NAME}
        EXCLUDE_FROM_ALL
        FILES_MATCHING PATTERN "*_flatcfg.bin"
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

    install(
        DIRECTORY ${source}
        DESTINATION ${destination}
        COMPONENT ${component}
        EXCLUDE_FROM_ALL
        FILES_MATCHING PATTERN "*_flatcfg.bin"
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endmacro()

macro(add_component_test)
    set(_OPTIONS_ARGS)
    set(_ONE_VALUE_ARGS EXECUTABLE_NAME)
    set(_MULTI_VALUE_ARGS SOURCES LINK_LIBS DEPENDENCIES)
    cmake_parse_arguments(_ARGS "${_OPTIONS_ARGS}" "${_ONE_VALUE_ARGS}" "${_MULTI_VALUE_ARGS}" ${ARGN})

    add_executable(${_ARGS_EXECUTABLE_NAME}
        ${_ARGS_SOURCES})

    target_link_libraries(${_ARGS_EXECUTABLE_NAME}
        ${_ARGS_LINK_LIBS}
    )
    
    if(DEFINED _ARGS_DEPENDENCIES)
        add_dependencies(${_ARGS_EXECUTABLE_NAME} ${_ARGS_DEPENDENCIES})
    endif()
    
    install(
        TARGETS ${_ARGS_EXECUTABLE_NAME}
        DESTINATION ${INSTALL_FOLDER}/bin/FS1 
        COMPONENT ${THIS_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)
    
    install(
        TARGETS ${_ARGS_EXECUTABLE_NAME}
        DESTINATION ${INSTALL_FOLDER}/bin/FS1 
        COMPONENT COM_TEST_CT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)
endmacro()


# Helper function to add and install the generated files of an INT test.
#
# This function executes common code required for adding and installing an int test configuration.
# It expects the following variables to be set before getting called:
# - THIS_TEST_NAME: Name of the current int test
# - GEN_FOLDER: Build destination for generated files
# - INSTALL_FOLDER: Install destination for built executables and generated files
# - PROXIES: List of proxies, which will be generated by the VRTE FS CLI
# - SKELETONS: List of skeletons, which will be generated by the VRTE FS CLI
# - DSOMEIP_FILES_FS<x>: DSOMEIP files, which will be generated by the VRTE FS CLI
# - ARXML_FILES: ARXML input files to the VRTE FS CLI
function(setup_int_test_gen)

    ############################################
    # Add targets for generated files
    ############################################

    add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
        PROXIES
            ${PROXIES}
        SKELETONS
            ${SKELETONS}
        ARXMLS
            ${ARXML_FILES}
        GEN_SRC
            ${GEN_FOLDER}
        FTL_DIR
            ${COM_FTL_DIR}
    )

    if(NOT IPC_TEST)
        add_vrte_flatcfg_config(${THIS_TEST_NAME}_flatcfg
            ARXMLS
                ${ARXML_FILES}
            GEN_DIR
                ${GEN_FOLDER}/flatcfg/gateway
            FC
                com
        )
    endif()

    if(SWCL AND PROCS)
    add_vrte_com_proc_flatcfg_config(
        ${THIS_TEST_NAME}_client_flatcfg
        SWCL
            ${SWCL}
        ARXMLS
            ${ARXML_FILES}
        PROCS
            ${PROCS}
        GEN_DIR
            ${GEN_FOLDER}/flatcfg
    )
    endif()

    if(DSOMEIP_FILES_FS1 OR DSOMEIP_FILES_FS2 OR DSOMEIP_FILES_FS3)
        add_vrte_dsomeip_config(${THIS_TEST_NAME}_dsomeip
            OUTPUT_FILES
                ${DSOMEIP_FILES_FS1}
                ${DSOMEIP_FILES_FS2}
                ${DSOMEIP_FILES_FS3}
            ARXMLS
                ${ARXML_FILES}
            GEN_DIR
                ${GEN_FOLDER}
        )
    endif()

    ##################################################################
    # Set dependencies to ecucfg and dsomeip and the common log ecucfg
    ##################################################################
    
    if(NOT IPC_TEST)
        add_dependencies(${THIS_TEST_NAME}
            ${THIS_TEST_NAME}_flatcfg)
        add_dependencies(${THIS_TEST_NAME}
            ${THIS_TEST_NAME}_client_flatcfg)
    endif()

    if(SWCL AND PROCS)
        add_dependencies(${THIS_TEST_NAME}
            ${THIS_TEST_NAME}_client_flatcfg)
    endif()
    
    if(DSOMEIP_FILES_FS1 OR DSOMEIP_FILES_FS2 OR DSOMEIP_FILES_FS3)
        add_dependencies(${THIS_TEST_NAME}
            ${THIS_TEST_NAME}_dsomeip)
        # Workaround to reduce the no. of parallel vrte_fs_processor executions:
        # Make dsomeip depend on ecucfg
        add_dependencies(${THIS_TEST_NAME}_dsomeip
            ${THIS_TEST_NAME}_flatcfg)
    endif()

    ############################################
    # Install the generated files
    ############################################

    if(NOT IPC_TEST OR (SWCL AND PROCS))
        install_flatbuffers(COM_TEST_IT ${GEN_FOLDER}/flatcfg/ ${INSTALL_FOLDER}/flatcfg/)
    endif()

    # If the cfg/pregen dir is present then override the generated files.

    set(PREGEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/pregen")
    file(GLOB_RECURSE PREGEN_FILES "${PREGEN_DIR}/*")
    foreach(PREGEN_FILE ${PREGEN_FILES})
        file(RELATIVE_PATH RELATIVE_PREGEN_FILE "${PREGEN_DIR}" "${PREGEN_FILE}")
        get_filename_component(PREGEN_FILE_DIR "${RELATIVE_PREGEN_FILE}" DIRECTORY)
        install(FILES "${PREGEN_FILE}" DESTINATION "${GEN_FOLDER}/${PREGEN_FILE_DIR}")
    endforeach(PREGEN_FILE ${PREGEN_FILES})

    # Install generated and/or overriden files.

    if(DSOMEIP_FILES_FS1)
        list(TRANSFORM DSOMEIP_FILES_FS1
            PREPEND "${GEN_FOLDER}/"
            OUTPUT_VARIABLE DSOMEIP_PATHS_FS1)
            
        install(
            FILES ${DSOMEIP_PATHS_FS1}
            DESTINATION ${INSTALL_FOLDER}/bin/FS1/config/
            COMPONENT ${THIS_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
        
        install(
            FILES ${DSOMEIP_PATHS_FS1}
            DESTINATION ${INSTALL_FOLDER}/bin/FS1/config/
            COMPONENT COM_TEST_IT 
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
    endif()

    if(DSOMEIP_FILES_FS2)
        list(TRANSFORM DSOMEIP_FILES_FS2
            PREPEND "${GEN_FOLDER}/"
            OUTPUT_VARIABLE DSOMEIP_PATHS_FS2)
        install(
            FILES ${DSOMEIP_PATHS_FS2}
            DESTINATION ${INSTALL_FOLDER}/bin/FS2/config/
            COMPONENT ${THIS_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)

        install(
            FILES ${DSOMEIP_PATHS_FS2}
            DESTINATION ${INSTALL_FOLDER}/bin/FS2/config/
            COMPONENT COM_TEST_IT 
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
    endif()

    if(DSOMEIP_FILES_FS3)
        list(TRANSFORM DSOMEIP_FILES_FS3
            PREPEND "${GEN_FOLDER}/"
            OUTPUT_VARIABLE DSOMEIP_PATHS_FS3)
        install(
            FILES ${DSOMEIP_PATHS_FS3}
            DESTINATION ${INSTALL_FOLDER}/bin/FS3/config/
            COMPONENT ${THIS_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)

        install(
            FILES ${DSOMEIP_PATHS_FS3}
            DESTINATION ${INSTALL_FOLDER}/bin/FS3/config/
            COMPONENT COM_TEST_IT 
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
    endif()

endfunction()



# Helper function to add and install the generated files of an CUSTOM GW TEST.
#
# This function executes common code required for adding and installing an int test configuration.
# It expects the following variables to be set before getting called:
# - THIS_TEST_NAME: Name of the current int test
# - GEN_FOLDER: Build destination for generated files
# - INSTALL_FOLDER: Install destination for built executables and generated files
# - PROXIES: List of proxies, which will be generated by the VRTE FS CLI
# - SKELETONS: List of skeletons, which will be generated by the VRTE FS CLI
# - DSOMEIP_FILES_FS<x>: DSOMEIP files, which will be generated by the VRTE FS CLI
# - ARXML_FILES: ARXML input files to the VRTE FS CLI
function(setup_int_test_gen_custom_gw)

    ############################################
    # Add targets for generated files
    ############################################
    
    if(NOT IPC_TEST)
        add_vrte_flatcfg_config(${THIS_TEST_NAME}_flatcfg
            ARXMLS
                ${ARXML_FILES}
            GEN_DIR
                ${GEN_FOLDER}
            FC
                com
        )
    endif()

    if(DSOMEIP_FILES_FS1 OR DSOMEIP_FILES_FS2 OR DSOMEIP_FILES_FS3)
        add_vrte_dsomeip_config(${THIS_TEST_NAME}_dsomeip
            OUTPUT_FILES
                ${DSOMEIP_FILES_FS1}
                ${DSOMEIP_FILES_FS2}
                ${DSOMEIP_FILES_FS3}
            ARXMLS
                ${ARXML_FILES}
            GEN_DIR
                ${GEN_FOLDER}
        )
    endif()

    ##################################################################
    # Set dependencies to ecucfg and dsomeip and the common log ecucfg
    ##################################################################
    
    if(NOT IPC_TEST)
        add_dependencies(${THIS_TEST_NAME}
            ${THIS_TEST_NAME}_flatcfg)
    endif()
    
    if(DSOMEIP_FILES_FS1 OR DSOMEIP_FILES_FS2 OR DSOMEIP_FILES_FS3)
        add_dependencies(${THIS_TEST_NAME}
            ${THIS_TEST_NAME}_dsomeip)
        # Workaround to reduce the no. of parallel vrte_fs_processor executions:
        # Make dsomeip depend on ecucfg
        add_dependencies(${THIS_TEST_NAME}_dsomeip
            ${THIS_TEST_NAME}_flatcfg)
    endif()

    ############################################
    # Install the generated files
    ############################################

    if(NOT IPC_TEST)
        list(TRANSFORM FLAT_CFG_NAME
            PREPEND "${GEN_FOLDER}/"
            OUTPUT_VARIABLE FLATCFG_PATHS)

        install(
            FILES ${FLATCFG_PATHS}
            DESTINATION ${INSTALL_FOLDER}/flatcfg
            COMPONENT ${THIS_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
            EXCLUDE_FROM_ALL)
    
        install(
            FILES ${FLATCFG_PATHS}
            DESTINATION ${INSTALL_FOLDER}/flatcfg
            COMPONENT COM_TEST_IT  
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
            EXCLUDE_FROM_ALL)
    endif()

    # If the cfg/pregen dir is present then override the generated files.

    set(PREGEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/pregen")
    file(GLOB_RECURSE PREGEN_FILES "${PREGEN_DIR}/*")
    foreach(PREGEN_FILE ${PREGEN_FILES})
        file(RELATIVE_PATH RELATIVE_PREGEN_FILE "${PREGEN_DIR}" "${PREGEN_FILE}")
        get_filename_component(PREGEN_FILE_DIR "${RELATIVE_PREGEN_FILE}" DIRECTORY)
        install(FILES "${PREGEN_FILE}" DESTINATION "${GEN_FOLDER}/${PREGEN_FILE_DIR}")
    endforeach(PREGEN_FILE ${PREGEN_FILES})

    # Install generated and/or overriden files.

    if(DSOMEIP_FILES_FS1)
        list(TRANSFORM DSOMEIP_FILES_FS1
            PREPEND "${GEN_FOLDER}/"
            OUTPUT_VARIABLE DSOMEIP_PATHS_FS1)
            
        install(
            FILES ${DSOMEIP_PATHS_FS1}
            DESTINATION ${INSTALL_FOLDER}/bin/FS1/config/
            COMPONENT ${THIS_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
        
        install(
            FILES ${DSOMEIP_PATHS_FS1}
            DESTINATION ${INSTALL_FOLDER}/bin/FS1/config/
            COMPONENT COM_TEST_IT 
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
    endif()

    if(DSOMEIP_FILES_FS2)
        list(TRANSFORM DSOMEIP_FILES_FS2
            PREPEND "${GEN_FOLDER}/"
            OUTPUT_VARIABLE DSOMEIP_PATHS_FS2)
        install(
            FILES ${DSOMEIP_PATHS_FS2}
            DESTINATION ${INSTALL_FOLDER}/bin/FS2/config/
            COMPONENT ${THIS_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)

        install(
            FILES ${DSOMEIP_PATHS_FS2}
            DESTINATION ${INSTALL_FOLDER}/bin/FS2/config/
            COMPONENT COM_TEST_IT 
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
    endif()

    if(DSOMEIP_FILES_FS3)
        list(TRANSFORM DSOMEIP_FILES_FS3
            PREPEND "${GEN_FOLDER}/"
            OUTPUT_VARIABLE DSOMEIP_PATHS_FS3)
        install(
            FILES ${DSOMEIP_PATHS_FS3}
            DESTINATION ${INSTALL_FOLDER}/bin/FS3/config/
            COMPONENT ${THIS_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)

        install(
            FILES ${DSOMEIP_PATHS_FS3}
            DESTINATION ${INSTALL_FOLDER}/bin/FS3/config/
            COMPONENT COM_TEST_IT 
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
    endif()

endfunction()
