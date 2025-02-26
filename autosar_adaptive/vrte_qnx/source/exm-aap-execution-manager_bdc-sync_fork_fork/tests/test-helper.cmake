# Helper macro to set up basic settings and variables of an unit test,
# also set up the INSTALL directive

find_package(GTest CONFIG REQUIRED)
set(GTEST_LIBS GTest::gtest_main GTest::gmock_main)

macro(setup_unit_test_base)
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

    add_executable(${THIS_TEST_NAME})
    coverage_instrument_targets(VERBOSE TARGETS ${THIS_TEST_NAME})
    target_link_libraries(${THIS_TEST_NAME}
        PRIVATE GTest::gtest_main
        PRIVATE GTest::gmock_main
        ${core-types_LIBRARIES}
    )

    if(NOT ${TARGET} STREQUAL "QNX")
        message("LINUX")
        target_link_libraries(${THIS_TEST_NAME}
            PRIVATE rt
            PRIVATE pthread
        )
    endif()

    # # CodeCoverage
    # if(${DO_COVERAGE} MATCHES "TRUE")

    # # Add a test to the project to be run by ``ctest(1)``.
    # add_test(${THIS_TEST_NAME} COMMAND ${THIS_TEST_NAME})
    # # Instrument the executable to get codecoverage details.
    # include(vrteb_instrument_ctc)
    # vrteb_instrument_ctc(
    # TARGETS ${THIS_TEST_NAME}
    # SYM "_allInOne"
    # VERBOSE True
    # )
    # endif()
    add_dependencies(VRTE_UT
        ${THIS_TEST_NAME}
    )

    install(
        TARGETS ${THIS_TEST_NAME}
        DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/VRTE_UT
        COMPONENT ${THIS_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL
    )

    # Install UTs only
    install(
        TARGETS ${THIS_TEST_NAME}
        DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/bin/FS1
        COMPONENT VRTE_UT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL
    )
endmacro()

# Helper macro to set up basic settings and variables of a component test,
# also set up the INSTALL directive
macro(setup_component_test_base)
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

    add_executable(gtest_${THIS_TEST_NAME})

    target_link_libraries(gtest_${THIS_TEST_NAME}
        GTest::gtest_main
        GTest::gmock_main
        ${core-types_LIBRARIES}
    )

    add_dependencies(VRTE_CT
        gtest_${THIS_TEST_NAME}
    )

    install(
        TARGETS gtest_${THIS_TEST_NAME}
        DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/CT
        COMPONENT gtest_${THIS_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL
    )

    # Install CTs only
    install(
        TARGETS gtest_${THIS_TEST_NAME}
        DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/bin/FS1
        COMPONENT VRTE_CT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL
    )
endmacro()

# Function to create an EXM component test target (includes, links, etc.),
# also sets up the INSTALL directive
function(exm_ct)
    cmake_parse_arguments(EXM_CT
        ""
        "NAME"
        "SRC_FILES;INCLUDES;LINKS"
        ${ARGN}
        )

    add_executable(${EXM_CT_NAME}
        ${EXM_CT_SRC_FILES}
        ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
        )

    target_include_directories(${EXM_CT_NAME}
        BEFORE
        PRIVATE
            ${PROJECT_SOURCE_DIR}/tests/common/mocks
            ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/common
            ${EXM_CT_INCLUDES}
        )

    if (NOT ${TARGET} STREQUAL "QNX")
        set(ADDITIONAL_LINKS # Link rt and pthread if on Linux
                rt
                pthread
                )
    else()
        set(ADDITIONAL_LINKS) # no additional links for QNX
    endif()

    target_link_libraries(${EXM_CT_NAME}
        PRIVATE
            ${EXM_CT_LINKS}
            ${GTEST_LIBS}
            ${core-types_LIBRARIES}
            ${ADDITIONAL_LINKS}
        )

    install(
        TARGETS ${EXM_CT_NAME}
        DESTINATION ${INSTALL_FOLDER_CT}
        COMPONENT VRTE_CT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL
    )

    # Add the test as dependency to the build target
    add_dependencies(build_CT
        ${EXM_CT_NAME}
    )
endfunction()

# The initialization of the QTs 2.0 does not use a customized ExMConfig library, since the complete
# configuration is done via ARXML.
# the ExMConfig.so library still has to exist, but it gets compiled once, and deployed in {CMAKE_TOOLCAHIN_PREFIX}/lib
macro(init_qt_2_0)
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

    message(STATUS "Init QT: " ${THIS_TEST_NAME})

    add_custom_target(${THIS_TEST_NAME}-aux)

    add_dependencies(
        VRTE_BT ${THIS_TEST_NAME}-aux
    )
endmacro()

macro(init_qt)
    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    add_custom_target(${THIS_TEST_NAME}-aux)

    add_dependencies(
        VRTE_BT ${THIS_TEST_NAME}-aux
    )

    add_subdirectory(exm_config)
endmacro()

# Helper macro to generate manifests based on a given set of ARXML files
#
# Possible arguments:
# - ARXMLBASEDIR : base directory, where the ARXML files are located
# - OUTPUTDIR    : output directory for the generated files.
# Note: the output directory will contain all generated files from all Software Clusters and for all Functional Clusters.
# the separation of needed files and final output locations has to be done inside each QT configuration
# - SWCL         : name of the SoftwareCluster/s to generate the config for.
# Note: this is mandatory when generating flatcfg
# - TAG          : special tag for the targets created by the macro
# Note: this is useful when you try to generate two configurations with the same SoftwareCluster name
# - IGNOREWARNS  : used to ignore vrte_fs warnings in cases where we acknowledge them and we need to use a wrong configuration regardless
# Note: this tag is mandatory for test 070067_ExM_startup_machine_state_error_QT to work as intended.
macro(manifests_generation_2_0)
    cmake_parse_arguments(QT_APP "" "OUTPUTDIR;ARXMLBASEDIR;TAG;IGNOREWARNS" "SWCL" ${ARGN})

    message(STATUS "Generating manifests for : " ${THIS_TEST_NAME})

    if(DEFINED QT_APP_ARXMLBASEDIR)
        message(STATUS "  ARXML base directory : " ${QT_APP_ARXMLBASEDIR})
    endif()

    if(DEFINED QT_APP_OUTPUTDIR)
        message(STATUS "  output directory : " ${QT_APP_OUTPUTDIR})
    else()
        set(QT_APP_OUTPUTDIR ${QT_APP_ARXMLBASEDIR}/../../gen)
    endif()

    if(DEFINED QT_APP_TAG)
        message(STATUS "  Special tag used : " ${QT_APP_TAG})
    else()
        set(QT_APP_TAG "DEFAULT")
    endif()

    if(NOT DEFINED QT_APP_SWCL)
        message(FATAL_ERROR "SWCL not defined for " ${THIS_TEST_NAME})
    else()
        message(STATUS "  SWCL: " ${QT_APP_SWCL})
    endif()

    if(${CONFIG_TYPE} STREQUAL "ECUCFG")
        execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -b ${QT_APP_ARXMLBASEDIR} -fp **.arxml ecucfg -o ${QT_APP_OUTPUTDIR}
            RESULT_VARIABLE CMD_ERROR_1
            OUTPUT_FILE CMD_OUTPUT_1)

        MESSAGE(STATUS "VRTE_FS CMD_ERROR:" ${CMD_ERROR_1})
        MESSAGE(STATUS "VRTE_FS CMD_OUTPUT:" ${CMD_OUTPUT_1})
    elseif(${CONFIG_TYPE} STREQUAL "FLATBUFFER")
        # bring flatbuffers macros
        find_package(Flatbuffers REQUIRED)

        # delete QT_APP_OUTPUTDIR if it already exists
        if(EXISTS ${QT_APP_OUTPUTDIR})
            execute_process(COMMAND rm -rf ${QT_APP_OUTPUTDIR})
        endif()

        # generate fbs and json configuration for EXM, LOG and machine(it is used by DLT daemon)
        if(DEFINED(IGNOREWARNS))
            execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -b ${QT_APP_ARXMLBASEDIR} -fp **.arxml --ignore-constraints ${IGNOREWARNS} flatbuffers -o ${QT_APP_OUTPUTDIR}/vrte_fs -dsls ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/DSLs
                RESULT_VARIABLE CMD_ERROR_1
                OUTPUT_FILE CMD_OUTPUT_1)
        else()
            execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -b ${QT_APP_ARXMLBASEDIR} -fp **.arxml flatbuffers -o ${QT_APP_OUTPUTDIR}/vrte_fs -dsls ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/DSLs
                RESULT_VARIABLE CMD_ERROR_1
                OUTPUT_FILE CMD_OUTPUT_1)
        endif()

        # set fbs for EXM and LOG
        set(EXM_FBS "${QT_APP_OUTPUTDIR}/vrte_fs/exm_flatcfg.fbs")
        set(LOG_FBS "${QT_APP_OUTPUTDIR}/vrte_fs/log_flatcfg.fbs")
        set(DLTD_FBS "${QT_APP_OUTPUTDIR}/vrte_fs/dltd_flatcfg.fbs")
        set(PHM_FBS "${QT_APP_OUTPUTDIR}/vrte_fs/phm_flatcfg.fbs")
        set(UCMSIPC_FBS "${QT_APP_OUTPUTDIR}/vrte_fs/ucmsipc_flatcfg.fbs")
        
        message(STATUS "  EXM_FBS: " ${EXM_FBS})
        message(STATUS "  LOG_FBS: " ${LOG_FBS})
        message(STATUS "  DLTD_FBS: " ${DLTD_FBS})
        message(STATUS "  PHM_FBS: " ${PHM_FBS})
        message(STATUS "  UCMSIPC_FBS: " ${UCMSIPC_FBS})

        # go through all the SWCLs that the user wants the bin generated for
        foreach(SWCL ${QT_APP_SWCL})
            string(TOLOWER ${SWCL} SWCL_LC)

            # first check if the jsons were generated for this swcl(in case of a bad configuration)
            if(NOT EXISTS ${QT_APP_OUTPUTDIR}/vrte_fs/${SWCL_LC})
                message(FATAL_ERROR "SWCL ${SWCL}  not generated  by the configuration of ${THIS_TEST_NAME}")
            endif()

            # gathering all the jsons for the current SWCL
            set(EXM_JSON "${QT_APP_OUTPUTDIR}/vrte_fs/${SWCL_LC}/exm__${SWCL}_flatcfg.json")

            set(PHM_JSON "${QT_APP_OUTPUTDIR}/vrte_fs/${SWCL_LC}/phm_rb_exmd__${SWCL}_flatcfg.json")

            set(UCMSIPC_JSON "${QT_APP_OUTPUTDIR}/vrte_fs/${SWCL_LC}/ucmsipc__SWCL_ExM_QT_flatcfg.json")

            file(GLOB LOG_JSONs "${QT_APP_OUTPUTDIR}/vrte_fs/${SWCL_LC}/log_*__${SWCL}_flatcfg.json")

            message(STATUS "  EXM_JSON: " ${EXM_JSON})
            message(STATUS "  PHM_JSON: " ${PHM_JSON})
            message(STATUS "  UCMSIPC_JSON: " ${UCMSIPC_JSON})
            message(STATUS "  LOG_JSONs: " ${LOG_JSONs})
            

            # Create all flatbuffers binaries for the current SWCL
            flatbuffers_generate_binary_files(
                TARGET
                "${THIS_TEST_NAME}_${QT_APP_TAG}_EXM_${SWCL}_BIN"
                SCHEMA
                ${EXM_FBS}
                JSON_FILES
                ${EXM_JSON}
                OUTPUT_DIR
                ${QT_APP_OUTPUTDIR}/bins/${SWCL}/exm
            )

            flatbuffers_generate_binary_files(
                TARGET
                "${THIS_TEST_NAME}_${QT_APP_TAG}_PHM_${SWCL}_BIN"
                SCHEMA
                ${PHM_FBS}
                JSON_FILES
                ${PHM_JSON}
                OUTPUT_DIR
                ${QT_APP_OUTPUTDIR}/bins/${SWCL}/phm
            )

            flatbuffers_generate_binary_files(
                TARGET
                "${THIS_TEST_NAME}_${QT_APP_TAG}_UCMS_IPC_${SWCL}_BIN"
                SCHEMA
                ${UCMSIPC_FBS}
                JSON_FILES
                ${UCMSIPC_JSON}
                OUTPUT_DIR
                ${QT_APP_OUTPUTDIR}/bins/${SWCL}/ucms-ipc
            )

            flatbuffers_generate_binary_files(
                TARGET
                "${THIS_TEST_NAME}_${QT_APP_TAG}_LOG_${SWCL}_BINs"
                SCHEMA
                ${LOG_FBS}
                JSON_FILES
                ${LOG_JSONs}
                OUTPUT_DIR
                ${QT_APP_OUTPUTDIR}/bins/${SWCL}/log
            )

        endforeach()

        # all QTs only have one machine configured
        flatbuffers_generate_binary_files(
            TARGET
            "${THIS_TEST_NAME}_${QT_APP_TAG}_DLTD_QT_AM_MACHINE_BIN"
            SCHEMA
            ${DLTD_FBS}
            JSON_FILES
            ${QT_APP_OUTPUTDIR}/vrte_fs/qt_am_machine/dltd__qt_am_machine_flatcfg.json
            OUTPUT_DIR
            ${QT_APP_OUTPUTDIR}/bins/qt_am_machine/dltd
        )

    elseif(${CONFIG_TYPE} STREQUAL "MANUAL")
    # Nothing specific to be done for manual config
    else()
        message(FATAL_ERROR "Unknown configuration type: ${CONFIG_TYPE}")
    endif()
