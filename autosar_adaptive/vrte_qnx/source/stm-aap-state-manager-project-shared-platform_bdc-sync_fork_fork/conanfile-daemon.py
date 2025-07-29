
'''
(C) 2020-2021 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''
import conanfile_daemon_requirements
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
        self.requires(conanfile_daemon_requirements.stm_project_if)
        self.requires(conanfile_daemon_requirements.per_lib)
        self.requires(conanfile_daemon_requirements.flatcfg_lib)
        self.requires(conanfile_daemon_requirements.flatbuffers)
        self.requires(conanfile_daemon_requirements.nm_network_manager)

    def build_requirements(self):
        self.build_requires(conanfile_daemon_requirements.googletest_vrte, force_host_context=True)
        self.build_requires(conanfile_daemon_requirements.machine_manifest, force_host_context=True)
        self.build_requires(conanfile_daemon_requirements.smc_generator)
        self.build_requires(conanfile_daemon_requirements.vrte_fs_processor_cli, force_host_context=True)

        self.output.info(f'self.options.ARA_VERSION: {self.options.ARA_VERSION}')
        self.output.info(f'self.options.CM_ACTIVATED: {self.options.CM_ACTIVATED}')
        self.output.info(f'self.options.STM_PRODUCTION_BUILD: {self.options.STM_PRODUCTION_BUILD}')
        self.output.info(f'self.options.STM_SAFE_MEMORY_ALLOCATOR: {self.options.STM_SAFE_MEMORY_ALLOCATOR}')

    def build(self):
        cmake = self._configure_cmake(definitions={"ARA_VERSION":self.options.ARA_VERSION,
                                                   "CM_ACTIVATED":self.options.CM_ACTIVATED,
                                                   "STM_PRODUCTION_BUILD":self.options.STM_PRODUCTION_BUILD,
                                                   "STM_SAFE_MEMORY_ALLOCATOR":self.options.STM_SAFE_MEMORY_ALLOCATOR})
        cmake.build(target='stm-daemon')
        cmake.install()

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def package_info(self):
        super().package_info()

        dsl_dir = Path(self.package_folder, 'studioartifacts', 'dsls')
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob('*.ecucfgdsl')]

        ftl_dir = Path(self.package_folder, 'studioartifacts', 'ftls')
        self.user_info.ftl_dir = str(ftl_dir)
