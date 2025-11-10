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

from conans import tools
from conan import ConanFile
import os
import glob

latest_tag=tools.get_env("LATEST_GIT_TAG")
conan_script_path=tools.get_env("CONAN_SCRIPT_PATH")

class J6ESDKConanfile(ConanFile):
    name = "J6BSDK"
    version = "j6b_2B_b1_HW_1.0.0" # latest_tag # if needed or no tag available, this can be set also manually
    settings = "os", "compiler", "arch", "build_type"

    def package(self):
        sdk_root_path = os.path.join(conan_script_path, "../..")

        camSysHeaderList = "stl_service.h"

        self.copy("*.h", dst="install/usr/include", src=os.path.join(sdk_root_path, "install/usr/include"), excludes=camSysHeaderList)
        self.copy("*.h", dst="install/usr/include", src=os.path.join(sdk_root_path, "hardware/osal/qnx"), excludes=camSysHeaderList)

        # Only debug build available. Exclude libs for other build_types
        if (self.settings.build_type == "Debug"):
            libs_path = os.path.join(sdk_root_path, "out/debug-qnx-64/")
        elif (self.settings.build_type == "Release"):
            libs_path = os.path.join(sdk_root_path, "out/release-qnx-64/")
        else:
            raise Exception("Unsupported build_type: {}".format(self.settings.build_type))
        self.copy("*.so*", dst="target/deploy/rootfs/lib", src=os.path.join(libs_path, "target/deploy/rootfs/lib/"))
        self.copy("*.so*", dst="basesystem/lib", src=os.path.join(libs_path, "target/deploy/basesystem/lib/"))
        self.copy("conanfile_sdk.py", dst="conan", src=".")
        self.copy("make_sdk_package.sh", dst="conan", src=".")
        self.copy("*", dst="conan/conan_profiles", src="conan_profiles")

    def package_info(self):
        self.cpp_info.names["cmake_find_package"] = "j6b_sdk"
        self.cpp_info.set_property("cmake_target_name", "j6b_sdk::j6b_sdk")

        self.cpp_info.includedirs = [
            "install/usr/include",
        ]

        self.cpp_info.libdirs = [
            "target/deploy/rootfs/lib",
            "basesystem/lib"
        ]

        # Syntax: "alog" -> "libalog.so"
        #self.cpp_info.libs = tools.collect_libs(self)
        self.cpp_info.libs = [
            "alog",
            "camera",
            "hbmem",
            "hbplayer",
            "vio",
            "vpf",
            "cjson",
            "gdcbin",
            "hbipcfhal",
            "jsoncpp"
        ]

        self.cpp_info.sharedlinkflags = ["-Wl,-unresolved-symbols=ignore-in-shared-libs"]
