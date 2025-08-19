""" binary test setup """
# @copyright 2022-2023 ETAS GmbH. All rights reserved.

import argparse
import ast
import configparser
import logging
import os
import sys
from pathlib import Path
from typing import Dict, List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
from copy import deepcopy
import json
import stat
sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
from conan_requirements import *

LOGGER: logging.Logger = logging.getLogger(__name__)

#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List[str] = [
    com_communication_manager_requirement,
    core_types_requirement,
    exm_executionclient_lib_requirement,
    flatcfg_lib_requirement,
    log_framework_if_requirement,
    per_lib_requirement
]

ara_version = ""
emulated_target = False

def create_eth_interface_configure_script(dest_dir):
    # qemu_config.json for QEMU startup
    qemu_config_json_source = Path.cwd() / 'tests' / 'VRTE_BT' / 'scripts' / 'qemu-config.json'

    # DM startup config
    dm_config_source = dest_dir / 'dia-diagnostic-manager' / 'etc' / 'dm_config.json'

    ip_config_command_string = "ifconfig {eth_interface} {ip_address}"

    with open(qemu_config_json_source) as config_handle_json:
        config = json.load(config_handle_json)
        subnet_addr = config['qemu']['host_qemu_network']['subnet_address']
        machine_addr = config['qemu']['host_qemu_network']['machine_address']
        ip_addr = subnet_addr + machine_addr
    config_handle_json.close()

    with open(dm_config_source) as dm_config_handle_json:
        dm_config_handle = json.load(dm_config_handle_json)
        eth_interface = dm_config_handle['DoIp']['EthernetName']
    dm_config_handle_json.close()

    ip_config_command = ip_config_command_string.format(eth_interface = eth_interface,
                                                        ip_address = ip_addr )

    configure_ip_addr_file = dest_dir/'etc'/'configure_ip_addr.sh'

    with open(configure_ip_addr_file, 'w') as configure_ip_addr:
        configure_ip_addr.write("#!/bin/sh")
        configure_ip_addr.write("\n\n")
        configure_ip_addr.write(ip_config_command)
    configure_ip_addr.close()
    configure_ip_addr_stat = os.stat(configure_ip_addr_file)
    os.chmod(configure_ip_addr_file, configure_ip_addr_stat.st_mode | stat.S_IEXEC | stat.S_IXGRP | stat.S_IXOTH)

def create_configuration_update_dm_flatcfg( config ):
    # make copy of json config
    config_update = deepcopy(config)

    new_data = {
               "name" : "Config_Update_DataIdentifier",
               "id" : 61827,
               "dataMinimumLength" : 8,
               "dataMaximumLength" : 8
               }
    # Append the DID for the configuration update
    config_update['dia_vrte_rbdm_flatcfg'][0]['dcm'][0]['allDIDs'].append(new_data)

    new_data = {
               "subFuncId" : 61827,
               "runLevel" : 1,
               "lengthOfDid" : 2,
               "allowedSessions" : [ {
                 "accessPermLevelSession" : 1
               }, {
                 "accessPermLevelSession" : 3
               }, {
                 "accessPermLevelSession" : 2
               } ],
               "reqSecLvls" : [ {
                 "securityAccessPermissionLevel" : "DIA_SECURITY_LEVEL_NOT_ACTIVE"
               } ],
               "bytesLengthMap" : [ {
                 "subFunctionId" : 0,
                 "minMessagePayloadLength" : 3,
                 "maxMessagePayloadLength" : 3
               } ]
               }
    # Append the DID for the configuration update
    [i['subFunctionIds'].append(new_data) for i in config_update['dia_vrte_rbdm_flatcfg'][0]['dcm'][0]['serviceTables'][0]['instances'] if (i['serviceId'] == 34)]

    new_data = {
               "dataIdentifier" : 61827,
               "minResponseLength" : 8,
               "maxResponseLength" : 8,
               "rbdiagProcessIdentifier" : "RbdiagUdsservicesTestApp_Process",
               "rbdiagInstanceSpecifier" : "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Config_Update_DataIdentifier"
               }
    # Append the DID for the configuration update
    config_update['dia_vrteplugin_rbdiag_udsservices'][0]['readDataByIdentifiers'].append(new_data)

    return config_update

