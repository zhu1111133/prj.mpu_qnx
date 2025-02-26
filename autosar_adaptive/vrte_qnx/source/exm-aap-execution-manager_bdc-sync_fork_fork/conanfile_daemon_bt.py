from conans import CMake, ConanFile, tools # pylint: disable=import-error
import os
import conanfile_constants

class ExmAapExecutionManagerConan(ConanFile):
    name = "exm-execution-manager.bintest"
    description = "Compiles the Binary tests from the ExecutionManagement"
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
        "LOGGER_TYPE": "ARALOG",
        "EXM_BUILD_SCOPE" : "ALL",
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
        # Build oreder level 3
        self.requires(conanfile_constants.log_cfg_adaptor)
        # Build order level 5
        self.requires(conanfile_constants.log_framework_if)
        # Build order level 6
        self.requires(conanfile_constants.phm_lib)

    def build_requirements(self):
        self.build_requires(conanfile_constants.flatbuffers, force_host_context=True)
        self.build_requires(conanfile_constants.googletest_vrte, force_host_context=True)

    def build(self):
        print("cpus is ", tools.cpu_count())
        cmake = CMake(self)

        definitions={
            "EXM_BUILD_SCOPE": self.options.EXM_BUILD_SCOPE,
            "BUILD_BT" : "TRUE",
            "ARA_VERSION" : self.options.ARA_VERSION,
            "CONFIG_TYPE" : self.options.CONFIG_TYPE
            }

        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)

        cmake.build(target="all")
        self.run('cd ' + self._build_dir + ';make install')

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-exm-daemon.yaml", dst="integration", src="integration", keep_path=False)

