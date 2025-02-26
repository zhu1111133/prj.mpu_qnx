
# Helper macro to set up basic settings and variables of an unit test,
# also set up the INSTALL directive
macro(setup_unit_test_base)
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

    add_executable(${THIS_TEST_NAME})

    target_link_libraries(${THIS_TEST_NAME} PRIVATE
        GTest::gtest_main
        GTest::gmock_main
        com_fake_ut
    )

    # Hack to always fake com logging facilities.
    # This way the fake headers don't need to be included explicitly.
    target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${PROJECT_SOURCE_DIR}/tests/common/fake_ut
    )

    if(NOT ${TARGET} STREQUAL "QNX")
        message("LINUX")
        target_link_libraries(${THIS_TEST_NAME} rt pthread)
    endif()

    # CodeCoverage
    if(COM_ENABLE_COVERAGE_CTC)
        UNIT_TEST_CODE_COVERAGE(${THIS_TEST_NAME})
    endif()

    # add_dependencies(${THIS_TEST_NAME}
    #     com-communication-manager
    # )

    add_dependencies(${THIS_TEST_NAME}
        com_client_flatcfg_files
    )

    add_dependencies(UTs
        ${THIS_TEST_NAME}
    )

    install(
        TARGETS ${THIS_TEST_NAME}
        DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/bin/FS1
        COMPONENT ${THIS_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL
    )

    #Install UTs only
    install(
        TARGETS ${THIS_TEST_NAME}
        DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/bin/FS1
        COMPONENT COM_TEST_UT 
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL
    )
endmacro()


# Helper macro to set up basic settings and variables of a component test,
# also set up the INSTALL directive
macro(setup_component_test_base)
    # Common settings, which are used in subdirectories of the test
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(INSTALL_FOLDER "share/tests/VRTE_${CURRENT_TEST_TYPE}/${THIS_TEST_NAME}")
    set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

    # Set a custom target, which can be used to build the component test including dependencies
    # Need to add this to the ALL target, because it's linked against ecucfg and dsomeip
    add_custom_target(${THIS_TEST_NAME} ALL)
    
    # TODO: Make dependencies more fine-granular
    add_dependencies(${THIS_TEST_NAME}
        arapipcd
        someip_domain_gateway
        common_log_flatcfg
        com-communication-manager
    )

    add_dependencies(${CURRENT_TEST_TYPE}s
        ${THIS_TEST_NAME})
endmacro()


# Helper macro to set basic variables of a Binary test.
#
# This macro sets a couple of common variables of a Binary test, which will
# be used in subfolders.
macro(setup_binary_test_base)
    
    # Common settings, which are used in subdirectories of the test
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(INSTALL_FOLDER "share/tests/VRTE_${CURRENT_TEST_TYPE}/${THIS_TEST_NAME}")
    set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

    # Set a custom target, which can be used to build the Binary test including dependencies
    # Need to add this to the ALL target, because it's linked against ecucfg and dsomeip
    add_custom_target(${THIS_TEST_NAME} ALL)
    
    # TODO: Add someip gw dependency only for some/ip tests
    add_dependencies(${THIS_TEST_NAME}
        arapipcd
        someip_domain_gateway
        common_log_flatcfg
        com-communication-manager
    )

    # Add the current test to the list of all Binary tests
    add_dependencies(${CURRENT_TEST_TYPE}s
        ${THIS_TEST_NAME})

    ############################################
    # Install the log cfgs for com binaries
    ############################################
    if(NOT SKIP_LOG)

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
            COMPONENT COM_TEST_BT
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
            EXCLUDE_FROM_ALL)
    endif()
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

macro(install_all_gen)
    if(NOT IPC_TEST OR (SWCL AND PROCS))
        install_flatbuffers(COM_TEST_BT ${GEN_FOLDER}/flatcfg/ ${INSTALL_FOLDER}/flatcfg/)
        install_flatbuffers(COM_TEST_BT ${GEN_FOLDER_EX}/flatcfg/ ${INSTALL_FOLDER}/flatcfg/)
    endif()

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
            COMPONENT COM_TEST_BT 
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
            COMPONENT COM_TEST_BT 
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
            COMPONENT COM_TEST_BT 
            PERMISSIONS OWNER_READ OWNER_WRITE
            EXCLUDE_FROM_ALL)
    endif()
endmacro()

