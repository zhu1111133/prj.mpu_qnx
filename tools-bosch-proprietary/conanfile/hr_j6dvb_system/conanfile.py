from conans import ConanFile, CMake, tools


class OpencvConan(ConanFile):
    name = "hr_j6dvb_system"
    #version = "3.0.0"
    settings = "os", "compiler", "arch"
    generators = "cmake"

    def package(self):
        # copy lib files
        self.copy("*", dst="lib", src="lib",symlinks=True)
        
        # copy bin files
        self.copy("*", dst="bin", src="bin",symlinks=True)
        
        # copy include files
        self.copy("*", dst="include", src="include",symlinks=True)
        
        # # copy share files
        # self.copy("*", dst="share", src="share")

        # copy etc files
        self.copy("*", dst="etc", src="etc",symlinks=True)

        # copy conanfile.py files
        self.copy("conanfile.py", dst="", src="")
