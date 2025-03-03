from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake
import os


class GoogletestBaremetal(ConanFile):
    name = "googletest_baremetal"
    user = "swq"
    version = "1.11.0"
    license = "https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse#license"
    url = "https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse"
    description = "Modified version of GoogleTest(a C++ Unit Test-Framework) which is able to run tests on bare-metal targets"
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False]}
    default_options = {"shared": False}
    generators = "CMakeToolchain"
    exports_sources = "*"

    def _get_compiler_name(self):
        settings_target = getattr(self, "settings_target", None)
        if settings_target is not None:
            # Different profiles were used for build and host(target).
            # Get compiler name from host(target) settings, it's cross-compilation.
            return settings_target.compiler
        else:
            # Singe profile used, use build settings(they are same as host).
            return self.settings.get_safe("compiler")

    def _set_defines(self):
        # Injects set of defines for compiler.
        # Ignore inject for unknown platforms because someone may
        # build our project from sources using custom toolchain.
        compiler_name = self._get_compiler_name()
        defines_filename = ""
        if compiler_name == "cl6x":
            defines_filename = "cl6x.cmake"
        elif compiler_name == "gcc":
            defines_filename = "gcc.cmake"
        elif compiler_name == "msvc":
            self.conf.define(
                "tools.cmake.cmaketoolchain:generator", "NMake Makefiles"
            )  # Hack to force MSVC use NMake
            defines_filename = "msvc.cmake"
        elif compiler_name == "qnx":
            defines_filename = "qnx.cmake"
        elif compiler_name == "tdm":
            defines_filename = "tdm.cmake"
        elif compiler_name in [
            "armclang",
            "ghs_arm",
            "ghs_arm64",
            "ghs_ifx",
            "ghs_rel",
            "metaware_arc",
        ]:
            defines_filename = "baremetal.cmake"
        if defines_filename:
            self.conf.append(
                "tools.cmake.cmaketoolchain:user_toolchain",
                [
                    os.path.join(
                        self.source_folder, "cmake", "defines", defines_filename
                    )
                ],
            )
        else:
            self.output.warn(
                "WARNING: you didn't specified file with GTB defines. It's your responsibility to specify correct defines by args."
            )

    def generate(self):
        self._set_defines()
        toolchain = CMakeToolchain(self)
        toolchain.blocks.remove("generic_system")
        toolchain.blocks.remove("cmake_flags_init")
        toolchain.blocks.remove("find_paths")
        toolchain.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["gtest", "gtest_main", "gmock", "gmock_main"]
        self.cpp_info.builddirs = ["lib/cmake/GTest"]
