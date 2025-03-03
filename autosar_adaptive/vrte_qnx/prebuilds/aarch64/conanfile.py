from conans import ConanFile, CMake, tools
import os

class VrteSdk(ConanFile):
    name = "vrte-sdk-qnx8"
    version = "17.1.1"
    description = "Tempararory VRTE SDK for J6E Linux version, not formal release"
    settings = "os"
    build_policy = "missing"
    exports_sources = "*"
    generators = "cmake_find_package"

    def source(self):
        pass

    def configure(self):
        pass

    def build_requirements(self):
        pass

    def requirements(self):
        pass

    def build(self):
        pass

    def package(self):
        self.copy(
            "*", keep_path=True, symlinks=True,
            src=os.path.join(self.source_folder,"sdk"),
            dst="vrte"
            )

    def package_info(self):
        self.env_info.VRTE_SDK_PATH= self.package_folder
        self.cpp_info.includedirs = ["vrte/include", "vrte/include/dlt"]
        self.cpp_info.libdirs = ["vrte/lib"]
        self.cpp_info.libs = ["rb-dlt"]

#conan command
#conan create . bsw/dev -pr ./profiles/qnx_safety_armv83_qcc12_debug
#conan upload vrte-sdk-qnx8/17.1.1@bsw/dev -r pj_j6e_conan_dev_local  --all
