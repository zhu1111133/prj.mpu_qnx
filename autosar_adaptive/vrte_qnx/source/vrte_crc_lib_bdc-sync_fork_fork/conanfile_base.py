# copyright 2023 Robert Bosch GmbH. All rights reserved.

from pathlib import Path
from conans import ConanFile


class CrcLibConanBase(ConanFile):
    # custom variable: used to set name in derived classes
    package_name = "vrte_crc_lib"

    # custom variable: mapping of dependency package names to package refs (required in test script setup.py)
    packages_map = {
        "googletest-vrte": "googletest-vrte/1.12.8@vrte-ci-prj10/stable",
        "ctc": "ctc/1.0.4@vrte-ci-prj10/stable",
    }

    # metadata
    name = f"{package_name}.base"
    description = f"Base class for {package_name}"
    license = "proprietary"
    author = "CUBAS, DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Central/_git/vrte_crc_lib"
    revision = "auto"

    # make sure this file is exported in the package
    exports = str(Path(__file__).name)

    # what platform information do we provide when building
    settings = ("os", "arch", "compiler")

    # tell Conan to inherit from VRTE base class
    # provides variables: self._bin_dir, self._build_dir
    python_requires = "vrte-conan-base/2.0.0@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    # Conan options
    options = {
        "safety": [True, False]
    }

    default_options = {
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    # build requirements (tools and test frameworks) for package
    def build_requirements(self) -> None:
        self.test_requires(CrcLibConanBase.packages_map["googletest-vrte"])
        self.test_requires(CrcLibConanBase.packages_map["ctc"])
