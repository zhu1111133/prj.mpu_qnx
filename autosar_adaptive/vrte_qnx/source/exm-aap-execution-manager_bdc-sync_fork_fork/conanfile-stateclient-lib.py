from conans import ConanFile
import conanfile_constants

class ExmAapExecutionManagerCommonStateclientLibConan(ConanFile):
    name = "exm-stateclient-lib"
    description = "Library based on the AUTOSAR Execution Client API"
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
        "EXM_BUILD_SCOPE" : "stateclient",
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
        # Build order level 3
        self.requires(conanfile_constants.log_cfg_adaptor)
        # Build order level 5
        self.requires(conanfile_constants.log_framework_if)


    def build(self):
        super().build(definitions={
            "EXM_BUILD_SCOPE": self.options.EXM_BUILD_SCOPE,
            "ARA_VERSION" : self.options.ARA_VERSION,
            "CONFIG_TYPE" : self.options.CONFIG_TYPE
            }
        )

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
