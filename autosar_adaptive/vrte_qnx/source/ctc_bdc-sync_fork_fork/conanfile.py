"""Conan recipe package for CTC++ binaries and addon files (configuration, headers, ...)."""

from os.path import join

# Legacy conan imports
from conans import CMake

from conan import ConanFile
from conan.tools.scm import Git
from conan.tools.files import copy
from conan.errors import ConanInvalidConfiguration


required_conan_version = ">=1.54.0"

class CtcTooling(ConanFile):
    """
    Conan CTC class

    This conan package contains prebuilt CTC binaries to wrap compiler calls, process test results and
    create html reports.
    """
    name = "ctc"
    license = "proprietary"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/ctc"
    description = "Commercial code coverage tooling binaries and required files."

    generators = "cmake", "virtualenv", "txt"
    settings = "os", "arch", "compiler", "build_type"

    options = {
        "safety": [True, False]
    }
    default_options = {
        "safety": False
    }

    _bin_dir: str = "_bin"
    _build_dir: str = "_build"

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def source(self):
        """Conan source method."""
        git = Git(self)
        clone_args = ['--depth', '1']
        git.clone(self.url, target='.', args=clone_args)

    def _configure_cmake(self):
        cmake = CMake(self)
        cmake.parallel = True
        cmake.verbose = True
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        """Conan build method."""
        cmake = self._configure_cmake()
        cmake.build()
        cmake.install()

    def _package_binaries(self):
        """Package build context binaries."""
        copy(self, "*", "ctc/bin", join(self.package_folder, "bin"), excludes=("*.1", "*.h", "*.a", "*.txt", "*.ini", "makefile"))
        copy(self, "ctc.ini", "ctc/", join(self.package_folder, "etc"))

        # HINT: don't be confused by the name, it's not a header file, but a configuration file for the host tool.
        copy(self, "ctc.h", "ctc/bin", join(self.package_folder, "etc"))

    def package(self):
        """Copy binaries to package folder."""

        copy(self, "*", self._bin_dir, self.package_folder)
        copy(self, "deployment-ruleset-ctc.yaml", "integration/", join(self.package_folder, "integration"))

        if self.settings.os == "Linux" and self.settings.arch == "x86_64":
            self._package_binaries()

    def package_info(self):
        """Execute during `conan install` - preparing environment."""

        # build context
        if self.settings.os == "Linux" and self.settings.arch == "x86_64":
            self.env_info.PATH.append(join(self.package_folder, "bin"))
            self.env_info.CTCHOME = join(self.package_folder, "etc")

        # CMake module integration
        self.cpp_info.libs.append("libctchota")
