""" component test setup """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import argparse
import ast
import configparser
import logging
import os
import sys
from pathlib import Path
from typing import List
from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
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
    googletest_vrte_requirement,
    log_framework_if_requirement,
    per_lib_requirement
]

# number of parallel component test executions
num_of_parallel_component_test_executions = 4

ara_version = ""

## Search for files via pattern
# \param[in] f_dir         -- Folder to search for files
# \param[in] f_file_pattern -- Pattern used to select files from a given folder
# \return list of files (without excluded ones)
def get_files_via_pattern( f_dir, f_file_pattern, f_exclude_list ):
    LOGGER.info( "Searching folder: %s for %s", str( f_dir ), f_file_pattern )
    files = f_dir.glob( f_file_pattern )
    files_filtered = []
    # check if files shall be ignored
    for selected_file in files:
        if not selected_file.name in f_exclude_list:
            files_filtered.append( selected_file )
        else:
            LOGGER.debug( "removing from list: %s", str( selected_file ) )
    return files_filtered

def create_flatcfg( config_dir:Path ):
    LOGGER.info("Creating config files of other FCs for diagnostic manager")
    flatcfg_gen_dir=config_dir/'flatcfg'

    # Dict of dependency packages and corresponding DSL FC names (needed for fallback)
    dependency_dsl_fc_mapping = {
        'log-ecucfg-adaptor',
        'per-lib',
    }

    dsls = [ f'etc/{ara_version}/ARADIAGD.ecucfgdsl' ]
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

def write_cts_files(list_of_component_tests, dest_test):
    # each num_of_parallel_component_test_executions-th element is written into the same file
    global num_of_parallel_component_test_executions
    if (num_of_parallel_component_test_executions > len(list_of_component_tests)):
        num_of_parallel_component_test_executions = len(list_of_component_tests)

    # initialize values
    stringList = []
    for index in range(0, num_of_parallel_component_test_executions):
        stringList.append("export cts=\"")

    index = 0
    for elem in list_of_component_tests:
        stringList[index] = stringList[index] + str(elem) + " "
        index = (index+1)%num_of_parallel_component_test_executions

    # write the strings into cts files
    for index in range(0, num_of_parallel_component_test_executions):
        current_file_name = f'cts{index}'
        current_file_path = dest_test/current_file_name
        current_file = None
        current_file = open(current_file_path,'w')
        current_file.write("%s\""%(stringList[index][0:len(stringList[index])-1]))
        current_file.close()
        LOGGER.info(current_file_path)

def assemble_test_image_fs_extra_directory(variant_management, test_image_fs_extra_directory):
    cwd = Path.cwd()

    # startup file "startup_test.sh"
    startup_test_sh_source = cwd/'tests'/'VRTE_CT'/'scripts'/variant_management.variant_data.target_info.operating_system.name/'startup_test.sh'
    FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

    print ("ara_version is -->", ara_version)

    # copy rb-dm with libs, configurations and test apps to test_image_fs_extra_directory
    source_etc    = cwd/'etc' / ara_version
    source_build = cwd/'_build'
    source_tests  = cwd/'tests'
    source_bin    = cwd/'_bin'
    source_bin_DM = source_bin/'dia-diagnostic-manager'
    dest_DM = test_image_fs_extra_directory/'dia-diagnostic-manager'

    # DIAG CT files
    dest_test = test_image_fs_extra_directory/'share'/'test'
    dest_ct = dest_test/'ct'
    list_of_component_tests = []
    for ctBinary in get_files_via_pattern( source_build / 'bin', '*_CT', [] ):
        list_of_component_tests.append(ctBinary.name)
        FsLocal.copy(ctBinary, dest_ct)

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

    # change Ethernet_Name in dm_config.json for rcarh3 HW on QNX
    if 'rcarh3' in variant_management.variant_data.variant:
        if target_info.operating_system.name == 'Neutrino':
            command = f'sed -i \'s#"Ethernet_Name": "vt0",#"Ethernet_Name": "ravb0",#g\' {str(dm_config_json_dest)}'
            if os.system(command) != 0:
                raise RuntimeError(f'"{command}" failed!')

    # generate dm_config.bin file from json
    source_dm_config_fbs = source_bin/'share'/'dm_config'/'DmConfig.fbs'
    command = f'flatc -o {str(dest_DM_etc)} --binary {str(source_dm_config_fbs)} {str(dm_config_json_dest)}'
    if os.system(command) != 0:
        raise RuntimeError(f'"{command}" failed!')

    # Copy the flatbuffers config of rb-dm daemon
    dm_flatcfg_bin_file_name = 'aradiagd__prp_class1_SWCL_flatcfg.bin'
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dest_DM/'etc'/'ecu-cfg')

    # Copy the flatbuffers config of rb-dm persistency
    str_flatcfg_bin_file_name = 'str_rb_dm__prp_class1_SWCL_flatcfg.bin'
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/str_flatcfg_bin_file_name, dest_DM/'etc'/'ecu-cfg')

    # Copy the flatbuffers config of rb-dm log
    log_flatcfg_bin_file_name = 'log_rb_dm__prp_class1_SWCL_flatcfg.bin'
    FsLocal.copy(test_image_config_dir/'flatcfg'/'prp_class1_swcl'/log_flatcfg_bin_file_name, dest_DM/'etc'/'ecu-cfg')

    # rb diag lib for test applications
    FsLocal.copy(source_bin/'lib'/'librb-diag.so', test_image_fs_extra_directory/'lib')

    # generate batch files "ctsX" with CTs for parallel execution and add them
    if len(list_of_component_tests) <= 12: # no parallel execution for up to 12 files (developer use case)
        num_of_parallel_component_test_executions = 1
    LOGGER.info(f'num_of_parallel_component_test_executions = {num_of_parallel_component_test_executions}')
    write_cts_files(list_of_component_tests, dest_test)

    FsLocal.copy(
        source_tests/'VRTE_CT'/'scripts',
        dest_test,
        ['remove_pw.sh', 'run_ct_batch.sh', 'run_all_ct_batches.sh']
    )