def create_special_dm_flatcfg( config_dir: Path ):
    LOGGER.info("Creating special diagnostic manager daemon configs")
    dm_flatcfg_gen_dir=config_dir/'flatcfg'
    dm_flatcfg_json_file_name = 'aradiagd__prp_class1_SWCL_flatcfg.json'
    dm_flatcfg_json = dm_flatcfg_gen_dir/'prp_class1_swcl'/dm_flatcfg_json_file_name

    # Create folder to generate config for special use-cases
    dm_max_response_pending_config_path = dm_flatcfg_gen_dir/'MaxNumOfBusyRespInfinite'
    dm_response_on_second_decline_config_path = dm_flatcfg_gen_dir/'ResponseOnSecondDeclineRequest'
    dm_config_update_path = dm_flatcfg_gen_dir/'ConfigurationUpdate'
    FsLocal.create_directory(dm_max_response_pending_config_path)
    FsLocal.create_directory(dm_response_on_second_decline_config_path)
    FsLocal.copy(config_dir/'arxml'/ara_version/'ServiceValidationEnabled', dm_flatcfg_gen_dir )
    FsLocal.copy(config_dir/'arxml'/ara_version/'RoePowerWindowTimeConfigured', dm_flatcfg_gen_dir )
    FsLocal.create_directory(dm_config_update_path)

    with open(dm_flatcfg_json) as dm_config_handle:
        config = json.load(dm_config_handle)

        # make copy of loaded json config
        config_max_response_pending = deepcopy(config)

        # Replace value of attribute "maxNumberOfResponsePending" to 255
        config_max_response_pending['dia_vrte_rbdm_flatcfg'][0]['dcm'][0]['diagnosticCommonProps'][0]['maxNumberOfResponsePending'] = 255

        # Dump the modified config
        with open(dm_max_response_pending_config_path/dm_flatcfg_json_file_name, 'w') as handle:
            json.dump(config_max_response_pending, handle, indent=2)
        handle.close()

        # make copy of loaded json config
        config_response_on_second_decline_request = deepcopy(config)
        # Replace value of attribute "responseOnSecondDeclinedRequest" to false
        config_response_on_second_decline_request['dia_vrte_rbdm_flatcfg'][0]['dcm'][0]['diagnosticCommonProps'][0]['responseOnSecondDeclinedRequest'] = False

        # Dump the modified config
        with open(dm_response_on_second_decline_config_path/dm_flatcfg_json_file_name, 'w') as handle:
            json.dump(config_response_on_second_decline_request, handle, indent=2)
        handle.close()

        dm_config_handle.close()

        config_update = create_configuration_update_dm_flatcfg(config)
        # Dump the modified config
        with open(dm_config_update_path/dm_flatcfg_json_file_name, 'w') as handle:
            json.dump(config_update, handle, indent=2)
        handle.close()

    # Collect the base names of all the dsl files so that we can generate the flatbuffer out of it
    dsl_names = ["ARADIAGD", "LIBARADIAG"]

    # Create flatbuffers config using the flatc compiler
    for dsl_name in dsl_names:
        fbs_file = dm_flatcfg_gen_dir / f'{dsl_name.lower()}_flatcfg.fbs'

        for json_file in dm_flatcfg_gen_dir.glob(f'**/{dsl_name.lower()}_*_flatcfg.json'):
            command = f"flatc --vrte-extension -o {str(json_file.parent)} --binary {str(fbs_file)} {str(json_file)}"
            result = os.system(command)
            if 0!= result:
                raise RuntimeError(f"Failed to generate config. Executed command => {command}")