endmacro()

# Helper macro to set up basic settings and variables of a qualification test,
# also set up the INSTALL directive
macro(setup_qualification_test_base)
    init_qt()

    if(${CONFIG_TYPE} STREQUAL "ECUCFG")
        # generating manifests based on given ARXML files
        manifests_generation_2_0(
            ARXMLBASEDIR ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
            OUTPUTDIR ${CMAKE_CURRENT_SOURCE_DIR}/gen
        )

        set(ECUCFG_NODEDATA_PATH "${ECUCFG_LIB_INCLUDE_DIR}/..")

        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gen/EXM__nodeData.ecucfg")
            set(ECUCFG_DATA ${CMAKE_CURRENT_SOURCE_DIR}/gen/EXM___nodeData.ecucfg)
        else()
            set(ECUCFG_DATA ${CMAKE_CURRENT_SOURCE_DIR}/gen/prp_class1_swcl/EXM__prp_class1_swcl_nodeData.ecucfg)
        endif()

        install(FILES ${ECUCFG_AAP_ECU_CONFIGURATION_LIBRARIES} DESTINATION tests/VRTE_BT/${THIS_TEST_NAME})

        install(FILES ${ECUCFG_DATA} DESTINATION tests/VRTE_BT/${THIS_TEST_NAME}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11)

        # ##############################################################################################
        # Install common mocks
        if(NOT ${LOGGER_TYPE} STREQUAL "ARALOG")
            install(TARGETS mock_librb-aralog DESTINATION tests/VRTE_BT/${THIS_TEST_NAME} COMPONENT VRTE_BT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
        endif()

    elseif(${CONFIG_TYPE} STREQUAL "MANUAL" OR ${CONFIG_TYPE} STREQUAL "FLATBUFFER")
    # Nothing specific to be done for manual config
    else()
        message(FATAL_ERROR "Unknown configuration type: ${CONFIG_TYPE}")
    endif()
endmacro()

# Helper function to setup an app for the qualification test
#
# This function executes common code required for adding and installing an int test configuration.
# It expects the following variables to be set before getting called:
# - TARGET : The name of the created executable
# - SOURCES : A list of cpp files to be added as sources
# - LIBRARIES : A list of additional libraries to be linked
#
macro(setup_qt_application_2_0)
    cmake_parse_arguments(QT_APP "" "TARGET;SUBFOLDER" "SOURCES;LIBRARIES;INCLUDES" ${ARGN})

    add_executable(${QT_APP_TARGET} ${QT_APP_SOURCES})

    message(STATUS "Creating executable: " ${QT_APP_TARGET})

    #
    # Adding the app as a dependency to the VRTE_BT target
    #
    add_dependencies(
        ${THIS_TEST_NAME}-aux ${QT_APP_TARGET}
    )

    target_include_directories(${QT_APP_TARGET} BEFORE PRIVATE ${QT_APP_INCLUDES})

    target_link_libraries(${QT_APP_TARGET}
        ${QT_APP_LIBRARIES}
        $<$<PLATFORM_ID:Linux>:pthread> # # library needed for Linux, not for QNX
        $<$<PLATFORM_ID:Linux>:rt> # # library needed for Linux, not for QNX
        ${core-types_LIBRARIES}
    )

    # the installation path
    message(STATUS "Installing executable: " ${QT_APP_TARGET} " in " ${QT_APP_SUBFOLDER})
    install(
        TARGETS ${QT_APP_TARGET}
        DESTINATION ${QT_APP_SUBFOLDER}
        COMPONENT VRTE_BT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    )
endmacro()

# Helper function to setup an app for the qualification test
#
# This function executes common code required for adding and installing an int test configuration.
# It expects the following variables to be set before getting called:
# - TARGET : The name of the created executable
# - SOURCES : A list of cpp files to be added as sources
# - LIBRARIES : A list of additional libraries to be linked
#
macro(setup_qt_application)
    cmake_parse_arguments(QT_APP "" "TARGET;SUBFOLDER" "SOURCES;LIBRARIES;INCLUDES" ${ARGN})

    add_executable(${QT_APP_TARGET} ${QT_APP_SOURCES})

    #
    # Adding the app as a dependency to the VRTE_BT target
    #
    add_dependencies(
        ${THIS_TEST_NAME}-aux ${QT_APP_TARGET}
    )

    target_include_directories(${QT_APP_TARGET} PUBLIC ${QT_APP_INCLUDES})

    target_link_libraries(${QT_APP_TARGET}
        EXM::TEST_SUPPORT
        EXM::TEST_COMMON
        ${QT_APP_LIBRARIES}
        ${core-types_LIBRARIES}
    )

    install(
        TARGETS ${QT_APP_TARGET}
        DESTINATION tests/VRTE_BT/${THIS_TEST_NAME}/${QT_APP_SUBFOLDER}
        COMPONENT VRTE_BT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    )
endmacro()

# Helper macro to set basic variables of an INT test.
#
# This macro sets a couple of common variables of an INT test, which will
# be used in subfolders.
macro(setup_int_test_base)
    # Common settings, which are used in subdirectories of the test
    get_filename_component(CURRENT_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(INSTALL_FOLDER "share/tests/${CURRENT_TEST_TYPE}/${CURRENT_TEST_NAME}")
    set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

    # Set a custom target, which can be used to build the INT test including dependencies
    # Need to add this to the ALL target, because it's linked against ecucfg and dsomeip
    add_custom_target(${CURRENT_TEST_NAME} ALL)
    add_dependencies(${CURRENT_TEST_NAME}
        roudi_json
        someip_domain_gateway)

    # Add the current test to the list of all INT tests
    add_dependencies(${CURRENT_TEST_TYPE}
        ${CURRENT_TEST_NAME})
endmacro()

# Helper function to add and install the generated files of an INT test.
#
# This function executes common code required for adding and installing an int test configuration.
# It expects the following variables to be set before getting called:
# - CURRENT_TEST_NAME: Name of the current int test
# - GEN_FOLDER: Build destination for generated files
# - INSTALL_FOLDER: Install destination for built executables and generated files
# - PROXIES: List of proxies, which will be generated by the VRTE FS CLI
# - SKELETONS: List of skeletons, which will be generated by the VRTE FS CLI
# - DSOMEIP_FILES_FS<x>: DSOMEIP files, which will be generated by the VRTE FS CLI
# - ARXML_FILES: ARXML input files to the VRTE FS CLI
function(setup_int_test_gen)
    # ###########################################
    # Add targets for generated files
    # ###########################################
    add_vrte_comapi_library(${CURRENT_TEST_NAME}_comapi
        PROXIES
        ${PROXIES}
        SKELETONS
        ${SKELETONS}
        ARXMLS
        ${ARXML_FILES}
        GEN_SRC
        ${GEN_FOLDER}
    )

    add_vrte_ecucfg_config(${CURRENT_TEST_NAME}_ecucfg
        ARXMLS
        ${ARXML_FILES}
        GEN_DIR
        ${GEN_FOLDER}
    )
endfunction()
