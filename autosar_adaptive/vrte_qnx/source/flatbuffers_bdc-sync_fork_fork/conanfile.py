from conans import ConanFile, CMake


class FlatBuffersLib(ConanFile):

    # metadata
    name = "flatbuffers-lib"
    description = "Memory Efficient Serialization Library"
    license = "Apache-2.0"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-EcuConfiguration/_git/flatbuffers"
    author = "Wouter van Oortmerssen"
    homepage = "http://google.github.io/flatbuffers/"
    revision = "auto"

    # header only, so no platform information required
    settings = None

    # tell Conan to inherit from VRTE base class
    # provides variables: self._bin_dir, self._build_dir
    python_requires = "vrte-conan-base/2.0.0@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    # Conan options (we don't really use this because it has to be passed via `conan install`)
    options = {}
    default_options = {}

    # make sure this file is exported in the package
    exports = ["flatbuffers/LICENSE.txt"]

    def build_requirements(self):
        """Configure build requirements"""
        self.build_requires(
            "googletest-vrte/1.12.8@vrte-ci-prj10/stable", force_host_context=True
        )
        self.build_requires("ctc/1.0.4@vrte-ci-prj10/stable", force_host_context=True)

    def build(self):
        """Configure and build sca_dummy target and install headers using CMake
        (library is header-only)"""
        cmake = CMake(self)
        cmake.verbose = False

        # if you want to change any CMake options, modify the preset in CMakePresets.json
        # alternatively, set the appropriate CMake environment variables

        # configure, build, and install
        self.run(
            f"cmake --preset conan-ci -S . -B {self._build_dir} {cmake.command_line}"
        )
        cmake.build(build_dir=self._build_dir)
        cmake.install(build_dir=self._build_dir)

    def package(self):
        """Copy Flatbuffers' artifacts to package folder"""
        self.copy(pattern="LICENSE.txt", dst="licenses")
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )
        super().package()

    def export(self):
        """Export license information"""
        self.copy("spdx/flatbuffers.spdx.yaml")