def copy_dm_flatcfg( dm_flatcfg_gen_dir: Path, dm_flatcfg_dest_dir: Path ):
    # Copy rb-dm daemon configs
    dm_flatcfg_bin_file_name = 'aradiagd__prp_class1_SWCL_flatcfg.bin'
    FsLocal.copy(dm_flatcfg_gen_dir/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir)
    FsLocal.copy(dm_flatcfg_gen_dir/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'Actual')
    FsLocal.copy(dm_flatcfg_gen_dir/'MaxNumOfBusyRespInfinite'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'MaxNumOfBusyRespInfinite')
    FsLocal.copy(dm_flatcfg_gen_dir/'ResponseOnSecondDeclineRequest'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'ResponseOnSecondDeclineRequest')
    FsLocal.copy(dm_flatcfg_gen_dir/'ServiceValidationEnabled'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'ServiceValidationEnabled')
    FsLocal.copy(dm_flatcfg_gen_dir/'ConfigurationUpdate'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'ConfigurationUpdate')
    FsLocal.copy(dm_flatcfg_gen_dir/'RoePowerWindowTimeConfigured'/dm_flatcfg_bin_file_name, dm_flatcfg_dest_dir/'RoePowerWindowTimeConfigured')

    # Copy rb-dm persistency config
    str_flatcfg_bin_file_name = 'str_rb_dm__prp_class1_SWCL_flatcfg.bin'
    FsLocal.copy(dm_flatcfg_gen_dir/'prp_class1_swcl'/str_flatcfg_bin_file_name, dm_flatcfg_dest_dir)

    # Copy rb-dm log config
    FsLocal.copy(dm_flatcfg_gen_dir/'prp_class1_swcl'/'log_rb_dm__prp_class1_SWCL_flatcfg.bin', dm_flatcfg_dest_dir)

def create_flatcfg( config_dir: Path ):
    LOGGER.info("Creating config files of other FCs for diagnostic manager")
    flatcfg_gen_dir=config_dir/'flatcfg'

    # Dict of dependency packages and corresponding DSL FC names (needed for fallback)
    dependency_dsl_fc_mapping = {
        'log-ecucfg-adaptor',
        'per-lib',
    }

    dsls = [ f'etc/{ara_version}/ARADIAGD.ecucfgdsl', f'etc/{ara_version}/LIBARADIAG.ecucfgdsl' ]
    for dependency_package_name in dependency_dsl_fc_mapping:
        dependency_dsls = conanbuildinfo[f'USER_{dependency_package_name}'].get('dsls')
        if dependency_dsls is None:
            raise RuntimeError(f'"{dependency_package_name}" did not provide \'dsls\' in its user_info section of the conan package!')
        else:
            dsls.extend(ast.literal_eval(dependency_dsls))

    # Handling for function clusters which already provide their dsl via conan
    dsl_parameters = ''
    for dsl in dsls:
        dsl_parameters += f"-dsl {dsl} "

    if dsl_parameters:
        result = os.system("$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b {arxml_path} -fp **.arxml flatbuffers -flatc flatc {dsl_parameters} -o {out_folder}".format(
            arxml_path = str(config_dir/'arxml'),
            out_folder = str(flatcfg_gen_dir),
            dsl_parameters = dsl_parameters,
        ))
        if 0!= result:
            print('VRTEB_FS_PROCESSOR_CLI_HOME returned value:', result)
            raise RuntimeError("Failed to generate flatbuffers config. Please check tool output.")

    create_special_dm_flatcfg(config_dir)

