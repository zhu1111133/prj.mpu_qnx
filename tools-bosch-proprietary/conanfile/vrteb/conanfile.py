from conans import ConanFile, CMake, tools
import os

class VrtebConan(ConanFile):
    name = "vrteb"
    version = "3.3.0"
    description = "vrteb based on vrteb/3.3.0@vrte-ci/stable"
    settings = "os"
    build_policy = "missing"
    exports_sources = "*"

    def source(self):
        self.run("cp -a /home/alf1sgh/conan_temp/vrteb/* .")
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
#conan create . bsw/dev -pr linux_aarch64_gcc11_relwithdebinfo
#conan upload vrteb/3.3.0@bsw/dev -r j6e-dev --all
