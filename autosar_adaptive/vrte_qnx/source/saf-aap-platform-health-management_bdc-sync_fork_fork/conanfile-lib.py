from pathlib import Path
from conanfile_phm_base import PhmBaseConan

class SafAapPlatformHealthManagementLibConan(PhmBaseConan):
    name = "phm-lib"
    description = "PHM Library linked against Adaptive AUTOSAR executables"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"
    
    def requirements(self):
        for requiredpackage in self.lib_requirements:
                self.requires(requiredpackage)

    def build_requirements(self):
        """Build requirements."""
        for requiredpackage, host_context_value in self.sw_build_requirements.items():
            self.build_requires(requiredpackage, force_host_context=host_context_value)

    def build(self):
        super().build(definitions={
            "BUILD_PACKAGE_LIB": "ON",
            "ARA_VERSION": self.options.ARA_VERSION
        })

    def package(self):
        """ Package all artifacts. """ 
        self.copy("include/*", src=self._bin_dir)
        self.copy("lib/*", src=self._bin_dir)
        self.copy("share/*", src=self._bin_dir)
        self.copy("studioartifacts/*", src=self._bin_dir)
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

        # Keep deployment of test binaries and configs till BT package can be downloaded from sys
        self.copy("dynamic/*", src=self._bin_dir)
        self.copy("saf-aap-platform-health-management/*", src=self._bin_dir, excludes="**/log_*.bin")

    def package_info(self):
        super().package_info()
        dsl_dir = Path(self.package_folder, 'studioartifacts', 'dsls')
        self.user_info.dsls = [str(dsl) for dsl in dsl_dir.glob('*.ecucfgdsl')]
        
        ftl_dir = Path(self.package_folder, 'studioartifacts', 'ftls')
        self.user_info.ftl_dir = str(ftl_dir)