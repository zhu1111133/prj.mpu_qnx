from conans import ConanFile, CMake, tools
import os

class TestConan(ConanFile):
    name = "cross_compiler_aarch64_gcc12"
    version = "0.0.1"

    def package_info(self):

        package_path = os.path.join(
            self.package_folder, "arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu", "bin", "aarch64-none-linux-gnu")
 
        self.env_info.CONAN_CMAKE_FIND_ROOT_PATH = self.package_folder
        self.env_info.CHOST = "aarch64-none-linux-gnu"
        self.env_info.CC= package_path + "-gcc"
        self.env_info.CXX= package_path + "-g++"
        self.env_info.STRIP= package_path + "-strip"
        print("use cross_compiler_aarch64_gcc12")    

    def package(self):

        self.copy("*", dst="arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu", src="arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu", symlinks=True)