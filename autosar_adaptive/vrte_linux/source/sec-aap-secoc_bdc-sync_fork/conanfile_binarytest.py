from conans import ConanFile, CMake
import os
import conanfile_constants


class SecocLibConan(ConanFile):
    # name = conanfile_constants.SW_PACKAGE_NAME + ".binarytest"
    description = "Binary tests package for " + conanfile_constants.SW_PACKAGE_NAME
    revision = conanfile_constants.REVISION
    author = conanfile_constants.AUTHOR
    license = conanfile_constants.LICENSE
    url = conanfile_constants.URL

    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_constants.py"

    # Define same settings like sw package
    settings = conanfile_constants.SETTINGS

    # Add vrte base class to provide below used var self._bin_dir and self._build_dir
    python_requires = conanfile_constants.PYTHON_REQUIRES
    python_requires_extend = conanfile_constants.PYTHON_REQUIRES_EXTEND

    # Define same options like sw package
    options = conanfile_constants.OPTIONS
    default_options = conanfile_constants.DEFAULT_OPTIONS

    def requirements(self):
        self.requires("core-types/1.4.6@vrte-ci-prj4/stable")
        self.requires("crypto-udsshm/5.3.0-rc.1@vrte-ci-prj4/prerelease")
        self.requires("log-framework-if/4.0.9-rc.1@vrte-ci-prj4/prerelease")
        self.requires("flatcfg-lib/4.0.4@vrte-ci-prj4/stable")

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/stable", force_host_context=True
        )
        self.build_requires(
            "flatbuffers/4.0.3@vrte-ci-prj4/stable", force_host_context=True
        )
        self.build_requires(
            "log-ecucfg-adaptor/3.0.6@vrte-ci-prj4/stable", force_host_context=True
        )

    def _configure_cmake(self):
        cmake = CMake(self)
        # Set to False or comment out to disable verbose output
        cmake.verbose = (
            True  # setting verbose must be before call to configure() function
        )
        cmake.definitions.update({"VRTE_QT": "True"})
        cmake.definitions.update({"VRTE_UT": "False"})
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        # Hand over Conan options to CMake as variable
        cmake = self._configure_cmake()
        cmake.build()
        # To run the build for a specific cmake target set it like this
        # https://docs.conan.io/en/latest/reference/build_helpers/cmake.html#build
        # cmake.build(target="QT")
        # self.run('cmake --install ' + self._build_dir + ' --component QT')

    # Have to implement the package() function since the package() function in the base class excludes all tests by default
    def package(self):
        # cmake install shall be done in the package() function and not in the build() function
        cmake = self._configure_cmake()
        cmake.install()

        """ Package all binary test artifacts. """

        # Add test binaries to the package without any folder information assuming that all binaries have a unique name
        self.copy("**/*_QT", src=os.path.join(self._bin_dir), keep_path=False)
        # self.copy("*", src=self._bin_dir, excludes=('**/test/*', '**/tests/*', 'test/*'))

    # No custom package_info() implementation required as of now since the consumption of test binaries is unclear
    # def package_info(self):
