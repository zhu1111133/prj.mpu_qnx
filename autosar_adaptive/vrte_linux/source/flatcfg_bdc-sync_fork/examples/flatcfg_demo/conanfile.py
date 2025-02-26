from conans import ConanFile, CMake


class FlatcfgDemoConan(ConanFile):
    name = "flatcfg-demo"
    description = ""
    license = None
    url = ""

    settings = "os", "arch", "compiler"

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def build(self, definitions: dict = None):
        """ Execute build logic. """

        cmake = CMake(self)
        cmake.verbose = False

        cmake.configure(source_folder=".", build_folder=self._build_dir,
                        defs=definitions)

        cmake.build()
        cmake.install()

    def requirements(self):
        userprj4 = "vrte-ci-prj4"
        self.requires("core-types/[^1.0.0]@{}/stable".format(userprj4))
        self.requires("flatcfg-lib/[^2.0.0]@{}/stable".format(userprj4))

    def build_requirements(self):
        userprj4 = "vrte-ci-prj4"
        self.build_requires("flatbuffers/[^3.0.0]@{}/stable".format(userprj4))
        self.build_requires("googletest-vrte/1.12.3@{}/stable".format(userprj4),
                            force_host_context=True)
    options = {}
