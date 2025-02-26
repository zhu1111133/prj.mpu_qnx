# copyright 2023 Robert Bosch GmbH. All rights reserved.

from pathlib import Path
from conans import ConanFile


class FlatcfgConanBase(ConanFile):
    # custom variable: used to set name in derived classes
    package_name = "flatcfg-lib"

    # custom variable: mapping of dependency package names to package refs (required in test script setup.py)
    packages_map = {
        "core-types": "core-types/4.1.6@vrte-ci-prj10/stable",
        "flatbuffers-lib": "flatbuffers-lib/4.5.5@vrte-ci-prj10/stable",
        "googletest-vrte": "googletest-vrte/1.12.8@vrte-ci-prj10/stable",
        "ctc": "ctc/1.0.4@vrte-ci-prj10/stable",
    }

    # metadata
    name = f"{package_name}.base"
    description = f"Base class for {package_name}"
    license = "proprietary"
    author = "DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-EcuConfiguration/_git/flatcfg"
    revision = "auto"

    # make sure this file is exported in the package
    exports = str(Path(__file__).name)

    # what platform information do we provide when building
    settings = ("os", "arch", "compiler")

    # tell Conan to inherit from VRTE base class
    # provides variables: self._bin_dir, self._build_dir
    python_requires = "vrte-conan-base/2.0.0@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    # Conan options (we don't really use this because it has to be passed via `conan install`)
    options = {"safety": [True, False]}
    default_options = {"safety": False}

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    # requirements for package (linked into final binary)
    def requirements(self) -> None:
        self.requires(FlatcfgConanBase.packages_map["core-types"])
        self.requires(FlatcfgConanBase.packages_map["flatbuffers-lib"])


    # build requirements (tools and test frameworks) for package
    def build_requirements(self) -> None:
        self.test_requires(FlatcfgConanBase.packages_map["googletest-vrte"])
        self.test_requires(FlatcfgConanBase.packages_map["ctc"])
