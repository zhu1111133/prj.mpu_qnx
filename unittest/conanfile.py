from conans import ConanFile, CMake
from conan.tools.cmake import CMakeToolchain, CMakeDeps


class SofaQuality(ConanFile):
    name = "sofa-quality"
    settings = "os", "compiler", "build_type", "arch"
    generators = "virtualenv", "CMakeToolchain", "CMakeDeps", "cmake_paths"
    keep_import = True
    # options = {
    #     "unittest": [True, False],
    #     "coverage": [True, False],
    #     }

    # default_options = {
    #     "unittest": False,
    #     "coverage": False,
    #     }

    def requirements(self):
        # if self.options.unittest == "True" or self.options.coverage == "True":
        #     self.requires("sofa_quality/0.0.1@sofa/testing")
        self.requires("sofa_quality/0.0.1@sofa/testing")

    def imports(self):
        imports_path = f"{self.build_folder}"
        self.copy("configs/*", root_package="sofa_quality", dst=f"{imports_path}", folder=True)
        self.copy("example/*", root_package="sofa_quality", dst=f"{imports_path}", folder=True)
        self.copy("README.md", root_package="sofa_quality", dst=f"{imports_path}", folder=True)
