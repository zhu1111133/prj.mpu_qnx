# @copyright 2023 ETAS GmbH. All rights reserved.

from conans import ConanFile
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conan_requirements import *

class DiaDiagnosticManagertStudioartifactsDslTest(ConanFile):
    name = "swetest-dia-diagnostic-manager-dsl-test"
    description = "swetest-dia-diagnostic-manager-dsl-test"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DiagnosticManagement/_git/dia-aap-diagnostic-manager"
    revision = "auto"
    author = "DIA"
    generators = [ "virtualenv" ]

    def build_requirements(self):
        self.build_requires(vrte_fs_processor_cli_requirement)
