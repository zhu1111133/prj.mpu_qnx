# __copyright__ = """
# ==============================================================================
#  @copyright (c) 2024-2025 by Robert Bosch GmbH. All rights reserved.

#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages and can be prosecuted. All rights reserved particularly
#  in the event of the grant of a patent, utility model or design.
# ==============================================================================
# """

# import os

# from conan import ConanFile
# from conan.tools.files import collect_libs


# class IppcConan(ConanFile):
#     name = "ippc_cfg_mpc"
#     description = "Inter Processor/Process Communication - mpc Registry Configuration"
#     version = "2.8.1"

#     python_requires = "fd3_conan_common/0.0.25@fd3/release"
#     python_requires_extend = "fd3_conan_common.FD3ConanBase"

#     # python_requires = "rabbit_conan/0.3.4@ra/__"
#     # python_requires_extend = "rabbit_conan.ConanFileBase"

#     def build_requirements(self):
#         super().build_requirements()

#         # Add the test_requires to the build requirements
#         for pkg in self.conan_data.get("test_requires", []):
#             self.test_requires(pkg)

#     def package_id(self):
#         self.info.requires["ippc"].major_mode()

#     def package_info(self) -> None:
#         self.cpp_info.set_property("cmake_target_name", "ippc_cfg_mpc::ippc_cfg_mpc")
#         self.cpp_info.set_property("cmake_target_aliases", ["ippc::ippc_cfg_mpc"])
#         self.cpp_info.set_property("cmake_file_name", "ippc_cfg_mpc")
#         self.cpp_info.libs = collect_libs(self)

#         self.cpp_info.requires.append("ippc::ippc")

#         self.cpp_info.builddirs.append(os.path.join("lib", "cmake", self.name))
