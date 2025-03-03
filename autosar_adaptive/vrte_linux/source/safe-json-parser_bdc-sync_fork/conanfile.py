from conans import ConanFile


class SafeJsonParserConan(ConanFile):
    name = "safe-json-parser-lib"
    description = "Implementation of safe-json-parser"
    license = "proprietary"
    author = "DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Central/_git/safe-json-parser"
    revision = "auto"

    settings = "os", "arch", "compiler"

    # Add vrte base class to provide below used var self._bin_dir and self._build_dir
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True)

    # ENABLE_LOGGER is deprecated and not used in the project anymore.
    # It can be removed when it is no longer part of the sys-variants-profile (#35658)
    options = {"ENABLE_LOGGER": "ANY"}
    default_options = {"ENABLE_LOGGER": "ON"}

    def build(self):
        """ Conan build method. """
        super().build(verbose=False)

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir,
                  excludes=('**/test/*', '**/tests/*', 'test/*'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)
