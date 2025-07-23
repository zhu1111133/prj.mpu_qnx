from conans import CMake
from pathlib import Path

from conanfile_base import AraPerConanBase


class AraPerConan(AraPerConanBase):

    # update metadata from base class
    name = f"{AraPerConanBase.package_name}"
    license = "scancode-proprietary-license"
    description = "Implementation of ara::per"

    # build and install ara::per and all tests
    def build(self) -> None:
        # set up CMake object
        cmake = CMake(self)
        cmake.verbose = False
        cmake.definitions.update({
            "ARA_VERSION": self.options.ARA_VERSION
        })

        # configure, build, and install
        self.run(f"cmake --preset conan-ci -S . -B {self._build_dir} {cmake.command_line}")
        cmake.build(build_dir=self._build_dir)
        cmake.install(build_dir=self._build_dir)

    # package library and studio artifacts
    def package(self) -> None:
        # copy library
        self.copy("*.h", src=self._bin_dir)                      # header files
        self.copy("*per.so.*.*", src=self._bin_dir)              # shared library (but not ctchota library)
        self.copy("*per.so*", src=self._bin_dir, symlinks=True)  # shared library symlinks
        self.copy("*.cmake", src=self._bin_dir)                  # cmake package info (config/version)

        # copy studio artifacts
        self.copy("dsls/*", src=Path(self._bin_dir, "studioartifacts"), dst="studioartifacts")  # DSL files

        # copy deployment rules
        self.copy(str(Path("integration") / f"deployment-ruleset-{self.name}.yaml"))

        # copy tests required by the release team for SYS.4 testing
        # temporary solution until they can use the binary test package
        bts_needed_for_sys4 = [
            "fs_functionality_QT",
            "kvs_functionality_QT",
            "BtWriteText",
            "BtResetKey",
        ]
        for bt in bts_needed_for_sys4:
            self.copy(str(Path("share") / "test" / "VRTE_BT" / bt / "*"), src=self._bin_dir)

    # provide extra information to consumers of our package
    def package_info(self) -> None:
        super().package_info()

        install_studio_dir = Path(self.package_folder, 'studioartifacts')

        dsls = install_studio_dir / 'dsls'
        self.user_info.dsls = [str(dsl) for dsl in dsls.glob('*.ecucfgdsl')]

        ftl_dir = install_studio_dir / 'ftls'
        self.user_info.ftl_dir = str(ftl_dir)
