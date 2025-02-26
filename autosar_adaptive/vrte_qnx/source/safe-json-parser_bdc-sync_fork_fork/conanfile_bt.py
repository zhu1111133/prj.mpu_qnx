# copyright 2023 Robert Bosch GmbH. All rights reserved.

from conanfile_base import SafeJsonParserConanBase
from conans import CMake
import os


class SafeJsonParserConanBT(SafeJsonParserConanBase):

    # update metadata from base class
    name = f"{SafeJsonParserConanBase.package_name}.bintest"
    description = f"Binary tests package for {SafeJsonParserConanBase.package_name}"

    def build(self):
        """ Conan build method. """
        cmake = CMake(self)
        cmake.verbose = False

        # configure, build, and install
        self.run(
            f"cmake --preset conan-ci-bt -S . -B {self._build_dir} {cmake.command_line}"
        )
        cmake.build(build_dir=self._build_dir)
        cmake.install(build_dir=self._build_dir)

    def package(self):
        """ Package all BT artifacts. """
        self.copy(os.path.join("_bt", "*"), src=".")
