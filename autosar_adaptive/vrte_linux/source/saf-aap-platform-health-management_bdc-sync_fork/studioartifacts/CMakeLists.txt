#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

include(vrteb_fs_cli)

set(phm_model_dir ${CMAKE_SOURCE_DIR}/studioartifacts)
set(phm_model_dsl_dir ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls/)
set(phm_model_ftl_dir ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/ftls/)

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

    # Generate com code from arxml files
    add_vrte_comapi_library(recovery_action_api
        PROXIES
            "bosch/vrte/saf/recovery/supervision/recoveryaction"
        SKELETONS
            "bosch/vrte/saf/recovery/supervision/recoveryaction"
        ARXMLS
            ${phm_model_gen_dir}/RecoveryAction.arxml
            ${phm_model_gen_dir}/UserOfRecoveryAction.arxml
        GEN_SRC
            ${phm_model_gen_dir}
    )
endif()

# Generate flatbuffer header
vrteb_generate_ecucfg(
    OUTDIR ${phm_model_gen_dir}
    ECUCFG_LIB phm_model_gen_flatcfg_header_vrteb
    ARXML ""
    DSL ${phm_model_dsl_dir}/PHM.ecucfgdsl
    HEADER_SCHEMA ${phm_model_gen_dir}/phm_flatcfg.fbs
    BINARY_SCHEMA ${phm_model_gen_dir}/phm_flatcfg.fbs
    ECUCFG_COMMAND "flatbuffers"
    VERBOSE False
)
vrteb_generate_ecucfg(
    OUTDIR ${phm_model_gen_dir}
    ECUCFG_LIB phmcore_model_gen_flatcfg_header_vrteb
    ARXML ""
    DSL ${phm_model_dsl_dir}/PHMCORE.ecucfgdsl
    HEADER_SCHEMA ${phm_model_gen_dir}/phmcore_flatcfg.fbs
    BINARY_SCHEMA ${phm_model_gen_dir}/phmcore_flatcfg.fbs
    ECUCFG_COMMAND "flatbuffers"
    VERBOSE False
)

add_custom_target(
    phm_model_gen_flatcfg_header
    DEPENDS
        phm_model_gen_flatcfg_header_vrteb
        phmcore_model_gen_flatcfg_header_vrteb
        ${phm_model_gen_dir}/flatc/phm_flatcfg_generated.h
        ${phm_model_gen_dir}/flatc/phmcore_flatcfg_generated.h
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