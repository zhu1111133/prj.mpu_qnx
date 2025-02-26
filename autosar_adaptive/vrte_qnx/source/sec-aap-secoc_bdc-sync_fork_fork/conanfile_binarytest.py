from conans import ConanFile, CMake
import os
import conanfile_constants
from conanfile_constants import SecocBaseConan


class SecocLibConanBT(SecocBaseConan):
    name = conanfile_constants.SW_PACKAGE_NAME + ".bintest"
    description = "Binary tests package for " + conanfile_constants.SW_PACKAGE_NAME

    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_constants.py"
    exports = "conanfile_binarytest.py"

    # Define same settings like sw package
    settings = conanfile_constants.SETTINGS

    # Add vrte base class to provide below used var self._bin_dir and self._build_dir
    python_requires = conanfile_constants.PYTHON_REQUIRES
    python_requires_extend = conanfile_constants.PYTHON_REQUIRES_EXTEND

    # Define same options like sw package
    options = conanfile_constants.OPTIONS
    default_options = conanfile_constants.DEFAULT_OPTIONS

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
       for requiredpackage in self.binarytest_requirements:
            self.requires(requiredpackage)

    def build_requirements(self):       
      for requiredbuild in self.binarytest_build_requirement:
            self.build_requires(requiredbuild, force_host_context=True)


    def _configure_cmake(self):
        cmake = CMake(self)
        # Set to False or comment out to disable verbose output
        cmake.verbose = (
            True  # setting verbose must be before call to configure() function
        )
        cmake.definitions.update({"VRTE_QT": "True"})
        cmake.definitions.update({"VRTE_UT": "False"})
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        # Hand over Conan options to CMake as variable
        cmake = self._configure_cmake()
        cmake.build()
        # To run the build for a specific cmake target set it like this
        # https://docs.conan.io/en/latest/reference/build_helpers/cmake.html#build
        # cmake.build(target="QT")
        # self.run('cmake --install ' + self._build_dir + ' --component QT')

    # Have to implement the package() function since the package() function in the base class excludes all tests by default
    def package(self):

        """Package all BT artifacts."""
        self.copy(os.path.join('_bt', '*'), src='.')
        self.copy(os.path.join('pytest_bt.ini'), src='.')
        self.copy(os.path.join('traceability/'), src='.')
        self.copy(pattern=f"deployment-ruleset-secoc-lib.bintest.yaml", dst="integration", src="integration", keep_path=False)

    # No custom package_info() implementation required as of now since the consumption of test binaries is unclear
    # def package_info(self):
