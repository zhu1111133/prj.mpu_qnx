'''
(C) 2020-2023 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

import sys, os
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
import conanfile_daemon_requirements

PROJECT_PATH = str(Path(__file__).resolve().parent.parent.parent)

class StmProjectDaemon(conanfile_daemon_requirements.ConanFileStm):
    name = 'stm-project-daemon-bt'

    def requirements(self):
        self.requires(conanfile_daemon_requirements.core_types)
        self.requires(conanfile_daemon_requirements.com_communication_manager)
        self.requires(conanfile_daemon_requirements.log_framework_if)
        self.requires(conanfile_daemon_requirements.log_dlt_lib)
        self.requires(conanfile_daemon_requirements.dia_diagnostic_manager)
        self.requires(conanfile_daemon_requirements.exm_executionclient_lib)
        self.requires(conanfile_daemon_requirements.exm_stateclient_lib)
        self.requires(conanfile_daemon_requirements.phm_lib)
        self.requires(conanfile_daemon_requirements.phm_recovery_lib)
        self.requires(conanfile_daemon_requirements.stm_project_if)
        self.requires(conanfile_daemon_requirements.per_lib)
        self.requires(conanfile_daemon_requirements.flatcfg_lib)
        self.requires(conanfile_daemon_requirements.flatbuffers)
        self.requires(conanfile_daemon_requirements.nm_network_manager)

    def build_requirements(self):
        self.build_requires(conanfile_daemon_requirements.googletest_vrte, force_host_context=True)
        self.build_requires(conanfile_daemon_requirements.machine_manifest, force_host_context=True)
        self.build_requires(conanfile_daemon_requirements.smc_generator)

        self.output.info(f'self.options.ARA_VERSION: {self.options.ARA_VERSION}')
        self.output.info(f'self.options.CM_ACTIVATED: {self.options.CM_ACTIVATED}')
        self.output.info(f'self.options.STM_PRODUCTION_BUILD: {self.options.STM_PRODUCTION_BUILD}')
        self.output.info(f'self.options.STM_SAFE_MEMORY_ALLOCATOR: {self.options.STM_SAFE_MEMORY_ALLOCATOR}')

    def build(self):
        cmake = self._configure_cmake(definitions={"ARA_VERSION":self.options.ARA_VERSION,
                                                   "CM_ACTIVATED":self.options.CM_ACTIVATED,
                                                   "STM_PRODUCTION_BUILD":self.options.STM_PRODUCTION_BUILD,
                                                   "STM_SAFE_MEMORY_ALLOCATOR":self.options.STM_SAFE_MEMORY_ALLOCATOR,
                                                   "BUILD_BT" : "TRUE"})
        cmake.build(target='stm-bt-binaries')
        cmake.install()

        # Only needed to do for a local run, when runing in the pipeline it will be done via yml file.
        if not self._is_pipeline_build():
            # support to run UT locally
            variant_id = self.options['MachineManifest'].variant
            domain = self.options['MachineManifest'].domain
            if 'VARIANTDATAPACKAGENAME' in os.environ:
                variant_data_package_name = os.environ['VARIANTDATAPACKAGENAME']
            else:
                variant_data_package_name = "_sys_variants"

            using_lockfile : str = ""
            if 'BT_SETUP_LOCKFILE' in os.environ:
                using_lockfile = f"--lockfile {os.environ['BT_SETUP_LOCKFILE']}"

            # usage of sys.executable instead of python3 is required here to make sure the proper python is used
            # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
            # is then missing the pip packages or having the wrong version
            # using sys.executable the same binary is used for subprocess calls as this script was called
            print(f'running bt_setup.py with {sys.executable} for variant {variant_id} and domain {domain} and variant_data_package_name {variant_data_package_name} {using_lockfile}')
            self.run(f'{sys.executable} -u {PROJECT_PATH}/tests/VRTE_BT/scripts/bt_setup.py all -v {variant_id} -d {domain} -p {variant_data_package_name} --debug -bf {self.build_folder} {using_lockfile}')
