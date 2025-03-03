import os
from conans import ConanFile


class VrteCrcLibConan(ConanFile):
    name = "vrte_crc_lib"
    description = "Implementation of CRC functionality"
    license = "proprietary"
    author = "CUBAS, DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/vrte_crc_lib"
    revision = "auto"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {}
    default_options = {}

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True)

    def build(self):
        super().build(verbose=False)

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir,
                  excludes=('**/test/*', '**/tests/*', 'test/*'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

        # Copy test binaries for SYS.4
        # temporary solution until Binary test package is enabled
        self.copy(os.path.join("share", "test", "*"), src=self._bin_dir)
