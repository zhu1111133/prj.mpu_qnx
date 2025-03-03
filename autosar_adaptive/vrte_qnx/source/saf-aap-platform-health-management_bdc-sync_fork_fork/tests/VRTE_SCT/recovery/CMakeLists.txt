#===============================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------
# copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#===============================================================================

file(GLOB_RECURSE phm_static_input_arxml "${PROJECT_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/arxml/*.arxml")
file(GLOB_RECURSE recovery_sct_arxml "${CMAKE_CURRENT_SOURCE_DIR}/model_ar-21-11/*.arxml")
set (all_arxmls ${phm_static_input_arxml} ${recovery_sct_arxml})
foreach(input_file ${all_arxmls})
    get_filename_component(filename ${input_file} NAME)
    configure_file(${input_file} ${CMAKE_CURRENT_BINARY_DIR}/arxml/${filename} COPYONLY)
endforeach()
# Workaround for #68010
file(REMOVE ${CMAKE_CURRENT_BINARY_DIR}/arxml/phm-rb_phmd-executable.arxml)
file(GLOB_RECURSE input_arxml "${CMAKE_CURRENT_BINARY_DIR}/arxml/*.arxml")

# Generate COMClient flatbuffer json from arxml files
include(vrteb_fs_cli)
vrteb_generate_ecucfg(
    OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/com_model
    ECUCFG_LIB ct_framework_com_flatc_gen_vrteb
    ARXML ${input_arxml}
    DSL ${com-communication-manager_COMCLIENT_DSLS}
    HEADER_SCHEMA ${CMAKE_CURRENT_BINARY_DIR}/com_model/comclient_flatcfg.fbs
    BINARY_SCHEMA ${CMAKE_CURRENT_BINARY_DIR}/com_model/comclient_flatcfg.fbs
    BINARY_JSON_DATA ${CMAKE_CURRENT_BINARY_DIR}/com_model/swcl/comclient_samplepublisherprocess__Swcl_flatcfg.json
    ECUCFG_COMMAND "flatc"
    TOOL_CMD_OPTIONS -fbs -json
    VERBOSE False
    GENERATE_CPP TRUE
)

phm_sct(NAME Recovery_SCT
    SRC_FILES 
        Recovery_SCT.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/phm/recoverynotification/recovery_action.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/phm/recoverynotification/RecoveryActionImpl.cpp
    LINKS
        recoverynotify
        recovery_action_api
        logging
        vrte::com-communication-manager
        # Required transitive dependencies of communication manager
        vrte::log-framework-if
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log/ara/log
)

add_dependencies(Recovery_SCT ct_framework_com_flatc_gen_vrteb_gen)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/com_model/flatc/swcl/comclient_samplepublisherprocess__Swcl_flatcfg.bin
    DESTINATION "tests/phm/component/etc/ecu-cfg/recovery"
    COMPONENT recovery_test_ct
)
