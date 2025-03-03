from conans import ConanFile, CMake, tools
import os
class PJW3_BSW_drive_qnx(ConanFile):
    name = "nv-drive-qnx"
    version = "6.0.4"
    license = "-"
    url = ""
    description = ""
    settings = "os", "compiler", "build_type", "arch"
    generators = "cmake_find_package", "virtualenv", "json", "virtualrunenv"
    build_policy = "missing"
    exports_sources = "*"
    drive_base = "drive-qnx"
    #package_folder = "drive-qnx"
    
    def source(self):
        self.output.info("Pack package data ...")
        git = tools.Git(folder="drive-qnx")
        git.clone("ssh://git@sourcecode01.de.bosch.com:7999/pjw3/w3-up1-bsw-drive-qnx.git","dos604")
        #self.run("git clone https://github.com/conan-io/hello.git")
        pass

    def configure(self):
        pass
    #    self.options["aos_build_tools"].middleware_target = "carma_0_22"
    #    self.options["aos_build_tools"].enable_tape = True
    #    self.options["aos_build_tools"].enable_ros = True

    def build_requirements(self):
        pass

    def requirements(self):
        pass

    def build(self):
        pass
        #cmake = CMake(self)
        #cmake.package()
        #cmake.configure()
        #cmake.build()
        #cmake.install()

    def package(self):
        self.output.info("Pack package data ...")
        self.copy(
            "*", keep_path=True, symlinks=True,
            src=self.source_folder,
            dst=self.package_folder,
            excludes="*.img"
            )

    def package_info(self):
        arch_path = None
        self.cpp_info.includedirs = [os.path.join(self.drive_base,"include")]
        self.cpp_info.libdirs = [os.path.join(self.drive_base,"lib-target")]
        if self.settings.arch == "armv8.3":
            arch_path = "aarch64le"
        #self.env_info.path.append(os.path.join(self.package_folder, "bin"))

#conan command
#conan create . aos/dev
#conan upload nv-drive-qnx/6.0.4-0aa564c@aos/dev -r w3-dev --all
