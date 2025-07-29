import re

from pathlib import Path
from conanfile_base import AraPerConanBase


class AraPerConan(AraPerConanBase):

    # update metadata from base class
    # name = "per-lib"  # remove this comment when pipeline uses `conan inspect` instead of `grep`
    name = f"{AraPerConanBase.package_name}"
    description = "Implementation of ara::per"

    # build and install ara::per and all tests
    def build(self) -> None:
        cmake = self.configure_cmake(definitions={
            # keep this here so that we don't need to remember the option name when we want to set/change it
            # target pattern: ara-per-test-{kind}-{name} (kind in [bt|sct|ut) e.g. ara-per-test-bt-fs_functionality_QT
            "ARA_PER_CREATE_TEST_TARGETS_MATCHING": "^(ara-per-test-.*)$",
        })
        cmake.build()
        cmake.install()

    # package library and studio artifacts
    def package(self) -> None:
        # copy library
        self.copy("*.h", src=self._bin_dir)                      # header files
        self.copy("*per.so.*.*", src=self._bin_dir)              # shared library (but not ctchota library)
        self.copy("*per.so*", src=self._bin_dir, symlinks=True)  # shared library symlinks
        self.copy("*.cmake", src=self._bin_dir)                  # cmake package info (config/version)

        # copy studio artifacts
        self.copy("*.ecucfgdsl", src=self._bin_dir)  # DSL files
        self.copy("*.ftl", src=self._bin_dir)        # FTL files

        # copy deployment rules
        self.copy(str(Path("integration") / f"deployment-ruleset-{self.name}.yaml"))

        # copy tests required by the release team for SYS.4 testing
        # temporary solution until they can use the binary test package
        # self.copy(str(Path("share") / "test" / "VRTE_BT" / "fs_functionality_QT" / "*"), src=self._bin_dir)
        # self.copy(str(Path("share") / "test" / "VRTE_BT" / "kvs_functionality_QT" / "*"), src=self._bin_dir)
        # self.copy(str(Path("share") / "test" / "VRTE_BT" / "BtWriteText" / "*"), src=self._bin_dir)
        # self.copy(str(Path("share") / "test" / "VRTE_BT" / "BtResetKey" / "*"), src=self._bin_dir)

    # provide extra information to consumers of our package
    def package_info(self) -> None:
        # find our CMake config file
        config_files = list(Path(self.package_folder).glob("**/*-config.cmake"))
        if not config_files:
            raise FileNotFoundError("Could not find CMake config file in Conan package")
        elif len(config_files) > 1:
            raise FileExistsError("Found more than one CMake config file in Conan package")

        # parse config file for CMake variables
        with open(config_files[0], "r") as f:
            config = f.read()

            # get pattern to find variables in CMake file
            dsls_pattern = re.compile(r"""set_and_check\(.*DSLS_DIR\s+"\${PACKAGE_PREFIX_DIR}/(.*)"\)""")
            ftls_pattern = re.compile(r"""set_and_check\(.*FTLS_DIR\s+"\${PACKAGE_PREFIX_DIR}/(.*)"\)""")

            # search config file
            dsls_match = re.search(dsls_pattern, config)
            ftls_match = re.search(ftls_pattern, config)

            # save relative path directories
            dsls_dir = Path(self.package_folder) / dsls_match.group(1) if dsls_match else None
            ftls_dir = Path(self.package_folder) / ftls_match.group(1) if ftls_match else None

        # save dirs to user_info
        # don't assign None to user_info because it will be serialised to the string "None"
        if dsls_dir is not None and dsls_dir.is_dir():
            self.user_info.dsls_dir = dsls_dir
            self.user_info.dsls = [str(dsl) for dsl in dsls_dir.glob("*.ecucfgdsl")]
        if ftls_dir is not None and ftls_dir.is_dir():
            self.user_info.ftls_dir = ftls_dir
            self.user_info.ftls = [str(ftl) for ftl in ftls_dir.glob("*.ftl")]

        # check we didn't make a mistake
        assert hasattr(self.user_info, "dsls_dir")      # we provide DSLs
        assert not hasattr(self.user_info, "ftls_dir")  # we don't provide FTLs (yet)