def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory):
    cwd = Path.cwd()

    # startup file "startup_test.sh"
    startup_test_sh_source = cwd/'tests'/'VRTE_BT'/'scripts'/variant_management.variant_data.target_info.operating_system.name/'startup_test.sh'
    FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

    print ("ara_version is -->", ara_version)

    # copy rb-dm with libs, configurations and test apps to test_image_fs_extra_directory
    source_etc    = cwd/'etc'/ ara_version
    source_tests  = cwd/'tests'
    source_bin    = cwd/'_bin'
    source_bin_DM = source_bin/'dia-diagnostic-manager'
    dest_DM = test_image_fs_extra_directory/'dia-diagnostic-manager'

    # rb-dm
    FsLocal.copy(source_bin_DM/'bin'/'rb-dm', dest_DM/'bin')

    # rb-dm libs
    FsLocal.copy(
        source_bin_DM/'lib',
        dest_DM/'lib',
        ['libdia_coreplugin_dem_base.so',
         'libdia_coreplugin_dem_srvhdl.so',
         'libdia_coreplugin_doip.so',
         'libdia_coreplugin_ecureset.so',
         'libdia_coreplugin_engine.so',
         'libdia_coreplugin_props.so',
         'libdia_coreplugin_roe.so',
         'libdia_coreplugin_routines.so',
         'libdia_coreplugin_security.so',
         'libdia_coreplugin_srvhdl_internal.so',
         'libdia_coreplugin_udd.so',
         'libdia_ukernel.so',
         'librb-dm-dcm-vrte.so',
         'librb-dm-dem-vrte.so',
         'librb-dm-dmconfig.so',
         'librb-dm-flatcfg.so',
         'librb-dm-rbdiag-udsservices-vrte.so',
         'librb-dm-rbdiag-eventmanagement-vrte.so',
         'librb-dm-service-interfaces-vrte.so']
    )

    # check if RoE plugin was build
    if Path('_build/lib/libdia_coreplugin_roe.so').exists():
        FsLocal.copy(source_bin_DM/'lib'/'libdia_coreplugin_roe.so', dest_DM/'lib')

    # configuration of rb-dm and needed services
    # dm_config.json/.bin
    target_info = variant_management.variant_data.target_info
    dest_DM_etc = dest_DM/'etc'
    dm_config_json_src = 'dm_config_QNX.json'
    if target_info.operating_system.name == 'Linux':
        dm_config_json_src = 'dm_config_Linux.json'
    FsLocal.copy(source_bin/'share'/'dm_config'/dm_config_json_src, dest_DM_etc)
    old_file = dest_DM_etc/dm_config_json_src
    dm_config_json_dest = dest_DM_etc/'dm_config.json'
    old_file.rename(dm_config_json_dest)

    # change EthernetName in dm_config.json for rcarh3 HW on QNX
    if 'rcarh3' in variant_management.variant_data.variant:
        if target_info.operating_system.name == 'Neutrino':
            command = f'sed -i \'s#"EthernetName": "vt0",#"EthernetName": "ravb0",#g\' {str(dm_config_json_dest)}'
            if os.system(command) != 0:
                raise RuntimeError(f'"{command}" failed!')

    # generate dm_config.bin file from json
    source_dm_config_fbs = source_bin/'share'/'dm_config'/'DmConfig.fbs'
    command = f'flatc -o {str(dest_DM_etc)} --binary {str(source_dm_config_fbs)} {str(dm_config_json_dest)}'
    if os.system(command) != 0:
        raise RuntimeError(f'"{command}" failed!')

    # Copy the flatbuffers config of rb-dm
    copy_dm_flatcfg(dm_flatcfg_gen_dir=test_image_config_dir/'flatcfg', dm_flatcfg_dest_dir=dest_DM/'etc'/'ecu-cfg')

    # rb diag lib for test applications
    FsLocal.copy(
        source_bin/'lib'/'librb-diag.so',
        test_image_fs_extra_directory/'lib'
    )

    # test applications with configurations
    # Configuration for process rbdiagudsservicestestapp_process
    source_share_test = source_bin/'share'/'test'
    dest_uds_services_test_app = test_image_fs_extra_directory/'apps'/'RbdiagUdsservicesTestApp'
    FsLocal.copy(source_share_test/'RbdiagUdsservicesTestApp', dest_uds_services_test_app/'bin')
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin', dest_uds_services_test_app/'bin')
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'log_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin', dest_uds_services_test_app/'bin')

    source_uds_services_test_app_data = source_tests/'rbdiag_udsservices_test_app'/'config'/'TestAppData.json'
    test_app_data_json_path = dest_uds_services_test_app/'etc'
    FsLocal.copy(source_uds_services_test_app_data, test_app_data_json_path)

    # generate flatbuffer bin file from json
    test_app_data_fbs = 'TestAppData.fbs'
    source_uds_services_test_app_data_fbs = source_tests/'rbdiag_udsservices_test_app'/'src'/test_app_data_fbs
    command = f'flatc -o {str(test_app_data_json_path)} --binary {str(source_uds_services_test_app_data_fbs)} {str(source_uds_services_test_app_data)}'
    if os.system(command) != 0:
        raise RuntimeError(f'"{command}" failed!')

    # Configuration for process ucm_aap_pkgmanager
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin', dest_uds_services_test_app/'bin'/'UcmAppConfig')
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'log_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin', dest_uds_services_test_app/'bin'/'UcmAppConfig')

    # Configuration for process rbdiageventmanagementtestapp_process
    source_eventmanagement_test_app_data = source_tests/'rbdiag_eventmanagement_test_app'/'config'/'EventmanagementTestAppConfig.json'
    dest_eventmanagement_test_app = test_image_fs_extra_directory/'apps'/'RbdiagEventmanagementTestApp'
    dest_eventmanagement_test_app_etc = dest_eventmanagement_test_app/'etc'
    FsLocal.copy(source_share_test/'RbdiagEventmanagementTestApp', dest_eventmanagement_test_app/'bin')
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'libaradiag_rbdiageventmanagementtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_eventmanagement_test_app/'bin')
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'log_rbdiageventmanagementtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_eventmanagement_test_app/'bin')
    FsLocal.copy(source_eventmanagement_test_app_data, dest_eventmanagement_test_app_etc)

    # Copy for process TesterPresentEventTestApp
    dest_testerpresentevent_test_app =  test_image_fs_extra_directory/'apps'/'TesterPresentEventTestApp'
    FsLocal.copy(source_share_test/'TesterPresentEventTestApp',dest_testerpresentevent_test_app/'bin')

    # generate flatbuffer bin file from json
    source_eventmanagement_test_app_data_fbs = source_tests/'rbdiag_eventmanagement_test_app'/'src'/'EventTestAppData.fbs'
    command = f'flatc -o {str(dest_eventmanagement_test_app_etc)} --binary {str(source_eventmanagement_test_app_data_fbs)} {str(source_eventmanagement_test_app_data)}'
    if os.system(command) != 0:
        raise RuntimeError(f'"{command}" failed!')

    # Configuration for process rbdiageventmanagementtestapp_eventinfo_process
    source_eventmanagement_test_app_data = source_tests/'rbdiag_eventmanagement_test_app'/'config'/'EventmanagementTestAppConfig_EventInfo.json'
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'libaradiag_rbdiageventmanagementtestapp_eventinfo_process__prp_class1_SWCL_flatcfg.bin', dest_eventmanagement_test_app/'bin'/'EventInfoCfg')
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'log_rbdiageventmanagementtestapp_eventinfo_process__prp_class1_SWCL_flatcfg.bin', dest_eventmanagement_test_app/'bin'/'EventInfoCfg')
    FsLocal.copy(source_eventmanagement_test_app_data, dest_eventmanagement_test_app_etc)

    # generate flatbuffer bin file from json
    command = f'flatc -o {str(dest_eventmanagement_test_app_etc)} --binary {str(source_eventmanagement_test_app_data_fbs)} {str(source_eventmanagement_test_app_data)}'
    if os.system(command) != 0:
        raise RuntimeError(f'"{command}" failed!')

    # Configuration for process rbdiageventmanagementtestapp_conditions_process
    source_eventmanagement_test_app_data = source_tests/'rbdiag_eventmanagement_test_app'/'config'/'EventmanagementTestAppConfig_Conditions.json'
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'libaradiag_rbdiageventmanagementtestapp_conditions_process__prp_class1_SWCL_flatcfg.bin', dest_eventmanagement_test_app/'bin'/'ConditionsCfg')
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'log_rbdiageventmanagementtestapp_conditions_process__prp_class1_SWCL_flatcfg.bin', dest_eventmanagement_test_app/'bin'/'ConditionsCfg')
    FsLocal.copy(source_eventmanagement_test_app_data, dest_eventmanagement_test_app_etc)

    # generate flatbuffer bin file from json
    command = f'flatc -o {str(dest_eventmanagement_test_app_etc)} --binary {str(source_eventmanagement_test_app_data_fbs)} {str(source_eventmanagement_test_app_data)}'
    if os.system(command) != 0:
        raise RuntimeError(f'"{command}" failed!')



    # Configuration for process rbdiagservicevalidationtestapp_process
    dest_service_validation_test_app = test_image_fs_extra_directory/'apps'/'RbdiagServiceValidationTestApp'
    FsLocal.copy(source_share_test/'RbdiagServiceValidationTestApp', dest_service_validation_test_app/'bin')
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/'log_rbdiagservicevalidationtestapp_process__prp_class1_SWCL_flatcfg.bin', dest_service_validation_test_app/'bin')

    if emulated_target:
        FsLocal.copy(source_tests/'VRTE_BT'/'scripts'/'remove_pw.sh', test_image_fs_extra_directory/'share'/'test')

    # generate ip address configurator script
    if emulated_target:
        create_eth_interface_configure_script( test_image_fs_extra_directory )

    # Create folder to store log files
    FsLocal.create_directory(dest_DM / "logs")

