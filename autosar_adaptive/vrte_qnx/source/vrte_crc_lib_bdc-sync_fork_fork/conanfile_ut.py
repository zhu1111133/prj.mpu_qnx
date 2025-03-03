# copyright 2023 Robert Bosch GmbH. All rights reserved.

from conanfile_base import CrcLibConanBase
from conans import CMake
import os


class VrteCrcLibUT(CrcLibConanBase):

    # update metadata from base class
    name = f"{CrcLibConanBase.package_name}.unittest"
    description = f"Unit tests package for {CrcLibConanBase.package_name}"

    def build(self):
        """ Conan build method. """
        cmake = CMake(self)
        cmake.verbose = False

        # configure, build, and install
        self.run(
            f"cmake --preset conan-ci-ut -S . -B {self._build_dir} {cmake.command_line}"
        )
        cmake.build(build_dir=self._build_dir)
        cmake.install(build_dir=self._build_dir)

    def package(self):
        """ Package all UT artifacts. """
        self.copy(os.path.join("_ut", "*"), src=".")
