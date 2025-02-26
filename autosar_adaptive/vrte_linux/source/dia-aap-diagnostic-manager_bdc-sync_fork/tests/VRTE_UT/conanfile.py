from conans import ConanFile, CMake
import os
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
from conan_requirements import *

class DiaDiagnosticManagerUnitTestConan(ConanFile):
    name = "swetest-dia-diagnostic-manager-ut"
    description = "Self-contained dia-diagnostic-manager unit test package."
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
        self.build_requires(com_communication_manager_requirement, force_host_context=True)
        self.build_requires(core_types_requirement, force_host_context=True)
        self.build_requires(exm_executionclient_lib_requirement, force_host_context=True)
        self.build_requires(flatbuffers_requirement, force_host_context=True)
        self.build_requires(flatcfg_lib_requirement, force_host_context=True)
        self.build_requires(gitversion_dotnet_requirement)
        self.build_requires(googletest_vrte_requirement, force_host_context=True)
        self.build_requires(log_framework_if_requirement, force_host_context=True)
        self.build_requires(per_lib_requirement, force_host_context=True)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        # Use the root folder as source folder
        cmake.configure(source_folder="../../", build_folder=self._build_dir)
        return cmake

    def build(self):
        if self.settings.os == "Neutrino" and self.settings.arch == "x86_64": # CTC is supported only for QNX x86_64
            coverage = "ctc"
        else:
            coverage = "none"
        cmake = self._configure_cmake(definitions={"BUILD_COVERAGE":coverage, "BUILD_TESTING":"ON", "ARA_VERSION": self.options.ARA_VERSION})
        cmake.build(target='ut')

        # Do setup steps for UTs.
        variant_id = self.options.variant
        domain = self.options.domain
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']

        print(f'running ut_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.run(f'{sys.executable} -u tests/VRTE_UT/scripts/ut_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

    def package(self):
        """ Package all artifacts. """
        # package the _ut folder content
        self.copy(os.path.join("_ut", "*"), src=".")
