from pathlib import Path
from typing import Dict, Optional

from conans import ConanFile
from conans import CMake


class AraPerConanBase(ConanFile):

    # custom variable: used to set name in derived classes
    package_name = "per-lib"

    # custom variable: mapping of dependency package names to package refs (required in test script setup.py)
    packages_map = {
        "core-types": "core-types/1.4.6@vrte-ci-prj4/testing",
        "exm-executionclient-lib": "exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing",
        "flatcfg-lib": "flatcfg-lib/4.0.4@vrte-ci-prj4/testing",
        "log-framework-if": "log-framework-if/4.0.9-rc.1@vrte-ci-prj4/testing",
        "vrte_crc_lib": "vrte_crc_lib/3.1.7@vrte-ci-prj4/testing",
        "googletest-vrte": "googletest-vrte/1.12.3@vrte-ci-prj4/testing",
        "flatbuffers": "flatbuffers/4.0.3@vrte-ci-prj4/testing",
    }

    # metadata
    # name = "per-lib.base"  # remove this comment when pipeline uses `conan inspect` instead of `grep`
    name = f"{package_name}.base"
    description = f"Base class for {package_name}"
    license = "proprietary"
    author = "DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-StorageManagement/_git/str-aap-ara-per"
    revision = "auto"

    # make sure this file is exported in the package
    exports = str(Path(__file__).name)

    # what platform information do we provide when building
    settings = ("os", "arch", "compiler")

    # tell Conan to inherit from VRTE base class
    # provides variables: self._bin_dir, self._build_dir
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    # Conan options (we don't really use this because it has to be passed via `conan install`)
    options = {"ARA_VERSION": ["ar-21-11"]}
    default_options = {"ARA_VERSION": "ar-21-11"}

    # requirements for package (linked into final binary)
    def requirements(self) -> None:
        self.requires(AraPerConanBase.packages_map["core-types"])
        self.requires(AraPerConanBase.packages_map["exm-executionclient-lib"])
        self.requires(AraPerConanBase.packages_map["flatcfg-lib"])
        self.requires(AraPerConanBase.packages_map["log-framework-if"])
        self.requires(AraPerConanBase.packages_map["vrte_crc_lib"])

    # build requirements (tools and test frameworks) for package
    def build_requirements(self) -> None:
        self.build_requires(AraPerConanBase.packages_map["googletest-vrte"], force_host_context=True)
        self.build_requires(AraPerConanBase.packages_map["flatbuffers"], force_host_context=True)

    # custom function: configure CMake
    def configure_cmake(self, definitions: Optional[Dict[str, str]] = None, verbose: bool = False) -> CMake:
        # create CMake helper instance
        cmake = CMake(self)
        cmake.verbose = verbose

        # set default options to be inherited by other conan files
        cmake.definitions.update({
            "ARA_VERSION": self.options.ARA_VERSION,         # used to set include directory
            "BUILD_SHARED_LIBS": "ON",                       # architect decision requires libraries be built shared
            "BUILD_TESTING": "OFF",                           # we can disable building specific tests later
            "ARA_PER_INSTALL_TEST_EXCLUDE_FROM_ALL": "OFF",  # install tests by default (if built)
        })
        if definitions is not None:
            cmake.definitions.update(definitions)

        # configure CMake (e.g. `cmake -S . -B _build`)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake
