from conans import ConanFile, CMake, tools
import os

class bsw_sdk(ConanFile):
    name = "bsw_sdk_qnx"
    #version = "release_0.2"
    settings = "os", "compiler", "arch"
    generators = "cmake"

    def package(self):
        # copy lib files
        libfs_x86_folder = os.path.join(self.source_folder, "bsw_x86")
        libfs_folser =  os.path.join(self.source_folder, "bsw_arm64")
        if self.settings.arch == "x86_64":
            self.copy("*", dst="bsw_x86", src=libfs_x86_folder)
        if self.settings.arch == "armv8.3":
            self.copy("*", dst="bsw_arm64", src=libfs_folser)
        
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
    def package_info(self):
        if self.settings.arch == "armv8.3":
            self.cpp_info.components["inc"].includedirs = ["bsw_arm64/include/inc_include/"]
            self.cpp_info.components["inc"].libdirs = ["bsw_arm64/lib/"]
            self.cpp_info.components["fileStorage"].includedirs = ["bsw_arm64/include/fs_include/"]
            self.cpp_info.components["fileStorage"].libdirs = ["bsw_arm64/lib/"]
            self.cpp_info.components["rtsp"].includedirs = ["bsw_arm64/include/rtsp_include/"]
            self.cpp_info.components["rtsp"].libdirs = ["bsw_arm64/lib/"]

        if self.settings.arch == "x86_64":
            self.cpp_info.components["inc"].includedirs = ["bsw_x86/include/inc_include/"]
            self.cpp_info.components["inc"].libdirs = ["bsw_x86/lib/"]
            self.cpp_info.components["fileStorage"].includedirs = ["bsw_x86/include/fs_include/"]
            self.cpp_info.components["fileStorage"].libdirs = ["bsw_x86/lib/"]
        self.cpp_info.components["inc"].libs = ["inc"]
        self.cpp_info.components["fileStorage"].libs = ["fileStorage"]
        self.cpp_info.components["rtsp"].libs = ["rtsp"]


