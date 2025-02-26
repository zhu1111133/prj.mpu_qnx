from conans import CMake, ConanFile, tools

import conanfile_constants
from conanfile_constants import SecocBaseConan

class SecocLibConan(SecocBaseConan):
    name = "secoc-lib"
    description = "<Dummy>"
    license = "scancode-proprietary-license"
    assert conanfile_constants.SW_PACKAGE_NAME == name

    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_constants.py"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = conanfile_constants.SETTINGS
    # generators maintained in base class

    # Add vrte base logic
    python_requires = conanfile_constants.PYTHON_REQUIRES
    python_requires_extend = conanfile_constants.PYTHON_REQUIRES_EXTEND

    # Specify options
    options = conanfile_constants.OPTIONS
    default_options = conanfile_constants.DEFAULT_OPTIONS

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def requirements(self):
        for requiredpackage in self.conan_requirements:
                self.requires(requiredpackage)

    def build_requirements(self):
        for requiredbuild in self.conan_build_requirements:
                self.test_requires(requiredbuild)

    def _configure_cmake(self):
        cmake = CMake(self)
        # Set to False or comment out to disable verbose output
        cmake.verbose = (
            True  # setting verbose must be before call to configure() function
        )
        # Hand over Conan options to CMake as variable
        cmake.definitions.update({"DO_COVERAGE": "True"})
        cmake.definitions.update({"VRTE_UT": "True"})
        cmake.definitions.update({"VRTE_QT": "True"})
        cmake.definitions.update({"VRTE_SCT": "True"})

        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        cmake = self._configure_cmake()
        cmake.install()

    def source(self):
        git = tools.Git()
        git.clone(self.url)
