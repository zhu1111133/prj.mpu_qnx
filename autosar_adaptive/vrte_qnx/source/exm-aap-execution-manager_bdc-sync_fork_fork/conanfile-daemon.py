from conans import ConanFile
import conanfile_constants


class ExmAapExecutionManagerCommonDaemonProgConan(ConanFile):
    name = "exm-daemon"
    description = "Execution Management daemon"
    license = conanfile_constants.LICENSE
    url = conanfile_constants.URL
    revision = conanfile_constants.REVISION
    author = conanfile_constants.AUTHOR

    exports = "conanfile_constants.py"

    # Settings must relate to ~/.conan/settings.yml and be
    # a subset, are parameterized by the profile
    settings = conanfile_constants.SETTINGS
    # generators maintained in base class

    # Add vrte base logic
    python_requires = conanfile_constants.PYTHON_REQUIRES
    python_requires_extend = conanfile_constants.PYTHON_REQUIRES_EXTEND

    options = conanfile_constants.OPTIONS

    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "LOGGER_TYPE": "ARALOG",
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
        # Build order level 3
        self.requires(conanfile_constants.log_cfg_adaptor)
        # Build order level 5
        self.requires(conanfile_constants.log_framework_if)
        # Build order level 6
        self.requires(conanfile_constants.phm_lib)

    def build_requirements(self):
        self.build_requires(conanfile_constants.googletest_vrte, force_host_context=True)
        self.build_requires(conanfile_constants.flatbuffers, force_host_context=True)

    def build(self):
        super().build(definitions={
            "EXM_BUILD_SCOPE": self.options.EXM_BUILD_SCOPE,
            "ARA_VERSION" : self.options.ARA_VERSION,
            }
        )

    def package(self):
        """ Conan package method. """
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
        self.copy(pattern=f"*", dst="exm-aap-execution-manager/bin", src="_bin/exm-aap-execution-manager/bin", keep_path=False)
        self.copy(pattern=f"*", dst="include", src="_bin/include", keep_path=True)
        self.copy(pattern=f"*", dst="lib", src="_bin/lib", keep_path=False)
        self.copy(pattern=f"*", dst="share/include/mocks", src="_bin/share/include/mocks", keep_path=False)

