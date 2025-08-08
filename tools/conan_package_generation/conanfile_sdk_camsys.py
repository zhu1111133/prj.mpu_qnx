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

class J6ESDKConanfile(ConanFile):
    name = "J6ESDK"
    version = "12.3.0_noCamSys4" # latest_tag # if needed or no tag available, this can be set also manually
    settings = "os", "compiler", "arch", "build_type"

    def package(self):
        sdk_root_path = "../../chipcode/j6e_sdk_qnx/"

        # Exclude all header files from camsys (files are owned by HR Camera Stack Repo)
        camSysHeaderList = ([os.path.basename(p) for p in glob.glob(os.path.join(sdk_root_path, "hbre/camsys/**/*.h"), recursive=True) if os.path.isfile(p)])

        if len(camSysHeaderList) == 0:
            print("Error: List of camera stack header files is empty")
            exit(1)

        camSysHeaderList.append("stl_service.h")

        # Exclude all so files from camsys (files are owned by HR Camera Stack Repo)
        camSysLibList = ([os.path.basename(p) for p in glob.glob(os.path.join(sdk_root_path, "hbre/camsys/**/*.so*"), recursive=True) if os.path.isfile(p)])

        if len(camSysLibList) == 0:
            print("Error: List of camera stack header files is empty")
            exit(1)
        
        prefix = "*"
        suffix = "*"
        camSysLibList = [ f'{prefix}{fileName}{suffix}' for fileName in camSysLibList ]

        self.copy("*.h", dst="install/usr/include", src=os.path.join(sdk_root_path, "install/usr/include/"), excludes=camSysHeaderList)
        self.copy("*.h", dst="install/usr/include", src=os.path.join(sdk_root_path, "hardware/osal/qnx/"), excludes=camSysHeaderList)

        # Only debug build available. Exclude libs for other build_types
        if (self.settings.build_type == "Debug"):
            libs_path = os.path.join(sdk_root_path, "out/debug-qnx-64/")
        elif (self.settings.build_type == "Release"):
            libs_path = os.path.join(sdk_root_path, "out/release-qnx-64/")
        else:
            raise Exception("Unsupported build_type: {}".format(self.settings.build_type))
        self.copy("*.so*", dst="target/deploy/rootfs/lib", src=os.path.join(libs_path, "target/deploy/rootfs/lib/"), excludes=camSysLibList)
        self.copy("*.so*", dst="basesystem/lib", src=os.path.join(libs_path, "target/deploy/basesystem/lib/"), excludes=camSysLibList)
        self.copy("conanfile_sdk.py", dst="conan", src=".")
        self.copy("make_sdk_package.sh", dst="conan", src=".")
        self.copy("*", dst="conan/conan_profiles", src="conan_profiles")

    def package_info(self):
        self.cpp_info.names["cmake_find_package"] = "j6e_sdk"
        self.cpp_info.set_property("cmake_target_name", "j6e_sdk::j6e_sdk")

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
            "hbmem",
            "hbplayer",
            "cjson",
            "gdcbin",
            "hbipcfhal",
            "jsoncpp",
            "epoll",
            "eventfd",
        ]

        self.cpp_info.sharedlinkflags = ["-Wl,-unresolved-symbols=ignore-in-shared-libs"]
