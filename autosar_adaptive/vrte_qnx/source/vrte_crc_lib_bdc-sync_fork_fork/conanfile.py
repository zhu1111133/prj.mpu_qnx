import os
from conanfile_base import CrcLibConanBase
from conans import CMake


class VrteCrcLibConan(CrcLibConanBase):
    name = f"{CrcLibConanBase.package_name}"
    description = "Implementation of CRC functionality"
    license = "scancode-proprietary-license"

    def build(self):
        """ Conan build method. """
        cmake = CMake(self)
        cmake.verbose = False

        # if you want to change any CMake options, modify the preset in CMakePresets.json
        # alternatively, set the appropriate CMake environment variables

        # configure, build, install
        self.run(
            f"cmake --preset conan-ci -S . -B {self._build_dir} {cmake.command_line}"
        )
        cmake.build(build_dir=self._build_dir)
        cmake.install(build_dir=self._build_dir)

    def package(self):
        """ Package all artifacts. """
        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir,
                  excludes=('**/test/*', '**/tests/*', 'test/*'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

        # copy over symlinks
        # has to be done after copying other files or error about dead symlinks
        self.copy("**/libvrte_crc_lib.so*", src=self._bin_dir, symlinks=True)

        # Copy test binaries for SYS.4
        # temporary solution until Binary test package is enabled
        self.copy(os.path.join("share", "test", "*"), src=self._bin_dir)

        # copy over symlinks (has to be after copying other files)
        self.copy("**/libvrte_crc_lib.so*", src=self._bin_dir, symlinks=True)  # shared library symlinks
