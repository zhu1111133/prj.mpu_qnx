from conanfile_base import AraPerConanBase


class AraPerConanSCT(AraPerConanBase):

    # update metadata from base class
    # name = "per-lib.comptest"  # remove this comment when pipeline uses `conan inspect` instead of `grep`
    name = f"{AraPerConanBase.package_name}.comptest"
    description = f"Component tests package for {AraPerConanBase.package_name}"

    # build and install ara::per and all BTs
    def build(self) -> None:
        cmake = self.configure_cmake(definitions={
            "ARA_PER_CREATE_TEST_TARGETS_MATCHING": "^(ara-per-test-sct-)",
        })
        cmake.build()
        cmake.install()
