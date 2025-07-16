from conans import ConanFile, CMake
import os
import sys
import shutil
from six import StringIO
sys.path.append(os.path.dirname(os.path.dirname(os.path.dirname(__file__))))
from conanfile_someip_base import DsomeipBaseConan

CONAN_USER = 'vrte-ci' # as per story 33299 there should be more than 5 lines after this to avoid collisions








class DsomeipConanBT(DsomeipBaseConan):
    name = "com-someip"
    description = "Binary tests for dsomeip"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    options = {
        "use_custom_dsl": ["ON", "OFF"],
        "safety": [True, False]
    }

    default_options = {
        "use_custom_dsl": "ON",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    # Add vrte base logic
    python_requires = DsomeipBaseConan.python_requires
    python_requires_extend = DsomeipBaseConan.python_requires_extend

    def requirements(self):
        for requirement in self.common_bt_requirements:
            self.requires(requirement)
        
    def build_requirements(self):
        self.common_bt_build_requirements()

    def imports(self):
        super().imports()

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        # Use the root folder as source folder
        cmake.configure(source_folder="../../", build_folder=self._build_dir)
        return cmake

    def build(self):
        cmake = self._configure_cmake(
          definitions = {
              'build_qualification_tests': 'ON',
              'COM_USE_VRTE_FS_CACHE': 'OFF'
          }
        )
        cmake.build()
        cmake.install()
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_IT')
        variant_id = os.environ['VARIANT_ID']
        domain = os.environ['DOMAIN']
        VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        print(f'running bt_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        bt_setup_out = StringIO()
        try:
            self.run(f'{sys.executable} -u tests/COMMON_BT/scripts/bt_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug', output=bt_setup_out)
        finally:
            self.output.warn(bt_setup_out.getvalue())

    def package(self):
        """ Conan package method. """
        shutil.rmtree(os.path.join(self._bin_dir, 'rb-com') , ignore_errors=True)
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def generate(self):
        """Generate additional files for the project."""
        # Poor man's toolchain generator for cmake: Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")

    def package_info(self):
        super().package_info()

