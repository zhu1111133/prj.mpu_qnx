from conans import ConanFile, CMake, tools
class OpencvConan(ConanFile):
    name = "hr_j6dvb_system_qnx"
    #version = "2.0.2.test000"
    version = "3.0.4"
    settings = "os", "compiler", "arch"
    generators = "cmake"
    def package(self):
#        x86_source_folder = "/home/zme2szh/workspace/rb-platform-adcc-maindev/tools-bosch-proprietary/conanfile/hr_j6dvb_system_qnx_qnx/linux_sdk"
#        arm_source_folser =  "/home/zme2szh/workspace/rb-jetour-adcc-maindev_sdkj6_730/qnx_20241120/appsdk"
        self.output.info(f"Settings: {self.settings}")
        
        # 打印选项
        self.output.info(f"Options: {self.options}")
        
        # 打印构建工具和包路径
        self.output.info(f"Source folder: {self.source_folder}")
        self.output.info(f"Build folder: {self.build_folder}")
        self.output.info(f"Package folder: {self.package_folder}")
        self.output.info(f"Install folder: {self.install_folder}")
        # 打印环境变量
        self.copy("*", keep_path=True, symlinks=True,
        src=self.source_folder,
        dst=self.package_folder)       
#        if self.settings.os == "Linux":            
#            self.copy("*", keep_path=True, symlinks=True,
#            src=x86_source_folder,
#            dst=self.package_folder)
#        if self.settings.os == "Neutrino":
#            self.copy("*", keep_path=True, symlinks=True,
#            src=arm_source_folser,
#            dst=self.package_folder)
        
        # copy conanfile.py files
        self.copy("conanfile.py", dst="", src="")

#conan export-pkg . hr_j6dvb_system_qnx/3.0.4@bsw/dev    --source-folder="$conan_hr_sdk_path_qnx"     --force --profile=profiles/hr_j6_safety_armv83_qcc12_debug
#conan export-pkg . hr_j6dvb_system_qnx/3.0.4@bsw/dev    --source-folder="$conan_hr_sdk_path_linux"     --force --profile=profiles/bsw_profile_hr_20240730
#conan upload  hr_j6dvb_system_qnx/3.0.4@bsw/dev  --all --force   -r pj_j6e_conan_dev_local
#conan export-pkg . hr_j6dvb_system_qnx/3.0.4@bsw/dev --source-folder="/home/zme2szh/workspace/rb-platform-adcc-maindev/tools-bosch-proprietary/conanfile/hr_j6dvb_system_qnx_qnx/linux_sdk" --profile=profiles/bsw_profile_hr_20240730 --force
#conan export-pkg . hr_j6dvb_system_qnx/3.0.4@bsw/dev --source-folder="/home/zme2szh/hr_conan/Appsdk_boschbuild_20250121/appsdk" --profile=profiles/hr_j6_safety_armv83_qcc12_debug --force

