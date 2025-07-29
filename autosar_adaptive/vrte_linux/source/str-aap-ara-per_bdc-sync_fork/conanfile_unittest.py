from conanfile_base import AraPerConanBase


class AraPerConanUT(AraPerConanBase):

    # update metadata from base class
    # name = "per-lib.unittest"  # remove this comment when pipeline uses `conan inspect` instead of `grep`
    name = f"{AraPerConanBase.package_name}.unittest"
    description = f"Unit tests package for {AraPerConanBase.package_name}"

    # build and install ara::per and all UTs
    def build(self) -> None:
        cmake = self.configure_cmake(definitions={
            "ARA_PER_CREATE_TEST_TARGETS_MATCHING": "^(ara-per-test-ut-)",
        })
        cmake.build()
        cmake.install()
