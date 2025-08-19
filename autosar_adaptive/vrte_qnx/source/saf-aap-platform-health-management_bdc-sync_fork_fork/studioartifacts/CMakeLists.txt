#=================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=================================================================================

include(vrteb_fs_cli)

set(phm_model_dir ${CMAKE_SOURCE_DIR}/studioartifacts)
set(phm_model_dsl_dir ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls/)
set(phm_model_ftl_dir ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/ftls/)
set(phm_model_arxml_dir ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/arxml/)

# The custom commands (generate arxml, flatbuffer, flatbuffer header) are file based (see OUTPUT).
# CMAKE tries to build targets in parallel.
# This leads to multiple generation in parallel, since it is not a target but files.
# In order to avoid this behavior custom targets are created for each of the generations steps.
# In addition it allows for 'cmake --build _build --target <target>' to run a single generation step.

if(   BUILD_PACKAGE_DAEMON
   OR BUILD_PACKAGE_RECOVERY_LIB
   OR BUILD_PACKAGE_TEST_CT)
    # Generate arxml files from hadl files
    file(GLOB_RECURSE phm_model_input_hadl "${phm_model_dir}/*.hadl")
    add_custom_command(
        OUTPUT 
            ${phm_model_gen_dir}/RecoveryAction.arxml
            ${phm_model_gen_dir}/UserOfRecoveryAction.arxml
        COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs   
            -b ${phm_model_dir}
            -fp **.hadl 
            adesign 
            -o ${phm_model_gen_dir}
        DEPENDS ${phm_model_input_hadl}
        VERBATIM
    )

    add_custom_target(
        phm_model_gen_arxml 
        DEPENDS 
            ${phm_model_gen_dir}/RecoveryAction.arxml
            ${phm_model_gen_dir}/UserOfRecoveryAction.arxml
    )

    # Copy the generated RecoveryAction.arxml into the folder to the other static arxml files.
    # The file wil be updated, whenever the hadl generation produces a different output.
    add_custom_command(
        OUTPUT ${phm_model_arxml_dir}/phm-recoverylib-RecoveryAction-service-interface.arxml
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${phm_model_gen_dir}/RecoveryAction.arxml ${phm_model_arxml_dir}/phm-recoverylib-recoveryaction-service-interface.arxml
        DEPENDS ${phm_model_gen_dir}/RecoveryAction.arxml
        VERBATIM
    )
    add_custom_target(copy_recoveryaction_arxml ALL
        DEPENDS ${phm_model_arxml_dir}/phm-recoverylib-RecoveryAction-service-interface.arxml)

    # Generate com code from arxml files
    add_vrte_comapi_library(recovery_action_api
        PROXIES
            "xaap/vrte/saf/recovery/supervision/recoveryaction"
        SKELETONS
            "xaap/vrte/saf/recovery/supervision/recoveryaction"
        ARXMLS
            ${phm_model_gen_dir}/RecoveryAction.arxml
            ${phm_model_gen_dir}/UserOfRecoveryAction.arxml
        GEN_SRC
            ${phm_model_gen_dir}
    )
endif()

# Generate flatbuffer header
vrteb_generate_ecucfg(
    OUTDIR ${phm_model_gen_dir}/phm_model
    ECUCFG_LIB phm_model_gen_flatcfg_header_vrteb
    ARXML ""
    DSL ${phm_model_dsl_dir}/PHM.ecucfgdsl
    HEADER_SCHEMA ${phm_model_gen_dir}/phm_model/phm_flatcfg.fbs
    BINARY_SCHEMA ${phm_model_gen_dir}/phm_model/phm_flatcfg.fbs
    ECUCFG_COMMAND "flatc"
    TOOL_CMD_OPTIONS -fbs -json
    VERBOSE False
    GENERATE_CPP TRUE
)
vrteb_generate_ecucfg(
    OUTDIR ${phm_model_gen_dir}/phmcore_model
    ECUCFG_LIB phmcore_model_gen_flatcfg_header_vrteb
    ARXML ""
    DSL ${phm_model_dsl_dir}/PHMCORE.ecucfgdsl
    HEADER_SCHEMA ${phm_model_gen_dir}/phmcore_model/phmcore_flatcfg.fbs
    BINARY_SCHEMA ${phm_model_gen_dir}/phmcore_model/phmcore_flatcfg.fbs
    ECUCFG_COMMAND "flatc"
    TOOL_CMD_OPTIONS -fbs -json
    VERBOSE False
    GENERATE_CPP TRUE
)

add_custom_target(
    phm_model_gen_flatcfg_header
    DEPENDS
        phm_model_gen_flatcfg_header_vrteb
        phmcore_model_gen_flatcfg_header_vrteb
        ${phm_model_gen_dir}/phm_model/flatc/phm_flatcfg_generated.h
        ${phm_model_gen_dir}/phmcore_model/flatc/phmcore_flatcfg_generated.h
)

if(BUILD_PACKAGE_LIB)
    # Where to install DSL files in the conan package
    set(DSL_INSTALL_DIR "studioartifacts/dsls")
    # Install the DSL files to studioartifacts
    install(
    DIRECTORY
        ${phm_model_dsl_dir}
    DESTINATION "${DSL_INSTALL_DIR}"
    COMPONENT package_lib
    )

    # Where to install FTL files
    set(FTL_INSTALL_DIR "studioartifacts/ftls")
    # Install the FTL files to studioartifacts
    install(
    DIRECTORY ${phm_model_ftl_dir}
    DESTINATION "${FTL_INSTALL_DIR}"
    COMPONENT package_lib
    )
endif()

if(BUILD_PACKAGE_DAEMON)
    # Install the static arxml files for phm-daemon
    install(
        DIRECTORY ${phm_model_arxml_dir}
        DESTINATION "share/arxml"
        COMPONENT package_daemon
        FILES_MATCHING PATTERN "*.arxml"
    )

    # Install the m2m java file
    set(phm_m2m_dir ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/m2m/)
    install(
        DIRECTORY ${phm_m2m_dir}
        DESTINATION "share/CommunicationDeployment"
        COMPONENT package_daemon
    )
endif()