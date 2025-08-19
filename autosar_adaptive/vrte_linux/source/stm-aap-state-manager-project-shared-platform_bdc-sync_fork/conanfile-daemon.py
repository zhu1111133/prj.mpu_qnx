
'''
(C) 2020-2021 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''
import os, subprocess
import conanfile_daemon_requirements
from conans import CMake
from pathlib import Path

class StmProjectDaemon(conanfile_daemon_requirements.ConanFileStm):
    name = "stm-project-daemon"
    description = "State Management Service for AUTOSAR Adaptive Platform - STM Daemon"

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
        self.requires(conanfile_daemon_requirements.stm_generic_lib)
        self.requires(conanfile_daemon_requirements.stm_project_if)
        self.requires(conanfile_daemon_requirements.per_lib)
        self.requires(conanfile_daemon_requirements.flatcfg_lib)
        self.requires(conanfile_daemon_requirements.flatbuffers)

    def build_requirements(self):
        self.build_requires(conanfile_daemon_requirements.docs_as_code_theme)
        self.build_requires(conanfile_daemon_requirements.googletest_vrte, force_host_context=True)
        self.build_requires(conanfile_daemon_requirements.machine_manifest, force_host_context=True)
        self.build_requires(conanfile_daemon_requirements.smc_generator)
        self.build_requires(conanfile_daemon_requirements.vrte_docs_conf)

        self.output.info(f'self.options.ARA_VERSION: {self.options.ARA_VERSION}')

    def build(self):
        # In a pipeline build, we check for a branch with the same name in stm-generic.
        if self._is_pipeline_build():
            self._build_generic()

        cmake = self._configure_cmake(definitions={"ARA_VERSION":self.options.ARA_VERSION})
        cmake.build(target='stm-daemon')
        cmake.install()

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def package_info(self):
        super().package_info()
        studio_artifacts_src_path ='src/stm-project/studioartifacts'
        ara_version = str(self.options.ARA_VERSION)

        dsl_dir = Path(self.package_folder, studio_artifacts_src_path, 'dsls' , ara_version)
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob('*.ecucfgdsl')]

        ftl_dir = Path(self.package_folder, studio_artifacts_src_path, 'ftls' , ara_version)
        self.user_info.ftl_dir = str(ftl_dir)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        self.output.info(cmake.definitions)
        cmake.verbose = True
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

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
