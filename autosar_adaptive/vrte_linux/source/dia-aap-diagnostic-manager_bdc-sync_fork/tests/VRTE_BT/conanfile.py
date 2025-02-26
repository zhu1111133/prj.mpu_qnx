from conans import ConanFile, CMake
import os
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conan_requirements import *

class DiaDiagnosticManagerBinaryTestConan(ConanFile):
    name = "swetest-dia-diagnostic-manager-bt"
    description = "Self-contained dia-diagnostic-manager binary test package."
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DiagnosticManagement/_git/dia-aap-diagnostic-manager"
    revision = "auto"
    author = "DIA"

    exports = "conan_requirements.py"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = vrte_conan_base_requirement
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "variant" : "ANY",
        "domain" : "ANY",
        "ARA_VERSION" : ["ar-21-11"],
    }
    default_options = {
        "ARA_VERSION" : "ar-21-11",
    }

    def build_requirements(self):
        self.build_requires(flatbuffers_requirement, force_host_context=True)
        self.build_requires(log_ecucfg_adaptor_requirement, force_host_context=True)
        self.build_requires(per_lib_requirement, force_host_context=True)

    def build(self):
        variant_id = self.options.variant
        domain = self.options.domain
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        ara_version = self.options.ARA_VERSION

        print(f'running bt_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.run(f'{sys.executable} -u tests/VRTE_BT/scripts/bt_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug -a {ara_version} --parallel')

    def package(self):
        """ Package all BT artifacts. """
        self.copy(os.path.join("_bt", "*"), src=".")
