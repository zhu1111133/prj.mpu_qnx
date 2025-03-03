import os, sys

curDir = os.path.dirname(os.path.abspath(__file__))
project_dir = os.path.dirname(os.path.dirname(curDir))
sys.path.append(project_dir)


from conanfile_phm_base import PhmBaseConan

class SafAapPlatformHealthManagementDslTestConan(PhmBaseConan):
    name = "phm-dsl-test"
    description = "PHM DSL Test"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    def build_requirements(self):
        self.build_requires(self.package_version["vrte_fs_processor_cli"], force_host_context=True)
