from conans import ConanFile, CMake, tools


class OpencvConan(ConanFile):
    name = "hr_j6dvb_system"
    version = "2024.07.30.bsw_release_0.1"
    settings = "os", "compiler", "arch"
    generators = "cmake"

    def package(self):
        # copy lib files
        self.copy("*", dst="lib", src="lib")
        
        # copy bin files
        self.copy("*", dst="bin", src="bin")
        
        # copy include files
        self.copy("*", dst="include", src="include")
        
        # # copy share files
        # self.copy("*", dst="share", src="share")

        # copy etc files
        self.copy("*", dst="etc", src="etc")

        # copy conanfile.py files
        self.copy("conanfile.py", dst="", src="")
