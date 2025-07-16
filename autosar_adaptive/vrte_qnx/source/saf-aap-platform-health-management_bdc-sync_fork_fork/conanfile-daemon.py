from conanfile_phm_base import PhmBaseConan

class SafAapPlatformHealthManagementDaemonConan(PhmBaseConan):
    name = "phm-daemon"
    description = "The daemon is a process that supervises and detects logical and timing violations of Adaptive executables based on a configured checkpoints. Violations will be reported by the daemon process."
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    def requirements(self):
        for requiredpackage in self.daemon_requirements:
            self.requires(requiredpackage)

    def build_requirements(self):
        """Build requirements."""
        for requiredpackage, host_context_value in self.sw_build_requirements.items():
            self.build_requires(requiredpackage, force_host_context=host_context_value)

    def build(self):
        super().build(definitions={
            "BUILD_PACKAGE_DAEMON": "ON",
            "ARA_VERSION": self.options.ARA_VERSION,
        })

    def package(self):
        """ Package all artifacts. """
        # Only package phm daemon without test configurations (.../etc/* folder)
        self.copy("saf-aap-platform-health-management/*", src=self._bin_dir, excludes='**/etc/*')
        self.copy("cmake/*", src=self._bin_dir)
        self.copy("share/*", src=self._bin_dir)
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def package_info(self):
        super().package_info()
        from pathlib import Path
        self.user_info.m2m_file = Path(self.package_folder, 'share/CommunicationDeployment/src/xaap/phm/CommunicationDeployment.java')