macro(install_test_app app_name machine_name)
    install(
        TARGETS ${app_name}
        DESTINATION ${INSTALL_FOLDER}/bin/${machine_name}
        COMPONENT ${BASE_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)

    install(
        TARGETS ${app_name}
        DESTINATION ${INSTALL_FOLDER}/bin/${machine_name}
        COMPONENT COM_TEST_BT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)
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

    add_dependencies(${THIS_TEST_NAME} ${_ARGS_EXECUTABLE_NAME})
    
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


# Helper function to add and install the generated files of a Binary test.
#
# This function executes common code required for adding and installing a binary test configuration.
# It expects the following variables to be set before getting called:
# - THIS_TEST_NAME: Name of the current binary test
# - GEN_FOLDER: Build destination for generated files
# - INSTALL_FOLDER: Install destination for built executables and generated files
# - PROXIES: List of proxies, which will be generated by the VRTE FS CLI
# - SKELETONS: List of skeletons, which will be generated by the VRTE FS CLI
# - DSOMEIP_FILES_FS<x>: DSOMEIP files, which will be generated by the VRTE FS CLI
# - ARXML_FILES: ARXML input files to the VRTE FS CLI
function(setup_binary_test_gen)

    ############################################
    # Add targets for generated files
    ############################################

    comtest_add_common_arxmls()

    if(NOT SKIP_COMAPI)
        add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
            PROXIES
                ${PROXIES}
            SKELETONS
                ${SKELETONS}
            ARXMLS
                ${ARXML_FILES}
            GEN_SRC
                ${GEN_FOLDER}
        )
    endif()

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

    if(IAM_TEST)
        add_vrte_iam_proc_flatcfg_config(
            ${THIS_TEST_NAME}_iam_flatcfg
            SWCL
                ${SWCL}
            ARXMLS
                ${ARXML_FILES}
            GEN_DIR
                ${GEN_FOLDER}/flatcfg/arapipcd
            VERBOSE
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

    # Add include directory of implemented error domain header files to the target.
    # This is necessary as workaround as long as the error domains are not generated by the tool.
    if(NOT SKIP_COMAPI)
        target_include_directories(${THIS_TEST_NAME}_comapi
            PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
    endif()

    ##################################################################
    # Set dependencies to ecucfg and dsomeip and the common log ecucfg
    ##################################################################
    
    if(NOT SKIP_FLATCFG_DEPENDANCY)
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

        if(IAM_TEST)
            add_dependencies(${THIS_TEST_NAME}
            ${THIS_TEST_NAME}_iam_flatcfg)
        endif()
    
        if(DSOMEIP_FILES_FS1 OR DSOMEIP_FILES_FS2 OR DSOMEIP_FILES_FS3)
            add_dependencies(${THIS_TEST_NAME}
                ${THIS_TEST_NAME}_dsomeip)
            # Workaround to reduce the no. of parallel vrte_fs_processor executions:
            # Make dsomeip depend on ecucfg
            add_dependencies(${THIS_TEST_NAME}_dsomeip
                ${THIS_TEST_NAME}_flatcfg)
        endif()
    endif()

    ############################################
    # Install the generated files
    ############################################

    install_all_gen()

endfunction()

# Helper function to add common arxmls
macro(comtest_add_common_arxmls)
    list(APPEND ARXML_FILES "${TEST_COMMON_ARXMLS}")
endmacro(comtest_add_common_arxmls)


# Helper function to setup test controller variables for IPC
macro(comtest_add_test_controller_ipc)
    list(APPEND PROXIES "com/testing/testcontroller")
    list(APPEND SKELETONS "com/testing/testcontroller")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_INTERFACE}")
    list(REMOVE_DUPLICATES PROXIES)
    list(REMOVE_DUPLICATES SKELETONS)
endmacro(comtest_add_test_controller_ipc)

# Helper function to setup test controller variables for Explicit IPC
macro(comtest_add_test_controller_explicit_ipc)
    list(APPEND PROXIES "com/testing/testcontroller")
    list(APPEND SKELETONS "com/testing/testcontroller")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_INTERFACE}")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_IPC_INTERFACE_DEPLOYMENT}")
    list(REMOVE_DUPLICATES PROXIES)
    list(REMOVE_DUPLICATES SKELETONS)
endmacro(comtest_add_test_controller_explicit_ipc)

# Helper function to setup test controller variables for Explicit IPC
macro(comtest_add_test_controller2_explicit_ipc)
    list(APPEND PROXIES "com/testing/testcontroller")
    list(APPEND SKELETONS "com/testing/testcontroller")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_INTERFACE}")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER2_IPC_INTERFACE_DEPLOYMENT}")
    list(REMOVE_DUPLICATES PROXIES)
    list(REMOVE_DUPLICATES SKELETONS)
endmacro(comtest_add_test_controller2_explicit_ipc)

# Helper function to setup test controller variables for SOME/IP
macro(comtest_add_test_controller_someip)
    list(APPEND PROXIES "com/testing/testcontroller")
    list(APPEND SKELETONS "com/testing/testcontroller")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_INTERFACE}")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_FS2_SOMEIP_INTERFACE_DEPLOYMENT}")
    list(REMOVE_DUPLICATES PROXIES)
    list(REMOVE_DUPLICATES SKELETONS)
endmacro(comtest_add_test_controller_someip)

# Helper function to setup test controller variables for SOME/IP
macro(comtest_add_test_controller_FS1_someip)
    list(APPEND PROXIES "com/testing/testcontroller")
    list(APPEND SKELETONS "com/testing/testcontroller")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_INTERFACE}")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_FS1_SOMEIP_INTERFACE_DEPLOYMENT}")
    list(REMOVE_DUPLICATES PROXIES)
    list(REMOVE_DUPLICATES SKELETONS)
endmacro(comtest_add_test_controller_someip)

# Helper function to setup test controller variables for SOME/IP
macro(comtest_add_test_controller2_FS1_someip)
    list(APPEND PROXIES "com/testing/testcontroller")
    list(APPEND SKELETONS "com/testing/testcontroller")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER_INTERFACE}")
    list(APPEND ARXML_FILES "${TEST_CONTROLLER2_SOMEIP_INTERFACE_DEPLOYMENT}")
    list(REMOVE_DUPLICATES PROXIES)
    list(REMOVE_DUPLICATES SKELETONS)
endmacro(comtest_add_test_controller2_FS1_someip)