def customParser(parser : argparse.ArgumentParser):
     parser.add_argument('-a', '--ara_version', help='autosar version', default = 'ar-21-11')

def main():
    """ main """
    args: argparse.Namespace = Util.parse_arguments(customParser)
    # read variant data
    variant_management: VariantManagement = VariantManagement.instance(profiles=Path(args.profiles_path), variant=args.variant, domain=args.domain)

    cwd = Path.cwd()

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

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd/'_ct_fs_extra'
    FsLocal.create_directory(test_image_fs_extra_directory)

    # Folder to store the generated configuration artifacts
    global test_image_config_dir
    test_image_config_dir = cwd/'_ct_configs'

    # construct target test image object
    target_image_builder: TargetImageBuilder = TargetImageBuilder(
        build_artifact_directory=cwd/'_ct_image',
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=conan_runtime_dependencies,
        tool_base_directory=cwd/'_ct_tools'
    )

    if args.command in ['all', 'install']:

        FsLocal.create_directory(test_image_config_dir)
        # Copy the arxml files from arxml and etc folder to test_image_config_dir.
        FsLocal.copy(cwd/'arxml'/ara_version, test_image_config_dir/'arxml' )
        FsLocal.copy(cwd/'etc'/ara_version, test_image_config_dir/'arxml' )

        # Create all DIA daemon flatbuffers config.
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
        # Assemble all artifacts needed for the test execution in ct_dir folder.
        # The ct_dir folder can be mounted in the ct docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        ct_dir = cwd/'_ct'
        FsLocal.create_directory(ct_dir)

        # store variant data for later use in ct_run.py
        variant_management.store(ct_dir)

        # copy CT test execution entry point script
        FsLocal.copy(cwd/'tests'/'VRTE_CT'/'scripts'/'ct_run.py', ct_dir)

        # extract the images produced by JSPL to ct_dir
        target_image_builder.copy_target_image_files(ct_dir)

        # qemu_config.json for QEMU startup
        qemu_config_json_source = cwd/'tests'/'VRTE_CT'/'scripts'/variant_management.variant_data.target_info.operating_system.name/'qemu-config.json'
        FsLocal.copy(qemu_config_json_source, ct_dir)

        # logAnalyzer
        FsLocal.copy(cwd/'tests'/'VRTE_CT'/'logAnalyzer'/'testPlugins.py', ct_dir/'logAnalyzer')

        FsLocal.copy(cwd/'tests'/'VRTE_CT'/'scripts'/'execution_error.xml', ct_dir)


if __name__ == '__main__':
    main()
