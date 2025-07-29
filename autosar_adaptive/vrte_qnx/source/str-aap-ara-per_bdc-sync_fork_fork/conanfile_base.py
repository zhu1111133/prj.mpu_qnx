import os

from conans import ConanFile
from pathlib import Path

from conan_dependencies import ARA_PER_CONAN_DEPENDENCIES


class AraPerConanBase(ConanFile):

    # custom variable: used to set name in derived classes
    package_name = "per-lib"

    # metadata
    name = f"{package_name}.base"
    description = f"Base class for {package_name}"
    license = "proprietary"
    author = "DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-StorageManagement/_git/str-aap-ara-per"
    revision = "auto"

    # make sure this file is exported in the package
    exports = [str(Path(__file__).name), "conan_dependencies.py"]

    # what platform information do we provide when building
    settings = ("os", "arch", "compiler")

    # tell Conan to inherit from VRTE base class
    # provides variables: self._bin_dir, self._build_dir
    python_requires = "vrte-conan-base/2.0.0@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    # Conan options (we don't really use this because it has to be passed via `conan install`)
    options = {
        "ARA_VERSION" : ["ar-21-11"],
        "safety": [True, False]
        }

    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "safety": False
        }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    # requirements for package (linked into final binary)
    def requirements(self) -> None:
        deps = [d for d in ARA_PER_CONAN_DEPENDENCIES if d.is_direct and d.is_runtime]
        for d in deps:
            self.requires(d.reference())
        # get devtools if target is Linux x86_64 and not running on pipeline
        if self.settings.os == "Linux" and self.settings.arch == "x86_64":
            if os.environ.get("LOCAL_ENABLE_MEMORY_PROFILING"):
                self.requires("yocto-devtools/3.8.0-202303b1@vrte-ci/tools")

    # build requirements (tools and test frameworks) for package
    def build_requirements(self) -> None:
        deps = [d for d in ARA_PER_CONAN_DEPENDENCIES if d.is_direct and not d.is_runtime]
        for d in deps:
            self.build_requires(d.reference(), force_host_context=True)
