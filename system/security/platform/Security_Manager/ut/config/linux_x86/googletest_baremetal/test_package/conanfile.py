from os import path
import json
from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, CMake
from cached_property import cached_property


class GoogletestBaremetalQualification(ConanFile):
    description = "Qualification of GoogleTest Baremetal"
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False]}
    default_options = {"shared": False}
    generators = "CMakeToolchain", "CMakeDeps"

    @cached_property
    def target_name(self) -> str:
        settings_target = getattr(self, "settings_target", None)
        compiler = None
        compiler_version = None
        arch = None
        cpu = None
        if settings_target is not None:
            compiler = settings_target.get_safe("compiler")
            compiler_version = settings_target.get_safe("compiler.version")
            arch = settings_target.get_safe("arch")
            cpu = settings_target.get_safe("arch.cpu")
        else:
            compiler = self.settings.get_safe("compiler")
            compiler_version = self.settings.get_safe("compiler.version")
            arch = self.settings.get_safe("arch")
            cpu = self.settings.get_safe("arch.cpu")
        to_str_part = lambda my_str: f"_{my_str}" if my_str is not None else ""
        return f"{compiler}{to_str_part(compiler_version)}{to_str_part(arch)}{to_str_part(cpu)}"

    @cached_property
    def target_config(self) -> json:
        file_path = path.join(
            path.dirname(path.realpath(__file__)),
            "config",
            "profile",
            f"{self.target_name}.json",
        )
        if not path.exists(file_path):
            raise RuntimeError(f"Cannot find targetconfig file {file_path}")
        with open(file_path) as file:
            return json.load(file)

    @cached_property
    def target_linker_flags_path(self) -> str:
        if "linker_flags" in self.target_config["build"]:
            return path.join(
                path.dirname(path.realpath(__file__)),
                "cmake",
                "profiles",
                self.target_config["build"]["linker_flags"],
            )
        else:
            raise RuntimeError(
                f"Property linker_flags is not set in config for target {self.target_name}"
            )

    @cached_property
    def target_build_dir_path(self) -> str:
        if "build_dir_name" in self.target_config["build"]:
            return path.join(
                path.dirname(path.realpath(__file__)),
                "build",
                self.target_config["build"]["build_dir_name"],
            )
        else:
            raise RuntimeError(
                f"Property build_dir_name is not set in config for target {self.target_name}"
            )

    def generate(self) -> None:
        self.conf.append(
            "tools.cmake.cmaketoolchain:user_toolchain", [self.target_linker_flags_path]
        )
        if self.target_name == "msvc_190_x86_64":
            self.conf.define("tools.cmake.cmaketoolchain:generator", "NMake Makefiles")
        toolchain = CMakeToolchain(self)
        toolchain.generate()
        cmake_deps = CMakeDeps(self)
        cmake_deps.generate()

    def build(self) -> None:
        print(self.target_name)
        self.conf.define("tools.build:jobs", 1)
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def layout(self):
        build_folder_path = self.target_build_dir_path
        conan_files_folder_path = path.join(build_folder_path, "ConanFiles")
        self.folders.source = path.dirname(path.realpath(__file__))
        self.folders.build = build_folder_path
        self.folders.imports = conan_files_folder_path
        self.folders.install = conan_files_folder_path
        self.folders.package = conan_files_folder_path
        self.folders.generators = conan_files_folder_path

    def test(self) -> None:
        tests_folder = path.join(self.source_folder, "test")
        self.run(f"python {tests_folder}\\gtest_main_tests.py -p {self.target_name}")
        self.run(
            f"python {tests_folder}\\gtest_also_run_disabled_tests.py -p {self.target_name}"
        )
        self.run(f"python {tests_folder}\\gtest_brief_tests.py -p {self.target_name}")
        self.run(
            f"python {tests_folder}\\gtest_death_test_style_tests.py -p {self.target_name}"
        )
        self.run(f"python {tests_folder}\\gtest_filter_tests.py -p {self.target_name}")
        self.run(f"python {tests_folder}\\gtest_output_tests.py -p {self.target_name}")
        self.run(f"python {tests_folder}\\gtest_repeat_tests.py -p {self.target_name}")
        self.run(f"python {tests_folder}\\gtest_shuffle_tests.py -p {self.target_name}")
