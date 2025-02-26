from conans import CMake, ConanFile, tools # pylint: disable=import-error
import os
import conanfile_constants

class ExmAapExecutionManagerConan(ConanFile):
    name = "exm-execution-manager-binarytest"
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
        "CONFIG_TYPE" : "FLATBUFFER"
    }

    def requirements(self):
        # Build order level 1
        self.requires(conanfile_constants.core_types)
        self.requires(conanfile_constants.safe_json_parser)
        # Build order level 2
        self.requires(conanfile_constants.flatcfg_lib)
        self.requires(conanfile_constants.ucms_ipc)
        # Build oreder level 3
        self.requires(conanfile_constants.log_cfg_adaptor)
        # Build order level 5
        self.requires(conanfile_constants.log_framework_if)

    def build_requirements(self):
        self.build_requires(conanfile_constants.flatbuffers, force_host_context=True)
        self.build_requires(conanfile_constants.googletest_vrte, force_host_context=True)

    def build(self):
        definitions={
            "EXM_BUILD_SCOPE": self.options.EXM_BUILD_SCOPE,
            "QTs20" : "TRUE",
            "ARA_VERSION" : self.options.ARA_VERSION,
            "CONFIG_TYPE" : self.options.CONFIG_TYPE
            }

        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir, defs=definitions)

        cmake.build(target="all")
        self.run('cd ' + self._build_dir + ';make install')

        # cmake.build(target="rb-exmd")
        # self.run('cmake --install ' + self._build_dir + ' --component rb-exmd')
        # cmake.build(target="exm_state_client")
        # self.run('cmake --install ' + self._build_dir + ' --component exm_state_client')
        # cmake.build(target="ara_exec_execution_client")
        # cmake.build(target="ara_exec_execution_client_shared")
        # cmake.build(target="exm_execution_client")
        # self.run('cmake --install ' + self._build_dir + ' --component exm_execution_client')
        # cmake.build(target="ara_exec_state_client_shared")
        # self.run('cmake --install ' + self._build_dir + ' --component state_client')
        # cmake.build(target="ara_exec_execution_client_shared")
        # self.run('cmake --install ' + self._build_dir + ' --component execution_client')
        # cmake.build(target="VRTE_QT")
        # self.run('cmake --install ' + self._build_dir + ' --component VRTE_QT')

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-exm-daemon.yaml", dst="integration", src="integration", keep_path=False)

