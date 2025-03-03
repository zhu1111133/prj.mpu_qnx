from conans import ConanFile, CMake
import os
from os import environ
import sys
from six import StringIO
import conanfile_constants

class ExmAapExecutionManagerConan(ConanFile):
    name = "exm-execution-manager.comptest"
    description = "Compiles the Component tests from the ExecutionManagement"
    license = conanfile_constants.LICENSE
    url = conanfile_constants.URL
    revision = conanfile_constants.REVISION
    author = conanfile_constants.AUTHOR

    exports = "conanfile_constants.py"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = conanfile_constants.SETTINGS
    # generators maintained in base class

    # Add vrte base logic
    python_requires = conanfile_constants.PYTHON_REQUIRES
    python_requires_extend = conanfile_constants.PYTHON_REQUIRES_EXTEND

    options = conanfile_constants.OPTIONS

    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "LOGGER_TYPE": 'ARALOG',
        "EXM_BUILD_SCOPE" : "daemon",
        "CONFIG_TYPE" : "FLATBUFFER",
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        # Build order level 1
        self.requires(conanfile_constants.core_types)
        self.requires(conanfile_constants.safe_json_parser)
        self.requires(conanfile_constants.pipc)
        # Build order level 2
        self.requires(conanfile_constants.flatcfg_lib)
        self.requires(conanfile_constants.ucms_ipc)
        # Build order level 5
        self.requires(conanfile_constants.log_framework_if)
        # Build order level 6
        self.requires(conanfile_constants.phm_lib)

    def build_requirements(self):
        self.build_requires(conanfile_constants.googletest_vrte, force_host_context=True)
        self.build_requires(conanfile_constants.flatbuffers, force_host_context=True)
        self.build_requires(conanfile_constants.log_cfg_adaptor, force_host_context=True)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        cmake.verbose = True
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        cmake = CMake(self)
        cmake = self._configure_cmake(definitions={"ARA_VERSION": self.options.ARA_VERSION,
                                                   "EXM_BUILD_SCOPE": self.options.EXM_BUILD_SCOPE,
                                                   "BUILD_CT" : "TRUE"})
        cmake.build(target="build_CT")
        cmake.build(target="install_CT")


    def package(self):
        """Package all artifacts."""
        # package the _ut folder content
        self.copy(os.path.join("_ct", "*"), src=".")


        # self.run('cmake --install ' + self._build_dir + ' --component VRTE_CT')

        # Do setup steps for UTs.
        # variant_id = os.environ['VARIANT_ID']
        # domain = os.environ['DOMAIN']
        # VariantDataPackageName = os.environ['VARIANTDATAPACKAGENAME']
        # print(f'running ct_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # # is then missing the pip packages or having the wrong version
        # # using sys.executable the same binary is used for subprocess calls as this script was called
        # ut_setup_out = StringIO()
        # try:
        #     self.run(f'{sys.executable} -u tests/CT/scripts/ct_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug', output=ut_setup_out)
        # finally:
        #     self.output.warn(ut_setup_out.getvalue())
