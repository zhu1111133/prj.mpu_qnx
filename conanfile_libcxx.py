from conan import ConanFile
from conan.tools.files import get, copy
import os

class LibcxxBoschConan(ConanFile):
    name = "libcxx-bosch"
    version = "1.0-pre4"
    license = "Custom"
    url = "https://artifactory-02.boschdevcloud.com/artifactory/rbadas-shared-generic-dev-local/qnx/libcxx-v1.0-pre4-qnx8-aarch64.tar.gz"
    description = "libc++ for QNX 8 on aarch64"
    settings = "os", "arch", "compiler", "build_type"
    exports_sources = "lib, include"

    def source(self):
        # Print the source folder path
        print(f"Source folder: {self.source_folder}")
        # Download the archive
        get(self, url=self.url, destination=self.source_folder, strip_root=True)

    def package(self):
        # Print the package folder path
        print(f"Package folder: {self.package_folder}")
        # Print the source folder path
        print(f"Source folder: {self.source_folder}")
        # Copy all files to the package folder
        copy(self, "*", src=self.source_folder, dst=os.path.join(self.package_folder, "libcxx"))

    def package_info(self):
        # Provide information about the package
        self.cpp_info.libdirs = [os.path.join(self.package_folder, "libcxx", "lib")]
        self.cpp_info.includedirs = [os.path.join(self.package_folder, "libcxx", "include")]