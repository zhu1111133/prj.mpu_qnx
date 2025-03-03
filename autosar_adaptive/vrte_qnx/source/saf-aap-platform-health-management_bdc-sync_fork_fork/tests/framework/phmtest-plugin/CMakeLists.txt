# =================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2021-2024, by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

include(vrteb_fs_cli)
find_package(log-cfg-adaptor CONFIG REQUIRED)

# Setup path for flatbuffer generation
set(bt_framework_flatcfg_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_BT/phm)
set(bt_framework_flatcfg_arxml_dir ${CMAKE_SOURCE_DIR}/tests/framework/phmtest-plugin/model_${ARA_VERSION})
set(bt_framework_flatcfg_phm_dsl ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls/PHM.ecucfgdsl)
set(bt_framework_flatcfg_phmcore_dsl ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls/PHMCORE.ecucfgdsl)
set(bt_framework_flatcfg_log_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_BT/log)

set(DSL_SWCL "${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_SWCL.ecucfgdsl")
set(DSL_MACHINE "${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_MACHINE.ecucfgdsl")
set(TEST_MACHINE_NAME "testframework_machine")

# ARXML project for binary tests
file(GLOB_RECURSE bt_framework_flatcfg_input_arxml "${bt_framework_flatcfg_arxml_dir}/*.arxml")
# ARXML project for generating different variations of the machine configuration
file(GLOB_RECURSE bt_framework_flatcfg_machine_configs_arxml "${PROJECT_SOURCE_DIR}/tests/framework/phmtest-plugin/machine_configs/*.arxml")
# Include static ARXML files for PHM into the list of BT ARXMLs
file(GLOB_RECURSE phm_static_input_arxml "${PROJECT_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/arxml/*.arxml")
list(APPEND bt_framework_flatcfg_input_arxml ${bt_framework_flatcfg_input_arxml} ${phm_static_input_arxml})

# Execute the model2model transformation for generating RecoveryAction IPC Deployment
# Workaround for #68010, arxmls for modelupdate command need to have same base directory
foreach(input_file ${bt_framework_flatcfg_input_arxml})
    get_filename_component(filename ${input_file} NAME)
    configure_file(${input_file} ${bt_framework_flatcfg_gen_dir}/arxml/${filename} COPYONLY)
endforeach()

