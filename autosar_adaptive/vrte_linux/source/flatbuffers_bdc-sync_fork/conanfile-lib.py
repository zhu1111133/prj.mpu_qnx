#!/usr/bin/env python
# -*- coding: utf-8 -*-

"""Conan recipe package for Google FlatBuffers
"""
import os
import shutil
from conans import ConanFile, CMake, tools


class FlatBuffersLib(ConanFile):
    name = "flatbuffers-lib"
    license = "Apache-2.0"
    url = "https://github.com/google/flatbuffers"
    homepage = "http://google.github.io/flatbuffers/"
    author = "Wouter van Oortmerssen"
    topics = ("conan", "flatbuffers", "serialization", "rpc", "json-parser")
    description = "Memory Efficient Serialization Library"
    settings = None
    options = None
    default_options = None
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

    def source(self):
        """Wrap the original CMake file to call conan_basic_setup
        """
        shutil.move(os.path.join("flatbuffers", "CMakeLists.txt"), os.path.join("flatbuffers", "CMakeListsOriginal.txt"))
        shutil.move(os.path.join("flatbuffers", "conan", "CMakeLists.txt"), os.path.join("flatbuffers", "CMakeLists.txt"))

    def configure_cmake(self):
        """Create CMake instance and execute configure step
        """
        cmake = CMake(self)
        cmake.definitions["FLATBUFFERS_BUILD_FLATC"] = False
        cmake.definitions["FLATBUFFERS_BUILD_FLATLIB"] = False
        cmake.definitions["FLATBUFFERS_BUILD_SHAREDLIB"] = False
        cmake.definitions["FLATBUFFERS_BUILD_TESTS"] = False
        cmake.definitions["FLATBUFFERS_INSTALL_HEADERS"] = True
        cmake.configure()
        return cmake

    def package(self):
        """Copy Flatbuffers' artifacts to package folder
        """
        cmake = self.configure_cmake()
        cmake.install()

        self.copy(pattern="LICENSE.txt", dst="licenses", src="flatbuffers")
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration",
                  keep_path=False)
