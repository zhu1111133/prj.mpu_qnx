from conans import ConanFile
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conan_requirements import *

class NmNetworkManagerStudioartifactsDslTest(ConanFile):
    name = "swetest-nm-network-manager-dsl-test"
    description = "swetest-nm-network-manager-dsl-test"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-NetworkManagement/_git/nm-aap-network-manager"
    revision = "auto"
    author = "NM"
    generators = [ "virtualenv" ]

    def build_requirements(self):
        self.build_requires(vrte_fs_processor_cli_requirement, force_host_context=True)
