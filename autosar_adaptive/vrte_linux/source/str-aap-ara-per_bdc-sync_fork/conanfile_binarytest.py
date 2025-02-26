from conanfile_base import AraPerConanBase


class AraPerConantBT(AraPerConanBase):

    # update metadata from base class
    # name = "per-lib.binarytest"  # remove this comment when pipeline uses `conan inspect` instead of `grep`
    name = f"{AraPerConanBase.package_name}.binarytest"
    description = f"Binary tests package for {AraPerConanBase.package_name}"

    # build and install ara::per and all BTs
    def build(self) -> None:
        cmake = self.configure_cmake(definitions={
            "ARA_PER_CREATE_TEST_TARGETS_MATCHING": "^(ara-per-test-bt-)",
        })
        cmake.build()
        cmake.install()
