from conans import ConanFile, CMake
import os
import sys
from six import StringIO
from pathlib import Path
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conan_requirements import *

class NmUnitTestConan(ConanFile):
    name = "nm-network-manager"
    description = "<Dummy>"
    license = "<Dummy>"
    url = "https:/dev.azure.com/bosch-denso-common/VRTE-NetworkManagement/_git/nm-aap-network-manager"

    exports = "conan_requirements.py"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = vrte_conan_base_requirement
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-20-11", "ar-21-11"],
        "coverage" : ["ON", "OFF"]
    }
    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "coverage" : "ON"
    }
    def requirements(self):
        self.requires(core_types_requirement)
        self.requires(com_communication_manager_requirement)
        self.requires(log_framework_if_requirement)
        self.requires(exm_executionclient_lib_requirement)
        self.requires(flatcfg_lib_requirement)
        self.requires(safe_json_parser_lib_requirement)

    def build_requirements(self):
        self.build_requires(flatbuffers_requirement, force_host_context=True)
        self.build_requires(googletest_vrte_requirement, force_host_context=True)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        # Use the root folder as source folder
        cmake.configure(source_folder="../../", build_folder=self._build_dir)
        return cmake

    def build(self):
        if self.settings.os == "Neutrino" and \
           self.settings.arch == "x86_64" and \
           self.options.coverage == 'ON': # CTC is supported only for QNX x86_64 but can be user-disabled
            code_coverage = "ON"
        else:
            code_coverage = "OFF"
        cmake = self._configure_cmake(
          definitions={
            "coverage": code_coverage,
            "build_unit_tests": "ON"
          }
        )
        cmake.build(target='ut')
        # Do setup steps for UTs.
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(f'running ut_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        ut_setup_out = StringIO()
        try:
            self.run(f'{sys.executable} -u tests/UTs/scripts/ut_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug', output=ut_setup_out)
        finally:
            self.output.warn(ut_setup_out.getvalue())

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

