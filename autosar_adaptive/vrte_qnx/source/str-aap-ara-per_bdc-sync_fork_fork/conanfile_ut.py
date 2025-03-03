from conans import CMake

from conanfile_base import AraPerConanBase


class AraPerConanUT(AraPerConanBase):

    # update metadata from base class
    name = f"{AraPerConanBase.package_name}.unittest"
    description = f"Unit tests package for {AraPerConanBase.package_name}"

    # build and install ara::per and all UTs
    def build(self) -> None:
        # set up CMake object
        cmake = CMake(self)
        cmake.verbose = False
        cmake.definitions.update({
            "ARA_VERSION": self.options.ARA_VERSION,
            "ARA_PER_CREATE_TEST_TARGETS_MATCHING": "^(ara-per-test-ut-.*)$"
        })

        # configure, build, and install
        self.run(f"cmake --preset conan-ci -S . -B {self._build_dir} {cmake.command_line}")
        cmake.build(build_dir=self._build_dir)
        cmake.install(build_dir=self._build_dir)