def customParser(parser : argparse.ArgumentParser):
     parser.add_argument('-a', '--ara_version', help='autosar version', default = 'ar-21-11')
     parser.add_argument('-P', "--parallel", action="store_true")

def parallel_bt_setup(variant_management):
    #
    # batches to be executed parallel (up to six batches are currently possible)
    #
    batches = [
        # batch 0
        [
            'ResponseOnEvent',
            'TesterPresentFunctional',
            'RoutingActivationChecks'
        ],
        # batch 1
        [
            'Authentication',
            'ClearDtc',
            'Condition',
            'CommunicationControl',
            'ConfigurationUpdate',
            'ControlDtcSetting',
            'Conversation',
            'CustomService',
            'DiagnosticSessionControl',
            'DownloadSequence',
            'DtcInformation',
            'EventMemory',
            'SnapshotData',
        ],
        # batch 2
        [
            'EcuReset',
            'Event',
            'GarageTest',
            'MaxNumberOfBusyResponses_FiniteCase',
            'MaxNumberOfBusyResponses_InfiniteCase',
            'Monitor',
            'MultiClient',
            'NonDefaultSessionHandling',
            'OperationCycle',
            'ReadDataByDataElement',
            'ReadDataByIdentifier',
            'RequestDownload',
            'RequestFileTransfer',
            'ResponseHandling',
            'RoutineControl',
        ],
        # batch 3
        [
            'SecurityAccess',
            'ServiceValidation',
            'TesterPresent',
            'TransferData',
            'TransferExit',
            'WriteDataByIdentifier',
        ],
    ]

    cwd = Path.cwd()
    bt_dir = cwd/'_bt'

    # create folder structure for parallel execution of all BTs
    # create dir "bts0" for first BT batch
    os.system("mkdir -p _bt/bts0/pytest/BT")
    # create symlinks to files needed by bt_run.py
    if variant_management.variant_data.target_info.operating_system.name == 'Linux':
        os.system("(cd _bt/bts0 && ln -s ../bzImage)")
        os.system("(cd _bt/bts0 && ln -s ../yocto-poky-rfs.qcow2)")
    else:
        os.system("(cd _bt/bts0 && ln -s ../qnx-x86_64-qemu.elf)")
    os.system("(cd _bt/bts0 && ln -s ../execution_error.xml)")
    os.system("(cd _bt/bts0 && ln -s ../flatc)")
    os.system("(cd _bt/bts0 && ln -s ../qemu-disk.qcow2)")
    os.system("(cd _bt/bts0 && ln -s ../TestAppData.fbs)")
    os.system("(cd _bt/bts0 && ln -s ../variant-store.tar.gz)")
    # move over bt_run.py
    os.system("(cd _bt && mv bt_run.py bts0)")
    # move over configuration and common test scripts for "bts0"
    os.system("(cd _bt && mv qemu-config.json bts0)")
    os.system("(cd _bt/pytest && mv pytest.ini ../bts0/pytest)")
    os.system("(cd _bt/pytest && mv netconfig.py ../bts0/pytest)")
    os.system("(cd _bt/pytest && mv lib ../bts0/pytest)")

    # create dirs for further BT batches from "bts0"
    for i in range(1, len(batches)):
        # create dir for next BT batch as deep copy of bts0
        os.system(f"(cd _bt && cp -a bts0 bts{i})")
        # copy configuration for next BT batch
        os.system(f"cp -f tests/VRTE_BT/scripts/qemu-config_{i}.json _bt/bts{i}/qemu-config.json")
        os.system(f"cp -f tests/VRTE_BT/scripts/netconfig_{i}.py _bt/bts{i}/pytest/netconfig.py")

    # distribute all BTs to batches
    for i in range(len(batches)):
        for dir in batches[i]:
            os.system(f"(cd _bt/pytest/BT && mv {dir} ../../bts{i}/pytest/BT)")

    # check if all BTs have been distributed to batches
    subdirs = [subdir for subdir in Path('_bt/pytest/BT').iterdir() if subdir.is_dir()]
    if subdirs:
        raise RuntimeError(f"ERROR: The following BTs have not been distributed to batches: {', '.join(str(subdir) for subdir in subdirs)}\n" +
                            "              If you added a new BT dir, then please assign it to a batch.")

    # copy parallel BT run script
    FsLocal.copy(cwd/'tests'/'VRTE_BT'/'scripts'/'bt_run_parallel.py', bt_dir)
    os.system("(cd _bt && mv bt_run_parallel.py bt_run.py)")

