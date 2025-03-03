from conans import ConanFile, CMake, tools
import os
import subprocess

class QnxSdp(ConanFile):
    name = "hr-qnx-sdp"
    version = "8.0.0.4"
    license = "QNX Proprietary"
    #url = "/home/zme2szh/workspace/rb-platform-adcc-horizonrobotics-j6-1031-qnx-v0.1.0-origin/qnx-sdp"
    description = "QNX 8.0.0 SDP Package "
    settings = "os"
    build_policy = "missing"
    exports_sources = "*"

    def source(self):
        #self.run("cp -a /home/zme2szh/workspace/rb-platform-adcc-j6-1115-qnx-v0.2.0-maindev/chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800  .")
        git_url = "ssh://rbcm-gerrit.de.bosch.com:29418/components/platform-adcc/qnx-sdp"
        git_branch = "rb-platform-adcc-horizonrobotics-v8.0.1-20240928-maindev"
        # Clone the repository using subprocess
        subprocess.run(["git", "clone", "-b", git_branch, git_url], check=True)

    def configure(self):
        pass

    def build_requirements(self):
        pass

    def requirements(self):
        pass

    def build(self):
        pass

    def package(self):
        target_path=os.path.join(self.build_folder,"qnx-sdp")
        print(target_path)
        self.output.info(f"Settings: {self.settings}")
        
        # 打印选项
        self.output.info(f"Options: {self.options}")
        
        # 打印构建工具和包路径
        self.output.info(f"Source folder: {self.source_folder}")
        self.output.info(f"Build folder: {self.build_folder}")
        self.output.info(f"Package folder: {self.package_folder}")
        self.output.info(f"Install folder: {self.install_folder}")

        # 打印环境变量
        self.copy(
            "*", keep_path=True, symlinks=True,
            src=target_path,
            dst=self.package_folder
            )
        print(self.package_folder)

    def package_info(self):
        host_bin_dir = os.path.join("host", "linux", "x86_64", "usr", "bin")
        self.cpp_info.bindirs = [host_bin_dir]
        self.env_info.PATH.append(os.path.join(self.package_folder, host_bin_dir))
        self.env_info.QNX_BASE = self.package_folder
        self.env_info.QNX_HOST = os.path.join(self.package_folder, "host", "linux", "x86_64")
        self.env_info.QNX_TARGET = os.path.join(self.package_folder, "target", "qnx")
    def package_id(self):
        self.info.requires.minor_mode()

# conan command
# cd /home/zme2szh/workspace/rb-platform-adcc-maindev/tools-bosch-proprietary/conanfile/qnx-sdp
#conan create . bsw/dev
#conan create . bsw/dev -pr profiles/hr_j6_safety_armv83_qcc12_debug
#conan create . bsw/dev -pr profiles/hr_j6_safety_armv83_qcc12_build_debug
# conan create . bsw/dev -pr profiles/hr_j6_safety_armv83_qcc12_debug_release
# conan create . bsw/dev -pr profiles/hr_j6_safety_armv83_qcc12_debug_relwithdebinfo
#conan upload hr-qnx-sdp/8.0.0.4@bsw/dev -r pj_j6e_conan_dev_local --all
