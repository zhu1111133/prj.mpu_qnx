#!/usr/bin/env python
# -*- coding: utf-8 -*-

"""Conan recipe package for Google FlatBuffers
"""
import os
import shutil
from conans import ConanFile, CMake

class FlatBuffers(ConanFile):
    name = "flatbuffers"
    license = "Apache-2.0"
    url = "https://github.com/google/flatbuffers"
    homepage = "http://google.github.io/flatbuffers/"
    author = "Wouter van Oortmerssen"
    topics = ("conan", "flatbuffers", "serialization", "rpc", "json-parser")
    description = "Memory Efficient Serialization Library"

    # with the current cmake generator used we experience this issue:
    # https://github.com/conan-io/conan/issues/7719
    settings = None

    options = {"shared": [True, False], "fPIC": [True, False]}
    default_options = {"shared": False, "fPIC": True}
    generators = "cmake"
    exports = "flatbuffers/LICENSE.txt"
    exports_sources = [
        "flatbuffers/CMake/*",
        "flatbuffers/include/*",
        "flatbuffers/src/*",
        "flatbuffers/grpc/*",
        "flatbuffers/conan/CMakeLists.txt",
        "flatbuffers/CMakeLists.txt",
        "cmake/*",
        "CMakeLists.txt"
    ]
    build_requires = "cmake/3.20.2@vrte-ci/tools"

    # Add vrte base class to provide below used var self._bin_dir and self._build_dir
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    cmake_definitions = {
        "FLATBUFFERS_BUILD_FLATC": True,
        "FLATBUFFERS_BUILD_FLATLIB": False,
        "FLATBUFFERS_BUILD_SHAREDLIB": False,
        "FLATBUFFERS_BUILD_TESTS": False,
        "FLATBUFFERS_INSTALL_HEADERS": False,
    }

    # If the IS_LOCAL_BUILD environment variable is set, we enable tests.
    # This only currently works locally, because we have no host variant available. Once it is available
    # for use, we can remove this hacky stuff and enable tests as we do in other repositories. For now,
    # in order to build the tests, googletest needs to be installed on the local machine:
    # https://github.com/google/googletest/tree/main
    is_local_build = os.environ.get("IS_LOCAL_BUILD", "")
    if is_local_build.lower() not in ["", "0", "false", "no", "off"]:
        print("Local build, enabling tests")
        cmake_definitions["ARA_ENABLE_TESTS"] = True
        cmake_definitions["FLATBUFFERS_BUILD_FLATLIB"] = True

    def source(self):
        """Wrap the original CMake file to call conan_basic_setup
        """
        shutil.move(os.path.join("flatbuffers", "CMakeLists.txt"), os.path.join("flatbuffers", "CMakeListsOriginal.txt"))
        shutil.move(os.path.join("flatbuffers", "conan", "CMakeLists.txt"), os.path.join("flatbuffers", "CMakeLists.txt"))

    def configure_cmake(self):
        """Create CMake instance and execute configure step
        """
        cmake = CMake(self)
        cmake.definitions.update(self.cmake_definitions)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    # TODO: enable when host variant is available
    #def build_requirements(self):
        #self.build_requires(
        #    "googletest-vrte/1.12.2@vrte-ci/stable", force_host_context=True)

    def build(self):
        """Configure, build and install FlatBuffers using CMake.
        """

        # Copy conanbuildinfo.cmake to the build directory so it's available for the build command
        os.makedirs(self._build_dir, exist_ok=True)
        shutil.copy("conanbuildinfo.cmake", self._build_dir + "/conanbuildinfo.cmake")

        super().build(definitions=self.cmake_definitions, verbose=False)

    def package(self):
        """Copy Flatbuffers' artifacts to package folder
        """
        cmake = self.configure_cmake()
        cmake.install()

        self.copy(pattern="flathash*", dst="bin", src="bin")
        self.copy(pattern="flatc*", dst="bin", src="bin")

        self.copy(pattern="LICENSE.txt", dst="licenses", src="flatbuffers")
        self.copy(pattern="FindFlatBuffers.cmake", dst=os.path.join("lib", "cmake", "flatbuffers"),
                  src="CMake")
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration",
                  keep_path=False)

        # Copy SW binary stuff
        self.copy("*", src=self._bin_dir,
                  excludes=('**/test/*', '**/tests/*', 'test/*'))

    def package_id(self):
        del self.info.settings.compiler
        del self.info.settings.build_type

    def package_info(self):
        """Collect built libraries names and solve flatc path.
        """
        self.cpp_info.build_modules.append(os.path.join("lib", "cmake"))

        self.user_info.flatc = os.path.join(self.package_folder, "bin", "flatc")
        # self.env_info.PATH.append(self.package_folder)
        self.env_info.PATH.append(os.path.join(self.package_folder, "bin"))
