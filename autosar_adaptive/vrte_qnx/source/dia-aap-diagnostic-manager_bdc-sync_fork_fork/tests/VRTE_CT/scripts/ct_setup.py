# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

""" component test setup """

import ast
import configparser
import logging
import os
import sys
from pathlib import Path
from typing import List, Optional
from pytatoo import FsLocal, SetupComponentTest, TargetImageBuilder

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


class DiaSetupComponentTests(SetupComponentTest):
    """ Setup component tests implementation. """

    _ara_version: str = ''
    _conanbuildinfo: Optional[configparser.ConfigParser] = None
    _test_image_config_dir: Path = Path()
    # number of parallel component test executions
    __num_of_parallel_component_test_executions = 4

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('a', 'ara_version', help='autosar version', default='ar-21-11')

    ## Search for files via pattern
    # \param[in] f_dir         -- Folder to search for files
    # \param[in] f_file_pattern -- Pattern used to select files from a given folder
    # \return list of files (without excluded ones)
    def _get_files_via_pattern(self, f_dir, f_file_pattern, f_exclude_list):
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

    def _create_flatcfg(self, config_dir: Path):
        LOGGER.info('Creating config files of other FCs for diagnostic manager')
        flatcfg_gen_dir=config_dir/'flatcfg'

        # Dict of dependency packages and corresponding DSL FC names (needed for fallback)
        dependency_dsl_fc_mapping = {
            'log-ecucfg-adaptor',
            'per-lib',
            'com-communication-manager'
        }

        result = os.system('$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b {arxml_path} -fp **.arxml -ic "TPS_MANI_CONSTR_10062" --sortElementsDuringSave modelupdate -j {communication_deployment_generator} -o {out_folder}'.format(
            arxml_path = config_dir/'arxml',
            communication_deployment_generator = Path("src/generator/dia/CommunicationDeployment.java").resolve(),
            out_folder = config_dir/'arxml',
        ))
        if 0!= result:
            print('VRTEB_FS_PROCESSOR_CLI_HOME returned value:', result)
            raise RuntimeError('Failed to generate Communication deployment. Please check tool output.')

        dsls = [ f'etc/{self._ara_version}/ARADIAGD.ecucfgdsl' ]
        for dependency_package_name in dependency_dsl_fc_mapping:
            dependency_dsls = self._conanbuildinfo[f'USER_{dependency_package_name}'].get('dsls')
            if dependency_dsls is None:
                raise RuntimeError(f'"{dependency_package_name}" did not provide \'dsls\' in its user_info section of the conan package!')
            else:
                dsls.extend(ast.literal_eval(dependency_dsls))

        # Handling for function clusters which already provide their dsl via conan
        dsl_parameters = ''
        for dsl in dsls:
            dsl_parameters += f'-dsl {dsl} '

        if dsl_parameters:
            result = os.system('$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b {arxml_path} -fp **.arxml -ic "TPS_MANI_CONSTR_10062" flatbuffers -flatc flatc {dsl_parameters} -o {out_folder}'.format(
                arxml_path = str(config_dir/'arxml'),
                out_folder = str(flatcfg_gen_dir),
                dsl_parameters = dsl_parameters,
            ))
            if 0!= result:
                print('VRTEB_FS_PROCESSOR_CLI_HOME returned value:', result)
                raise RuntimeError('Failed to generate flatbuffers config. Please check tool output.')

    def _write_cts_files(self, list_of_component_tests, dest_test):
        # each num_of_parallel_component_test_executions-th element is written into the same file
        if (self.__num_of_parallel_component_test_executions > len(list_of_component_tests)):
            self.__num_of_parallel_component_test_executions = len(list_of_component_tests)

        # initialize values
        stringList = []
        for index in range(0, self.__num_of_parallel_component_test_executions):
            stringList.append("export cts=\"")

        index = 0
        for elem in list_of_component_tests:
            stringList[index] = stringList[index] + str(elem) + " "
            index = (index+1)%self.__num_of_parallel_component_test_executions

        # write the strings into cts files
        for index in range(0, self.__num_of_parallel_component_test_executions):
            current_file_name = f'cts{index}'
            current_file_path = dest_test/current_file_name
            current_file = None
            current_file = open(current_file_path,'w')
            current_file.write("%s\""%(stringList[index][0:len(stringList[index])-1]))
            current_file.close()
            LOGGER.info(current_file_path)

    def _assemble_test_image_fs_extra_directory(self, test_image_fs_extra_directory):
        # startup file "startup_test.sh"
        startup_test_sh_source = self.paths.component_test_scripts_path/self.variant_data.target_info.operating_system.name/'startup_test.sh'
        FsLocal.copy(startup_test_sh_source, test_image_fs_extra_directory/'etc')

        print ("ara_version is -->", self._ara_version)

        # copy rb-dm with libs, configurations and test apps to test_image_fs_extra_directory
        source_etc = self.paths.cwd/'etc'
        source_bin = self.paths.cwd/'_bin'
        source_bin_DM = source_bin/'dia-diagnostic-manager'
        source_build = self.paths.cwd/'_build'
        source_build_bin = source_build/'bin'
        dest_DM = test_image_fs_extra_directory/'dia-diagnostic-manager'

        # DIAG CT files
        dest_test = test_image_fs_extra_directory/'share'/'test'
        dest_ct = dest_test/'ct'
        list_of_component_tests = []
        for ctBinary in self._get_files_via_pattern( source_build_bin, '*_CT', [] ):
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
            'libdia_plugin_persistence.so',
            'libdia_coreplugin_udd.so',
            'libdia_ukernel.so',
            'librb-dm-dcm-vrte.so',
            'librb-dm-dem-vrte.so',
            'librb-dm-flatcfg.so',
            'librb-dm-rbdiag-diagnosticservices-vrte.so',
            'librb-dm-rbdiag-eventmanagement-vrte.so',
            'librb-dm-rbdiag-udsservices-vrte.so',
            'librb-dm-service-interfaces-vrte.so',
            'librb-dm-extended-udsservices-vrte.so']
        )
        #add 'librb-dm-extended-udsservices-vrte.so' above for ExtednedServices Plugin CT  

        # Copy the flatbuffers config of rb-dm daemon
        dm_flatcfg_bin_file_name = 'aradiagd__prp_class1_SWCL_flatcfg.bin'
        FsLocal.copy(self._test_image_config_dir/'flatcfg'/'prp_class1_swcl'/dm_flatcfg_bin_file_name, dest_DM/'etc'/'ecu-cfg')

        # Copy the flatbuffers config of rb-dm persistency
        str_flatcfg_bin_file_name = 'str_rb_dm__prp_class1_SWCL_flatcfg.bin'
        FsLocal.copy(self._test_image_config_dir/'flatcfg'/'prp_class1_swcl'/str_flatcfg_bin_file_name, dest_DM/'etc'/'ecu-cfg')

        # Copy the flatbuffers config of rb-dm com
        com_flatcfg_bin_file_name = 'comclient_rb_dm__prp_class1_SWCL_flatcfg.bin'
        FsLocal.copy(self._test_image_config_dir/'flatcfg'/'prp_class1_swcl'/com_flatcfg_bin_file_name, dest_DM/'etc'/'ecu-cfg')

        # Copy the flatbuffers config of rb-dm log
        log_flatcfg_bin_file_name = 'log_rb_dm__prp_class1_SWCL_flatcfg.bin'
        FsLocal.copy(self._test_image_config_dir/'flatcfg'/'prp_class1_swcl'/log_flatcfg_bin_file_name, dest_DM/'etc'/'ecu-cfg')

        # generate batch files "ctsX" with CTs for parallel execution and add them
        if len(list_of_component_tests) <= 12: # no parallel execution for up to 12 files (developer use case)
            self.__num_of_parallel_component_test_executions = 1
        LOGGER.info('num_of_parallel_component_test_executions = %s', self.__num_of_parallel_component_test_executions)
        self._write_cts_files(list_of_component_tests, dest_test)

        FsLocal.copy(
            self.paths.component_test_scripts_path,
            dest_test,
            ['remove_pw.sh', 'run_ct_batch.sh', 'run_all_ct_batches.sh']
        )


    def execute(self):
        """ Setup method. """
        LOGGER.info('Setting up DIA component tests.')

        self._ara_version = self.arguments.get_argument('ara_version')
        LOGGER.info('autosar version is: %s', self._ara_version)

        # Check if the conan environment is sourced
        try:
            vrteb_fs_processor_cli_home = os.environ["VRTEB_FS_PROCESSOR_CLI_HOME"]
            print ("vrteb_fs_processor_cli_home =>", vrteb_fs_processor_cli_home)
        except KeyError as ex:
            raise RuntimeError ('Conan environment not sourced. Please execute ". activate.sh" on shell and try again.') from ex

        # Parse conan information
        self._conanbuildinfo = configparser.ConfigParser(allow_no_value=True)
        if not self._conanbuildinfo.read('conanbuildinfo.txt'):
            raise RuntimeError('Could not load conanbuildinfo.txt!')

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = self.paths.cwd / '_ct_fs_extra'
        FsLocal.create_directory(test_image_fs_extra_directory)

        # Folder to store the generated configuration artifacts
        self._test_image_config_dir = self.paths.cwd / '_ct_configs'

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.paths.cwd / '_ct_image',
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=self.paths.cwd / '_ct_tools'
        )

        if self.arguments.get_argument('command') in ['all', 'install']:

            FsLocal.create_directory(self._test_image_config_dir)
            # Copy the arxml files from arxml and etc folder to test_image_config_dir.
            FsLocal.copy(self.paths.cwd / 'arxml' / self._ara_version, self._test_image_config_dir / 'arxml' )
            FsLocal.copy(self.paths.cwd / 'etc' / self._ara_version, self._test_image_config_dir / 'arxml' )

            # Create all DIA daemon flatbuffers config.
            self._create_flatcfg(config_dir=self._test_image_config_dir)

            # install tooling
            LOGGER.info('install tooling')
            target_image_builder.install()

        if self.arguments.get_argument('command') in ['all', 'image', 'image+assembly']:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info('build target test image')
            self._assemble_test_image_fs_extra_directory(test_image_fs_extra_directory)
            target_image_builder.create()

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # Assemble all artifacts needed for the test execution in self.paths.component_test_executable_path folder.
            # The self.paths.component_test_executable_path folder can be mounted in the ct docker-image for
            # manual execution of tests.
            LOGGER.info('assemble test artifacts')

            # copy CT test execution entry point script
            FsLocal.copy(self.paths.cwd / 'tests' / 'VRTE_CT' / 'scripts' / 'ct_run.py', self.paths.component_test_executable_path)

            # extract the images produced by JSPL to self.paths.component_test_executable_path
            target_image_builder.copy_target_image_files(self.paths.component_test_executable_path)

            # qemu_config.json for QEMU startup
            qemu_config_json_source = self.paths.component_test_scripts_path / 'qemu-config.json'
            FsLocal.copy(qemu_config_json_source, self.paths.component_test_executable_path)

            # logAnalyzer
            FsLocal.copy(self.paths.cwd / 'tests' / 'VRTE_CT' / 'logAnalyzer' / 'testPlugins.py', self.paths.component_test_executable_path / 'logAnalyzer')

            FsLocal.copy(self.paths.component_test_scripts_path / 'execution_error.xml', self.paths.component_test_executable_path)

            # startup watcher
            FsLocal.copy(self.paths.cwd / 'tests' / 'VRTE_BT' / 'pytest' / 'lib', self.paths.component_test_executable_path)

if __name__ == '__main__':
    DiaSetupComponentTests().ara_dev_execute()
