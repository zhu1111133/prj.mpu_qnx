from conans import ConanFile, CMake, tools
import os

class bsw_sdk_hbmdecrypt(ConanFile):
    name = "bsw_sdk_hbmdecrypt_qnx"
    #version = "1.0.0"
    settings = "os", "compiler", "arch"
    generators = "cmake"

    def package(self):
        # copy lib files
        libfs_x86_folder = os.path.join(self.source_folder, "bsw_x86")
        libfs_folser =  os.path.join(self.source_folder, "bsw_arm64")
        if self.settings.arch == "x86_64":
            self.copy("*", dst=".", src=libfs_x86_folder)
        if self.settings.arch == "armv8.3":
            self.copy("*", dst=".", src=libfs_folser)
        
        # copy bin files
        #self.copy("*", dst="bin", src="bin")
        
        # copy include files
        #self.copy("*", dst="include", src="include")
        
        # # copy share files
        # self.copy("*", dst="share", src="share")

        # copy etc files
        #self.copy("*", dst="etc", src="etc")

        # copy conanfile.py files
        #self.copy("conanfile.py", dst="", src="")

     #  conan export-pkg . bsw_sdk_hbmdecrypt_qnx/1.0.0@bsw/dev    --source-folder=/home/zme2szh/hr_conan/conan_bsw_hbmdecrypt_qnx/     --force --profile=profiles/bsw_sdk_profile_qnx
     #  conan upload  bsw_sdk_hbmdecrypt_qnx/1.0.0@bsw/dev --all --force  -r pj_j6e_conan_dev_local  
