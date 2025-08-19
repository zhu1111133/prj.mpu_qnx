from conanfile_base import FlatcfgConanBase
from conans import CMake

class FlatcfgConan(FlatcfgConanBase):
    name = f"{FlatcfgConanBase.package_name}"
    description = "Implementation of flatcfg"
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

        # copy over symlinks (has to be after copying other files)
        # has to be done after copying other files or error about dead symlinks
        self.copy("**/libflatcfg.so*", src=self._bin_dir, symlinks=True)

        # copy over external mocks
        self.copy("*.h", src="tests/include/tests/external_mocks",
                  dst="share/include/mocks")
