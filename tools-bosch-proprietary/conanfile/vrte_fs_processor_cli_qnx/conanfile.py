from conans import ConanFile, CMake, tools
import os

class VrteFsProcessorCliConan(ConanFile):
    name = "vrte_fs_processor_cli_qnx8"
    version = "10.18.5"
    description = "vrte_fs_processor_cli based on vrte_fs_processor_cli/8.0.3@vrte-ci/stable"
    settings = "os"
    build_policy = "missing"
    exports_sources = "*"

    def source(self):
        self.run("cp -a /home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev/autosar_adaptive/vrte_tool_r2408_qnx8/vrte_fs_processor_cli/* .")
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
#conan create . bsw/dev -pr ./profiles/qnx_safety_armv83_qcc12_debug
#conan upload vrte_fs_processor_cli_qnx8/10.18.5@bsw/dev -r pj_j6e_conan_dev_local --all
