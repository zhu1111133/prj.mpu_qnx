from conans import ConanFile, CMake, tools
import os

class VrteSdk(ConanFile):
    name = "vrte-sdk"
    version = "0.0.1-experiment"
    description = "Tempararory VRTE SDK for J6E-ppj_fvg4 "
    settings = "os"
    build_policy = "missing"
    exports_sources = "*"

    def source(self):
        self.run("cp -a /home/alf1sgh/conan_temp/vrte-sdk/vrte .")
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
            src=self.source_folder,
            dst=self.package_folder
            )

    def package_info(self):
        self.env_info.VRTE_SDK_PATH= self.package_folder

#conan command
#conan create . bsw/dev
#conan create . bsw/dev -pr linux_aarch64_gcc11_debug
#conan create . bsw/dev -pr linux_aarch64_gcc11_relwithdebinfo
#conan upload vrte-sdk/0.0.1-experiment@bsw/dev -r j6e-dev --all
