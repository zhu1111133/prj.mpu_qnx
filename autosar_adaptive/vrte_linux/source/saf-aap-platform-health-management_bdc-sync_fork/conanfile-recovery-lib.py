from conanfile_phm_constants import PhmBaseConan

class SafAapPlatformHealthManagementRecoveryLibConan(PhmBaseConan):
    name = "phm-recovery-lib"
    description = "PHM Recovery Library linked against Adaptive AUTOSAR executables"
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"
    
    def requirements(self):
        for requiredpackage in self.recovery_lib_requirements:
            self.requires(requiredpackage)

    def build(self):
        super().build(definitions={
            "BUILD_PACKAGE_RECOVERY_LIB": "ON",
            "ARA_VERSION": self.options.ARA_VERSION
        })

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
