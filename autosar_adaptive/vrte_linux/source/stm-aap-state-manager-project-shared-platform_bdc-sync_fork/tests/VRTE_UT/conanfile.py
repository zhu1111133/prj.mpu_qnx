
'''
(C) 2020-2021 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''
from conans import CMake
import sys
import os
import subprocess
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
import conanfile_daemon_requirements
from os import environ

PROJECT_PATH = str(Path(__file__).resolve().parent.parent.parent)

class StmProjectDaemon(conanfile_daemon_requirements.ConanFileStm):
    name = "stm-project-daemon-ut"

    def requirements(self):
        self.requires(conanfile_daemon_requirements.com_communication_manager)
        self.requires(conanfile_daemon_requirements.core_types)
        self.requires(conanfile_daemon_requirements.dia_diagnostic_manager)
        self.requires(conanfile_daemon_requirements.exm_executionclient_lib)
        self.requires(conanfile_daemon_requirements.exm_stateclient_lib)
        self.requires(conanfile_daemon_requirements.flatbuffers)
        self.requires(conanfile_daemon_requirements.flatcfg_lib)
        self.requires(conanfile_daemon_requirements.log_dlt_lib)
        self.requires(conanfile_daemon_requirements.log_framework_if)
        self.requires(conanfile_daemon_requirements.per_lib)
        self.requires(conanfile_daemon_requirements.phm_lib)
        self.requires(conanfile_daemon_requirements.phm_recovery_lib)
        self.requires(conanfile_daemon_requirements.stm_generic_lib)
        self.requires(conanfile_daemon_requirements.per_lib)
        self.requires(conanfile_daemon_requirements.stm_project_if)

    def build_requirements(self):
        self.build_requires(conanfile_daemon_requirements.googletest_vrte, force_host_context=True)
        self.build_requires(conanfile_daemon_requirements.machine_manifest, force_host_context=True)
        self.build_requires(conanfile_daemon_requirements.smc_generator)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        cmake.verbose = True
        # Use the root folder as source folder
        cmake.configure(source_folder="../../", build_folder="_build")
        return cmake

    def build(self):
        # In a pipeline build, we check for a branch with the same name in stm-generic.
        if self._is_pipeline_build():
            self._build_generic()

        cmake = self._configure_cmake(definitions={"CTC_COVERAGE": environ.get('CTC_COVERAGE', default="ON"),
                                        "ARA_VERSION":self.options.ARA_VERSION })
        cmake.build(target="stm-ut")
        if self._is_pipeline_build():
            # Do setup steps for UTs.
            variant_id = os.environ['VARIANT_ID']
            domain = os.environ['DOMAIN']
            if 'VARIANTDATAPACKAGENAME' in os.environ:
                variant_data_package_name = os.environ['VARIANTDATAPACKAGENAME']
            else:
                variant_data_package_name = "_sys_variants"
        else:
            # support to run UT locally
            variant_id = self.options['MachineManifest'].variant
            domain = self.options['MachineManifest'].domain
            if 'VARIANTDATAPACKAGENAME' in os.environ:
                variant_data_package_name = os.environ['VARIANTDATAPACKAGENAME'] + "/.data"
            else:
                variant_data_package_name = "_sys_variants/.data"

        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        print(f'running ut_setup.py with {sys.executable} for variant {variant_id} and domain {domain} and variant_data_package_name {variant_data_package_name}')
        self.run(f'{sys.executable} -u {PROJECT_PATH}/tests/VRTE_UT/scripts/ut_setup.py -v {variant_id} -d {domain} -p {variant_data_package_name} --debug')

    def _is_pipeline_build(self):
        """
        Check if the variable  environment `AZURE_DEVOPS_EXT_PAT` isn't empty.
        In that case the build environment is on Azure pipeline.
        Otherwise the build environment is locally.
        """

        return os.getenv('AZURE_DEVOPS_EXT_PAT') != None

    def _build_generic(self):
        variant_domain_path = self.options['MachineManifest'].variant + "_" + self.options['MachineManifest'].domain
        azure_token = os.getenv('AZURE_DEVOPS_EXT_PAT')
        domain_profile = variant_domain_path + "/domain_profile"
        build_profile = variant_domain_path + "/build_profile_swe"
        command = f'./scripts/do_cross_repo_build_azure_pipeline.sh {azure_token} {domain_profile} {build_profile}'
        self.output.info(command)
        subprocess.call(command, shell=True)