add_custom_command(
    COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -d -b ${bt_framework_flatcfg_gen_dir}/arxml -fp **.arxml modelupdate -j ${PROJECT_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/m2m/src/xaap/phm/CommunicationDeployment.java -o ${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen
    DEPENDS ${bt_framework_flatcfg_input_arxml}
    COMMENT "Generating RecoveryAction IPC Deployment ARXMLs"
    OUTPUT 
        ${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-deployment-PhmTestFrameworkA-testframework_machine.arxml
        ${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-deployment-PhmTestFrameworkBase-testframework_machine.arxml
        ${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-design.arxml
    VERBATIM
)

add_custom_target(m2m_gen
    DEPENDS
        ${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-deployment-PhmTestFrameworkA-testframework_machine.arxml
        ${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-deployment-PhmTestFrameworkBase-testframework_machine.arxml
        ${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-design.arxml
)

file(GLOB_RECURSE bt_framework_arxml_all "${bt_framework_flatcfg_gen_dir}/arxml/*.arxml")
list(APPEND bt_framework_arxml_all "${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-deployment-PhmTestFrameworkA-testframework_machine.arxml")
list(APPEND bt_framework_arxml_all "${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-deployment-PhmTestFrameworkBase-testframework_machine.arxml")
list(APPEND bt_framework_arxml_all "${bt_framework_flatcfg_gen_dir}/arxml/m2m_gen/Cfgara-phm-design.arxml")

# Generate PHM flatbuffer json from arxml files
vrteb_generate_ecucfg(
    OUTDIR ${bt_framework_flatcfg_gen_dir}/phm_model
    ECUCFG_LIB bt_framework_phm_flatc_gen
    ARXML ${bt_framework_arxml_all}
    DSL ${bt_framework_flatcfg_phm_dsl}
    HEADER_SCHEMA ${bt_framework_flatcfg_gen_dir}/phm_model/phm_flatcfg.fbs
    BINARY_SCHEMA ${bt_framework_flatcfg_gen_dir}/phm_model/phm_flatcfg.fbs
    BINARY_JSON_DATA
        ${bt_framework_flatcfg_gen_dir}/phm_model/phmtestframeworka/phm__PhmTestFrameworkA_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phm_model/phmtestframeworka/phm_librb_phmtest_process_0__PhmTestFrameworkA_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phm_model/phmtestframeworka/phm_librb_phmtest_process_1__PhmTestFrameworkA_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phm_model/phmtestframeworka/phm_librb_phmtest_process_2__PhmTestFrameworkA_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phm_model/phmtestframeworka/phm_librb_phmtest_process_3__PhmTestFrameworkA_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phm_model/phmtestframeworka/phm_stm_fake_process__PhmTestFrameworkA_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phm_model/phmtestframeworka/phm_exm_fake_process__PhmTestFrameworkA_flatcfg.json
    ECUCFG_COMMAND "flatc"
    TOOL_CMD_OPTIONS -fbs -json
    VERBOSE False
    GENERATE_CPP TRUE
)

# Generate COMClient flatbuffer json from arxml files
vrteb_generate_ecucfg(
    OUTDIR ${bt_framework_flatcfg_gen_dir}/com_model
    ECUCFG_LIB bt_framework_com_flatc_gen
    ARXML ${bt_framework_arxml_all}
    DSL ${com-communication-manager_COMCLIENT_DSLS}
    HEADER_SCHEMA ${bt_framework_flatcfg_gen_dir}/com_model/comclient_flatcfg.fbs
    BINARY_SCHEMA ${bt_framework_flatcfg_gen_dir}/com_model/comclient_flatcfg.fbs
    BINARY_JSON_DATA
        ${bt_framework_flatcfg_gen_dir}/com_model/phmtestframeworka/comclient_stm_fake_process__PhmTestFrameworkA_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/com_model/phmtestframeworkbase/comclient_rb_phmd__PhmTestFrameworkBase_flatcfg.json
    ECUCFG_COMMAND "flatc"
    TOOL_CMD_OPTIONS -fbs -json
    VERBOSE False
    GENERATE_CPP TRUE
)

# Generate PHMCORE flatbuffer json from arxml files
vrteb_generate_ecucfg(
    OUTDIR ${bt_framework_flatcfg_gen_dir}/phmcore_model
    ECUCFG_LIB bt_framework_phmcore_flatc_gen
    ARXML ${bt_framework_arxml_all}
    DSL ${bt_framework_flatcfg_phmcore_dsl}
    HEADER_SCHEMA ${bt_framework_flatcfg_gen_dir}/phmcore_model/phmcore_flatcfg.fbs
    BINARY_SCHEMA ${bt_framework_flatcfg_gen_dir}/phmcore_model/phmcore_flatcfg.fbs
    BINARY_JSON_DATA
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/phmtestframeworkbase/phmcore__PhmTestFrameworkBase_flatcfg.json
    ECUCFG_COMMAND "flatc"
    TOOL_CMD_OPTIONS -fbs -json
    VERBOSE False
    GENERATE_CPP TRUE
)

# Generate different variations of the machine config from arxml files
vrteb_generate_ecucfg(
    OUTDIR ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs
    ECUCFG_LIB bt_framework_phmcore_flatc_machine_configs_gen
    ARXML ${bt_framework_flatcfg_machine_configs_arxml}
    DSL ${bt_framework_flatcfg_phmcore_dsl}
    HEADER_SCHEMA ${bt_framework_flatcfg_gen_dir}/phmcore_model/phmcore_flatcfg.fbs
    BINARY_SCHEMA ${bt_framework_flatcfg_gen_dir}/phmcore_model/phmcore_flatcfg.fbs
    ECUCFG_COMMAND "flatc"
    TOOL_CMD_OPTIONS -fbs -json
    BINARY_JSON_DATA
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_10ms/phmcore__swcl_10ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_11ms/phmcore__swcl_11ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_25ms/phmcore__swcl_25ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_50ms/phmcore__swcl_50ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_100ms/phmcore__swcl_100ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_500ms/phmcore__swcl_500ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_3000ms/phmcore__swcl_3000ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_50000ms/phmcore__swcl_50000ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_59999ms/phmcore__swcl_59999ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_60000ms/phmcore__swcl_60000ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_20ms_wdg_100ms/phmcore__swcl_20ms_wdg_100ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_500ms_wdg_1000ms/phmcore__swcl_500ms_wdg_1000ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_500ms_wdg_30000ms/phmcore__swcl_500ms_wdg_30000ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_500ms_wdg_1000ms_nowayout/phmcore__swcl_500ms_wdg_1000ms_nowayout_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_500ms_wdg_1000ms_magicclose/phmcore__swcl_500ms_wdg_1000ms_magicclose_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_1000ms_wdg_2000ms_wdg_2000ms/phmcore__swcl_1000ms_wdg_2000ms_wdg_2000ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_1000ms_wdg_2000ms_wdg_2000ms_wdg_2000ms/phmcore__swcl_1000ms_wdg_2000ms_wdg_2000ms_wdg_2000ms_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_1000ms_wdg_2000ms_wdg_2000ms_single_deactivate/phmcore__swcl_1000ms_wdg_2000ms_wdg_2000ms_single_deactivate_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_config_loader_test/phmcore__swcl_config_loader_test_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_shutdown_enabled/phmcore__swcl_shutdown_enabled_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_shutdown_disabled/phmcore__swcl_shutdown_disabled_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_1000ms_small_alive_buffer/phmcore__swcl_1000ms_small_alive_buffer_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_10ms_large_supervision_buffer/phmcore__swcl_10ms_large_supervision_buffer_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_2000ms_large_supervision_buffer/phmcore__swcl_2000ms_large_supervision_buffer_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_1000ms_small_deadline_buffer/phmcore__swcl_1000ms_small_deadline_buffer_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_1000ms_small_logical_buffer/phmcore__swcl_1000ms_small_logical_buffer_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_1000ms_small_local_buffer/phmcore__swcl_1000ms_small_local_buffer_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_2000ms_small_global_buffer/phmcore__swcl_2000ms_small_global_buffer_flatcfg.json
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/swcl_2000ms_small_supervisedentity_buffer/phmcore__swcl_2000ms_small_supervisedentity_buffer_flatcfg.json
    VERBOSE False
    GENERATE_CPP TRUE
)

# Due to some race condition in vrteb_generate_ecucfg, the two vrteb_generate_ecucfg calls should be done in sequence and not in parallel
add_dependencies(bt_framework_phmcore_flatc_machine_configs_gen_gen bt_framework_phmcore_flatc_gen_gen)

# Generate flatbuffer log configuration
if(${ARA_VERSION} STREQUAL "ar-21-11")
    set(log_process_out "${bt_framework_flatcfg_log_gen_dir}/log_process")
    file(GLOB_RECURSE bt_framework_flatcfg_arxml_files "${bt_framework_flatcfg_arxml_dir}/*.arxml")
    vrteb_generate_ecucfg(
        OUTDIR ${log_process_out}
        ECUCFG_LIB bt_framework_log_swcl_flatcfg_json_gen
        ARXML ${bt_framework_arxml_all}
        DSL ${DSL_SWCL}
        HEADER_SCHEMA ${log_process_out}/log_flatcfg.fbs
        BINARY_SCHEMA ${log_process_out}/log_flatcfg.fbs
        BINARY_JSON_DATA
            ${log_process_out}/phmtestframeworkbase/log_dltd__PhmTestFrameworkBase_flatcfg.json
            ${log_process_out}/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.json
            ${log_process_out}/phmtestframeworka/log_dltd__PhmTestFrameworkA_flatcfg.json
            ${log_process_out}/phmtestframeworka/log_librb_phmtest_process_0__PhmTestFrameworkA_flatcfg.json
            ${log_process_out}/phmtestframeworka/log_librb_phmtest_process_1__PhmTestFrameworkA_flatcfg.json
            ${log_process_out}/phmtestframeworka/log_librb_phmtest_process_2__PhmTestFrameworkA_flatcfg.json
            ${log_process_out}/phmtestframeworka/log_librb_phmtest_process_3__PhmTestFrameworkA_flatcfg.json
            ${log_process_out}/phmtestframeworka/log_stm_fake_process__PhmTestFrameworkA_flatcfg.json
            ${log_process_out}/phmtestframeworka/log_exm_fake_process__PhmTestFrameworkA_flatcfg.json
        ECUCFG_COMMAND "flatc"
        TOOL_CMD_OPTIONS -fbs -json
        VERBOSE False
        GENERATE_CPP TRUE
    )

    set(log_machine_out "${bt_framework_flatcfg_log_gen_dir}/log_machine")
    vrteb_generate_ecucfg(
        OUTDIR ${log_machine_out}
        ECUCFG_LIB bt_framework_log_machine_flatcfg_json_gen
        ARXML ${bt_framework_arxml_all}
        DSL ${DSL_MACHINE}
        HEADER_SCHEMA ${log_machine_out}/dltd_flatcfg.fbs
        BINARY_SCHEMA ${log_machine_out}/dltd_flatcfg.fbs
        BINARY_JSON_DATA ${log_machine_out}/${TEST_MACHINE_NAME}/dltd__${TEST_MACHINE_NAME}_flatcfg.json
        ECUCFG_COMMAND "flatc"
        TOOL_CMD_OPTIONS -fbs -json
        DISABLEDEFAULTFLATCFLAGS
        GENERATE_CPP TRUE
    )
    add_custom_target(
        bt_framework_log_ecucfg_gen
        DEPENDS
            bt_framework_log_swcl_flatcfg_json_gen_gen
            bt_framework_log_machine_flatcfg_json_gen_gen
    )
endif()

add_dependencies(bt_framework_phm_flatc_gen_gen m2m_gen)
add_dependencies(bt_framework_com_flatc_gen_gen m2m_gen)
add_dependencies(bt_framework_phmcore_flatc_gen_gen m2m_gen)
add_dependencies(bt_framework_log_swcl_flatcfg_json_gen_gen m2m_gen)
add_dependencies(bt_framework_log_machine_flatcfg_json_gen_gen m2m_gen)

# Custom target for flatbuffer generation
add_custom_target(
    bt_framework_flatbuffer_gen
    DEPENDS
        bt_framework_log_ecucfg_gen
        bt_framework_phm_flatc_gen
        bt_framework_com_flatc_gen
        bt_framework_phmcore_flatc_gen
        bt_framework_phmcore_flatc_machine_configs_gen
)

# Create phmtest plugin library for tester daemon
add_library(rb_phmtest SHARED
    source/bosch/vrte/saf/phm/rb_phmtest.cpp
    source/bosch/vrte/saf/phm/rb_phmtest_core.cpp
    source/bosch/vrte/saf/phm/rb_phmtest_flowpartsim.cpp
    source/bosch/vrte/saf/phm/rb_phmtest_flowsim.cpp)

target_include_directories(rb_phmtest
    PRIVATE ${CMAKE_SOURCE_DIR}/_build/_gen
    PRIVATE ${CMAKE_SOURCE_DIR}/include
    PRIVATE ${CMAKE_SOURCE_DIR}/include/${ARA_HEADER}
    PRIVATE source
    PRIVATE ${SAF_TESTER_DAEMON_INCLUDE_DIRS})

target_link_libraries(rb_phmtest
    ted-utils
    rb-phm
    vrteb_gen_phm_header)

add_dependencies(rb_phmtest bt_framework_flatbuffer_gen)
add_dependencies(package_test_bt rb_phmtest)

# Install library and flatbuffer files
install(
    TARGETS rb_phmtest
    DESTINATION lib
    COMPONENT package_test_bt)
install(
    FILES 
        ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm__PhmTestFrameworkA_flatcfg.bin
        ${bt_framework_flatcfg_gen_dir}/com_model/flatc/phmtestframeworkbase/comclient_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-aap-platform-health-management/etc/ecu-cfg
    COMPONENT package_test_bt
)
install(
    FILES 
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/flatc/phmtestframeworkbase/phmcore__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-aap-platform-health-management/etc/ecu-cfg
    COMPONENT package_test_bt
)
# Install test specific configuration sets
set(machine_config_names 10ms;11ms;25ms;50ms;100ms;500ms;3000ms;50000ms;59999ms;60000ms;20ms_wdg_100ms;500ms_wdg_1000ms;500ms_wdg_30000ms;
                         500ms_wdg_1000ms_nowayout;500ms_wdg_1000ms_magicclose;1000ms_wdg_2000ms_wdg_2000ms;1000ms_wdg_2000ms_wdg_2000ms_wdg_2000ms;1000ms_wdg_2000ms_wdg_2000ms_single_deactivate;config_loader_test;
                         shutdown_enabled;shutdown_disabled;1000ms_small_alive_buffer;10ms_large_supervision_buffer;2000ms_large_supervision_buffer;1000ms_small_deadline_buffer;
                         1000ms_small_logical_buffer;1000ms_small_local_buffer;2000ms_small_global_buffer;
                         2000ms_small_supervisedentity_buffer)
foreach(mc_name IN LISTS machine_config_names)
    install(
        FILES
        ${bt_framework_flatcfg_gen_dir}/phmcore_model/machine_configs/flatc/swcl_${mc_name}/phmcore__swcl_${mc_name}_flatcfg.bin
        ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm__PhmTestFrameworkA_flatcfg.bin
        ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
        ${bt_framework_flatcfg_gen_dir}/com_model/flatc/phmtestframeworkbase/comclient_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
        DESTINATION saf-aap-platform-health-management/etc/ecu-cfg/phmcore_${mc_name}
        COMPONENT package_test_bt
    )
endforeach()

# Install a configuration set that specifically has no machine configuration provided
# By default, other binary tests rely on a machine configuration with shutdown enabled
install(
    FILES
    ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm__PhmTestFrameworkA_flatcfg.bin
    ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    ${bt_framework_flatcfg_gen_dir}/com_model/flatc/phmtestframeworkbase/comclient_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-aap-platform-health-management/etc/ecu-cfg/no_machine_config
    COMPONENT package_test_bt
)

install(
    FILES
        ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm_librb_phmtest_process_0__PhmTestFrameworkA_flatcfg.bin
        ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-tester-daemon/etc/ecu-cfg/librb_phmtest_process_0
    COMPONENT package_test_bt
)
install(
    FILES
        ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm_librb_phmtest_process_1__PhmTestFrameworkA_flatcfg.bin
        ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-tester-daemon/etc/ecu-cfg/librb_phmtest_process_1
    COMPONENT package_test_bt
)
install(
    FILES
        ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm_librb_phmtest_process_2__PhmTestFrameworkA_flatcfg.bin
        ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-tester-daemon/etc/ecu-cfg/librb_phmtest_process_2
    COMPONENT package_test_bt
)
install(
    FILES
        ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm_librb_phmtest_process_3__PhmTestFrameworkA_flatcfg.bin
        ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-tester-daemon/etc/ecu-cfg/librb_phmtest_process_3
    COMPONENT package_test_bt
)
install(
    FILES
        ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm_stm_fake_process__PhmTestFrameworkA_flatcfg.bin
        ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
        ${bt_framework_flatcfg_gen_dir}/com_model/flatc/phmtestframeworka/comclient_stm_fake_process__PhmTestFrameworkA_flatcfg.bin
    DESTINATION saf-tester-daemon/etc/ecu-cfg/stm_fake_process
    COMPONENT package_test_bt
)
install(
    FILES
        ${bt_framework_flatcfg_gen_dir}/phm_model/flatc/phmtestframeworka/phm_exm_fake_process__PhmTestFrameworkA_flatcfg.bin
        ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    DESTINATION saf-tester-daemon/etc/ecu-cfg/exm_fake_process
    COMPONENT package_test_bt
)

if(${ARA_VERSION} STREQUAL "ar-21-11")
    install(
        FILES ${log_process_out}/flatc/phmtestframeworkbase/log_dltd__PhmTestFrameworkBase_flatcfg.bin
        DESTINATION dev-aap-dlt/etc/ecu-cfg/dltd
        COMPONENT package_test_bt
    )
    install(
        FILES ${log_process_out}/flatc/phmtestframeworka/log_dltd__PhmTestFrameworkA_flatcfg.bin
        DESTINATION dev-aap-dlt/etc/ecu-cfg/dltd
        COMPONENT package_test_bt
    )
    install(
        FILES ${log_machine_out}/flatc/testframework_machine/dltd__testframework_machine_flatcfg.bin
        DESTINATION dev-aap-dlt/etc/ecu-cfg/dltd
        COMPONENT package_test_bt
    )
    install(
        FILES ${log_process_out}/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
        DESTINATION saf-aap-platform-health-management/etc/ecu-cfg
        COMPONENT package_test_bt
    )
endif()
