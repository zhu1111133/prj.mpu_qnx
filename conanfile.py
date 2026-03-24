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
from conan.tools.cmake import CMake, CMakeToolchain, CMakeDeps
import os

class Mpc4MpuConanfile(ConanFile):
    name = "mpc4_mpu"
    settings = "os", "compiler", "arch", "build_type"

    # contains the name of the variant used for build folder and preset
    variant_name = ""
    # coco_build active
    coco_build = False

    # Extend this ConanFile from the RA6 base class
    python_requires = "rabbit_conan/0.3.4@ra/__"
    python_requires_extend = "rabbit_conan.ConanFileBase"

    def _is_unit_test_enabled(self):
        return self.conf.get("user.mpc4_mpu:unit_test_enabled", False)

    def _is_target_build_enabled(self):
        return self.conf.get("user.mpc4_mpu:target_build_enabled", False)

    def _is_qcc_compiler(self):
        return str(self.settings.get_safe("compiler")) == "qcc"

    def _get_variant_name(self):
        if self.conf.get("user.mpc4_mpu:code_coverage_enabled", False):
            build_flavor = "coco"
        else:
            build_flavor = "ut"

        compiler_flavor = "qcc" if self._is_qcc_compiler() else "gcc"
        variant = str(self.conf.get("user.mpc4_mpu:project_variant", "")).strip()

        if variant:
            return f"{build_flavor}_{compiler_flavor}_{variant}"

        return f"{build_flavor}_{compiler_flavor}"

    def export(self):
        if self._is_unit_test_enabled():
            self.rabbit_export()

    def source(self):
        if self._is_unit_test_enabled():
            self.rabbit_source()

    def configure(self):
        # Read code_coverage_enabled and store in coco_build
        self.coco_build = self.conf.get("user.mpc4_mpu:code_coverage_enabled", False)
        print(f"Coco build active: {self.coco_build}")

        if self.coco_build:
            self.default_build_options = { "ra6_btc/*:coco": self.coco_build}

    def layout(self):
        if self._is_unit_test_enabled():
            self.variant_name = self._get_variant_name()

            self.rabbit_layout_base(build_folder_base="_build", build_folder_name=self.variant_name)

        if self.conf.get("user.mpc4_mpu:doxygen_build_enabled", False):
            self.variant_name = "doxygen_ppj_fvg4"

            self.rabbit_layout_base(build_folder_base="_build", build_folder_name=self.variant_name)

    def requirements(self):
        if self._is_target_build_enabled():
            #integrate QNX toolchain
            self.requires("qnx_build_tools_arm/8.0.2.1.0.1.02206t202512102320l-2@compiler-team/qoshrop_exp_c2_release")

            # integrate VRTE packages: SDK, target and VRTEB
            self.requires("prp-class1-sdk-package-conan2/23.1.0@vrte-ci-prj13/stable")
            self.requires("prp-class1-target-package-conan2/23.1.0@vrte-ci-prj13/stable")
            self.requires("vrteb-conan2/r26-01@vrte-ci-prj13/tools")
    
    def build_requirements(self):
        if self._is_unit_test_enabled():
            self.test_requires("gtest_rabbit/6.2.0.1@btc/mpc4")
        if self.coco_build:
            self.default_build_options = { "ra6_btc/*:coco": self.coco_build }

    def generate(self):
        is_target_build = self._is_target_build_enabled()
        is_unit_test_build = self._is_unit_test_enabled()

        if is_target_build:
            ### QNX toolchain integration ###
            # Get the path to the qnx_toolchain package
            qnx_dep = self.dependencies["qnx_build_tools_arm"]
            qnx_package_path = os.path.join(qnx_dep.package_folder, "qos802")
            
            # Generate script qnxsdp_setup.sh
            qnxsdp_env_path = os.path.join(qnx_package_path, "qnxsdp-env.sh")
            with open("qnxsdp_setup.sh", "w") as f:
                f.write(f"#!/bin/bash\n")
                f.write(f"# QNX toolchain setup\n")
                f.write(f"export QNX_TOOLCHAIN_PATH=\"{qnx_package_path}\"\n")
                f.write(f"# Source QNX SDP environment\n")
                f.write(f"source {qnxsdp_env_path}\n")
                f.write(f"export QNX_LICENSE_QUEUE_TIMEOUT=1800\n")

            ### VRTE integration ###
            vrte_tool_path = self.dependencies["vrteb-conan2"].package_folder + "/tools"
            vrte_sdk_path = self.dependencies["prp-class1-sdk-package-conan2"].package_folder
            vrte_target_path = self.dependencies["prp-class1-target-package-conan2"].package_folder
            with open("vrte_setup.sh", "w") as f:
                f.write(f"#!/bin/bash\n")
                f.write(f"# VRTE environment setup\n")
                f.write(f"export VRTE_SDK_PATH=\"{vrte_sdk_path}\"\n")
                f.write(f"export VRTE_TOOL_ROOT=\"{vrte_tool_path}\"\n")
                f.write(f"export VRTE_TARGET_ROOT=\"{vrte_target_path}\"\n")

        # Generate CMake files for quality builds and QNX unit-test builds.
        if (not is_target_build) or is_unit_test_build:
            tc = CMakeToolchain(self)

            self.rabbit_cmake_toolchain_base_setup(tc)

            if self.coco_build:
                tc.variables["MPC4_MPU_CODE_COVERAGE_ENABLED"] = "ON"
        
            if self.dependencies.build["ra6_btc"].cpp_info.get_property("coco_build"):
                tc.variables["RA6_ENABLE_COCO_REPORT_GENERATION"] = "ON"

            tc.variables["RA6_ENABLE_CCACHE"] = "ON"
            
            if self.conf.get("user.mpc4_mpu:doxygen_build_enabled", False):
                tc.variables["RA6_ENABLE_DOXYGEN"] = "ON"

            if is_unit_test_build:
                tc.variables["MPC4_MPU_UNIT_TEST_ENABLED"] = "ON"

            tc.generate()

            self.rabbit_generate_cmake_presets(alias=self.variant_name)
            self.rabbit_generate_dependencies_info()

            CMakeDeps(self).generate()
    
    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
        cmake.test()

    def package(self):
        cmake = CMake(self)
        cmake.install()

        self.rabbit_package_conan_data()

    def package_info(self):
        self.rabbit_package_info_common(cmake_file_name="Mpc4Mpu")
