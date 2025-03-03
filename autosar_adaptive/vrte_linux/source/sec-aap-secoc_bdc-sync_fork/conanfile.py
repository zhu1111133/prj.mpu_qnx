from conans import CMake, ConanFile, tools

import conanfile_constants


class SecocLibConan(ConanFile):
    name = "secoc-lib"
    description = "<Dummy>"
    license = "<Dummy>"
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

    def requirements(self):
        self.requires("core-types/1.4.6@vrte-ci-prj4/testing")
        self.requires("crypto-udsshm/5.3.0-rc.1@vrte-ci-prj4/testing")
        self.requires("log-framework-if/4.0.9-rc.1@vrte-ci-prj4/testing")
        self.requires("flatcfg-lib/4.0.4@vrte-ci-prj4/testing")

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True
        )
        self.build_requires(
            "flatbuffers/4.0.3@vrte-ci-prj4/testing", force_host_context=True
        )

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
