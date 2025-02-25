from conans import ConanFile, CMake, tools
import os

class VrtebConan(ConanFile):
    name = "vrteb_qnx8"
    version = "8.1.3"
    description = "vrteb based on vrteb/8.1.3@vrte-ci/stable"
    settings = "os"
    build_policy = "missing"
    exports_sources = "*"

    def source(self):
        self.run("cp -a /home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev/autosar_adaptive/vrte_tool_r2408_qnx8/vrteb/* .")
        pass

    def package(self):
        self.copy(
            "*", keep_path=True, symlinks=True,
            src=self.source_folder,
            dst=self.package_folder
            )

        if self.settings.os in ["Linux"]:
            # Based on init_tools.sh
            self.run(f"chmod +x {os.path.join(self.package_folder, 'bin')}/*.sh")

    def package_info(self):
        self.env_info.PATH.append(os.path.join(self.package_folder, "bin"))
        self.env_info.VRTEB_CMAKE_MODULE_PATH = os.path.join(self.package_folder, "bin", "modules")


#conan command
#conan create . bsw/dev
#conan create . bsw/dev -pr linux_aarch64_gcc11_debug
#conan create . bsw/dev -pr ./profiles/qnx_safety_armv83_qcc12_debug
#conan upload vrteb_qnx8/8.1.3@bsw/dev -r pj_j6e_conan_dev_local --all
