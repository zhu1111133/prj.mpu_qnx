from conans import ConanFile


class FlatcfgConan(ConanFile):
    name = "flatcfg-lib"
    description = "Implementation of flatcfg"
    license = "proprietary"
    author = "DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-EcuConfiguration/_git/flatcfg"
    revision = "auto"

    settings = "os", "arch", "compiler"

    # Add vrte base class to provide below used var self._bin_dir and self._build_dir
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    # Define same options like sw package
    options = {}
    default_options = {}

    def requirements(self):
        self.requires("core-types/[^1.4.6]@vrte-ci-prj4/testing")
        self.requires("flatbuffers-lib/[^4.0.3]@vrte-ci-prj4/testing")

    def build_requirements(self):
        userprj4 = "vrte-ci-prj4"
        self.build_requires(
            "googletest-vrte/1.12.3@{}/testing".format(userprj4), force_host_context=True)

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
