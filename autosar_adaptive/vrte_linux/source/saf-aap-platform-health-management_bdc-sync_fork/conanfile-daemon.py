from conanfile_phm_constants import PhmBaseConan

class SafAapPlatformHealthManagementDaemonConan(PhmBaseConan):
    name = "phm-daemon"
    description = "The daemon is a process that supervises and detects logical and timing violations of Adaptive executables based on a configured checkpoints. Violations will be reported by the daemon process."
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    def requirements(self):
        for requiredpackage in self.daemon_requirements:
            self.requires(requiredpackage)

    def build(self):
        super().build(definitions={
            "BUILD_PACKAGE_DAEMON": "ON",
            "ARA_VERSION": self.options.ARA_VERSION,
            # Component test are activated within the daemon build for pipeline efficency reasons. 
            # The DAEMON Package will already build all components therefore it is a small overhead to the componen tests additionally.
            # This prevents a rebuild of all components in the component test step.
            "BUILD_PACKAGE_TEST_CT": "ON",
        })

    def package(self):
        """ Package all artifacts. """
        # Only package phm daemon without test configurations (.../etc/* folder)
        self.copy("saf-aap-platform-health-management/*", src=self._bin_dir, excludes='**/etc/*')
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
