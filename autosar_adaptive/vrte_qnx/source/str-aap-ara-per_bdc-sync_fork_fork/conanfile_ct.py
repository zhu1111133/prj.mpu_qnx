from conans import CMake

from conanfile_base import AraPerConanBase


class AraPerConanSCT(AraPerConanBase):

    # update metadata from base class
    name = f"{AraPerConanBase.package_name}.comptest"
    description = f"Component tests package for {AraPerConanBase.package_name}"

    # build and install ara::per and all BTs
    def build(self) -> None:
        # set up CMake object
        cmake = CMake(self)
        cmake.verbose = False
        cmake.definitions.update({
            "ARA_VERSION": self.options.ARA_VERSION,
            "ARA_PER_CREATE_TEST_TARGETS_MATCHING": "^(ara-per-test-ct-.*)$"
        })

        # configure, build, and install
        self.run(f"cmake --preset conan-ci -S . -B {self._build_dir} {cmake.command_line}")
        cmake.build(build_dir=self._build_dir)
        cmake.install(build_dir=self._build_dir)
