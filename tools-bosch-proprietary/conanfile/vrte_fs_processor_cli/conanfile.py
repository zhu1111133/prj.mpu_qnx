from conans import ConanFile, CMake, tools
import os

class VrteFsProcessorCliConan(ConanFile):
    name = "vrte_fs_processor_cli"
    version = "8.0.3"
    description = "vrte_fs_processor_cli based on vrte_fs_processor_cli/8.0.3@vrte-ci/stable"
    settings = "os"
    build_policy = "missing"
    exports_sources = "*"

    def source(self):
        self.run("cp -a /home/alf1sgh/conan_temp/vrte_fs_processor_cli/* .")
        pass

    def package(self):
        self.copy(
            "*", keep_path=True, symlinks=True,
            src=self.source_folder,
            dst=self.package_folder
            )

    def package_info(self):
        self.cpp_info.builddirs.append("lib/cmake")
        self.env_info.VRTEB_FS_PROCESSOR_CLI_HOME = self.package_folder
        self.env_info.TB_VRTE_FS_PROCESSOR_CLI_HOME = self.package_folder


#conan command
#conan create . bsw/dev
#conan create . bsw/dev -pr linux_aarch64_gcc11_debug
#conan create . bsw/dev -pr linux_aarch64_gcc11_relwithdebinfo
#conan upload vrte_fs_processor_cli/8.0.3@bsw/dev -r j6e-dev --all