def main():
    """ main """
    args: argparse.Namespace = Util.parse_arguments(customParser)
    # read variant data
    variant_management: VariantManagement = VariantManagement.instance(profiles=Path(args.profiles_path), variant=args.variant, domain=args.domain)

    # set emulated_target
    global emulated_target
    if 'qemu' or 'xc_eco_prj4_x86-64_qnx' in variant_management.variant_data.variant:
        emulated_target = True

    print ("autosar version is", args.ara_version)
    global ara_version
    ara_version = args.ara_version

    # Check if the conan environment is sourced
    try:
        vrteb_fs_processor_cli_home = os.environ["VRTEB_FS_PROCESSOR_CLI_HOME"]
        print ("vrteb_fs_processor_cli_home =>", vrteb_fs_processor_cli_home)
    except KeyError:
        raise RuntimeError ("Conan environment not sourced. Please execute \". activate.sh\" on shell and try again.")

    # Parse conan information
    global conanbuildinfo
    conanbuildinfo = configparser.ConfigParser(allow_no_value=True)
    if not conanbuildinfo.read('conanbuildinfo.txt'):
        raise RuntimeError('Could not load conanbuildinfo.txt!')

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd/'_bt_fs_extra'
    FsLocal.create_directory(test_image_fs_extra_directory)

    # Folder to store the generated configuration artifacts
    global test_image_config_dir
    test_image_config_dir = cwd/'_bt_configs'

    # construct target test image object
    target_image_builder: TargetImageBuilder = TargetImageBuilder(
        build_artifact_directory=cwd/'_bt_image',
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=conan_runtime_dependencies,
        tool_base_directory=cwd/'_bt_tools'
    )

    if args.command in ['all', 'install']:
        FsLocal.create_directory(test_image_config_dir)
        # Copy the arxml files from arxml and etc folder to test_image_config_dir.
        FsLocal.copy(cwd/'arxml'/ara_version, test_image_config_dir/'arxml' )
        FsLocal.copy(cwd/'etc'/ara_version, test_image_config_dir/'arxml' )

        # Create all DIA flatbuffers config.
        create_flatcfg(config_dir=test_image_config_dir)

        # install tooling
        LOGGER.info('install tooling')
        target_image_builder.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_image_builder.create()
        # can be called.
        LOGGER.info('build target test image')
        assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory)
        target_image_builder.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in bt_dir folder.
        # The bt_dir folder can be mounted in the bt docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        bt_dir = cwd/'_bt'
        FsLocal.create_directory(bt_dir)

        # store variant data for later use in bt_run.py
        variant_management.store(bt_dir)

        # copy BT test execution entry point script
        FsLocal.copy(cwd/'tests'/'VRTE_BT'/'scripts'/'bt_run.py', bt_dir)
        FsLocal.copy(cwd/'tests'/'VRTE_BT'/'scripts'/'default_netconfig.py', bt_dir/'pytest')
        Path(bt_dir/'pytest'/'default_netconfig.py').rename(bt_dir/'pytest'/'netconfig.py')

        # extract the images produced by JSPL to bt_dir
        target_image_builder.copy_target_image_files(bt_dir)

        # qemu_config.json for QEMU startup
        if emulated_target:
            qemu_config_json_source = cwd/'tests'/'VRTE_BT'/'scripts'/'qemu-config.json'
            FsLocal.copy(qemu_config_json_source, bt_dir)

        # pytest test files
        FsLocal.copy(cwd/'tests'/'VRTE_BT'/'pytest', bt_dir)

        FsLocal.copy(cwd/'tests'/'VRTE_BT'/'scripts'/'execution_error.xml', bt_dir)

        # copy flatc and test app data schema file
        command = f'cp $(which flatc) {str(bt_dir)}'
        if os.system(command) != 0:
            raise RuntimeError(f'"{command}" failed!')

        test_app_data_fbs = 'TestAppData.fbs'
        source_uds_services_test_app_data_fbs = cwd/'tests'/'rbdiag_udsservices_test_app'/'src'/test_app_data_fbs
        FsLocal.copy(source_uds_services_test_app_data_fbs, bt_dir)

        # parallel BTs
        if args.parallel:
            parallel_bt_setup(variant_management)

if __name__ == '__main__':
    main()
