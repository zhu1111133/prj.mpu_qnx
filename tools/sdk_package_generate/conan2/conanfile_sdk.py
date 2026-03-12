# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ==============================================================================

from conan import ConanFile
from conan.tools.files import copy
import os
import glob

class J6BSDKConanfile(ConanFile):
    name = "j6bsdk"
    version = "0.8.0.trim_1.2.0_conan2"
    user = "horizon"
    channel = "release"
    settings = "os", "compiler", "arch", "build_type"

    def package(self):
        sdk_root_path = "../../../chipcode/j6b_sdk/"

        # Exclude all header files from camsys (files are owned by HR Camera Stack Repo)
        camSysHeaderList = ([os.path.basename(p) for p in glob.glob(os.path.join(sdk_root_path, "hbre/camsys/**/*.h"), recursive=True) if os.path.isfile(p)])
        camSysHeaderList.append("stl_service.h")

        self.output.info(f"SDK root path: {sdk_root_path}")
        self.output.info(f"Include path: {os.path.join(sdk_root_path, 'install/usr/include/')}")
        copy(self, "*.h", 
             dst=os.path.join(self.package_folder, "install/usr/include"), 
             src=os.path.join(sdk_root_path, "install/usr/include"), 
             excludes=camSysHeaderList)
        # Only debug build available. Exclude libs for other build_types
        libs_path = os.path.join(sdk_root_path, "out/debug-qnx-64/")
        # if (self.settings.build_type == "Debug"):
        #     libs_path = os.path.join(sdk_root_path, "out/debug-qnx-64/")
        # elif (self.settings.build_type == "Release"):
        #     libs_path = os.path.join(sdk_root_path, "out/release-qnx-64/")
        # else:
        #     raise Exception("Unsupported build_type: {}".format(self.settings.build_type))
        copy(self, "*.so*", 
             dst=os.path.join(self.package_folder, "target/deploy/rootfs/lib"), 
             src=os.path.join(libs_path, "target/deploy/rootfs/lib"))
        copy(self, "*.so*", 
             dst=os.path.join(self.package_folder, "basesystem/lib"), 
             src=os.path.join(libs_path, "target/deploy/basesystem/lib"))
        copy(self, "conanfile_sdk.py", 
             dst=os.path.join(self.package_folder, "conan"), 
             src=os.getcwd())
        copy(self, "make_sdk_package.sh", 
             dst=os.path.join(self.package_folder, "conan"), 
             src=os.getcwd())
        #copy used profiles
        conan_package_dst_folder = os.path.join(self.package_folder, "conan/conan_profiles")
        copy(self, "*", 
             dst=conan_package_dst_folder, 
             src=os.path.join(os.getcwd(), "..", "conan_profiles"))
        conan_cache_profiles = os.path.expanduser(os.path.join(os.environ.get("CONAN_HOME"), "profiles"))
        copy(self, "gcc-8-linux-x86_64", 
             dst=conan_package_dst_folder, 
             src=conan_cache_profiles)
        copy(self, "neutrino_armv8_qcc122", 
             dst=conan_package_dst_folder, 
             src=conan_cache_profiles)

    def package_info(self):
        self.cpp_info.names["cmake_find_package"] = "j6b_sdk"
        self.cpp_info.set_property("cmake_target_name", "j6b_sdk::j6b_sdk")

        self.cpp_info.includedirs = [
            "install/usr/include",
            "install/usr/include/ffmpeg",
        ]

        self.cpp_info.libdirs = [
            "target/deploy/rootfs/lib",
            "basesystem/lib"
        ]

        # Syntax: "alog" -> "libalog.so"
        #self.cpp_info.libs = tools.collect_libs(self)
        self.cpp_info.libs = [
            "alog",
            "hbmem",
            "hbplayer",
            "cjson",
            "gdcbin",
            "hbipcfhal",
            "jsoncpp",
            "avformat",
            "avcodec",
            "avutil",
            "multimedia",
            "rpmsg",
            "vdsp",
            "gpio_client",
            "gpio_stl",
            "idu",
            "diaglib"
        ]

        self.cpp_info.sharedlinkflags = ["-Wl,-unresolved-symbols=ignore-in-shared-libs"]
