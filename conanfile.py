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
from conan.tools.env import VirtualBuildEnv
from conan.tools.files import copy
from conan.tools.env import Environment
from conan.tools.cmake import CMake, CMakeToolchain, CMakeDeps
import os

class Mpc4MpuConanfile(ConanFile):
    name = "mpc4_mpu"
    settings = "os", "compiler", "arch", "build_type"

    # Customer Project Name, ex: ppj_fvg4, cpj_*** (In business view, ppj_fvg4 is also a customer project)
    # Project variant: maybe has more than one variant in project customer
    customer_project = ""
    project_variant  = "" # Reserved Slot

    # target of building: contains the name of the variant used for build folder and preset
    build_target = ""
    # coco_build active
    coco_build = False

    # Extend this ConanFile from the RA6 base class
    python_requires = "rabbit_conan/0.3.4@ra/__"
    python_requires_extend = "rabbit_conan.ConanFileBase"

    def export(self):
        if self.conf.get("user.mpc4_mpu:unit_test_enabled", False):
            self.rabbit_export()

    def source(self):
        if self.conf.get("user.mpc4_mpu:unit_test_enabled", False):
            self.rabbit_source()

    def configure(self):
        # Read code_coverage_enabled and store in coco_build
        self.coco_build = self.conf.get("user.mpc4_mpu:code_coverage_enabled", False)
        print(f"Coco build active: {self.coco_build}")

        if self.coco_build:
            self.default_build_options = { "ra6_btc/*:coco": self.coco_build}

    def layout(self):
        # get customer project name
        self.customer_project = str(self.conf.get("user.mpc4_mcu:customer_project", ''))

        if self.conf.get("user.mpc4_mpu:unit_test_enabled", False):
            if self.coco_build:
                self.build_target = "coco_gcc"
            else:
                self.build_target = "ut_gcc"
            self.rabbit_layout_base(build_folder_base="_build", build_folder_name=self.build_target)
        if self.conf.get("user.mpc4_mpu:doxygen_build_enabled", False):
            self.build_target = "doxygen_ppj_fvg4"
            self.rabbit_layout_base(build_folder_base="_build", build_folder_name=self.build_target)

    def requirements(self):
        if self.conf.get("user.mpc4_mpu:target_build_enabled", False):
            #integrate QNX toolchain
            self.requires("qnx_toolchain/0.6.0@horizon_sdk/release")

            # integrate VRTE packages: SDK, target and VRTEB
            self.requires("prp-class1-sdk-package-conan2/21.0.0@vrte-ci-prj13/stable")
            self.requires("prp-class1-target-package-conan2/21.0.0@vrte-ci-prj13/stable")
            self.requires("vrteb-conan2/r25-07@vrte-ci-prj13/tools")
    
    def build_requirements(self):
        if self.conf.get("user.mpc4_mpu:unit_test_enabled", False):
            self.test_requires("gtest_rabbit/6.2.0.1@btc/mpc4")
        if self.coco_build:
            self.default_build_options = { "ra6_btc/*:coco": self.coco_build }

    def generate(self):
        if self.conf.get("user.mpc4_mpu:target_build_enabled", False):
            ### QNX toolchain integration ###
            # Get the path to the qnx_toolchain package
            qnx_dep = self.dependencies["qnx_toolchain"]
            qnx_package_path = qnx_dep.package_folder
            
            # Create environment variable
            env = Environment()
            env.define("QNX_TOOLCHAIN_PATH", qnx_package_path)
            env.vars(self).save_script("qnxsdp_setup.sh")
            
            # Append call to qnxsdp-env.sh to the generated script
            qnxsdp_env_path = os.path.join(qnx_package_path, "qnxsdp-env.sh")
            with open("qnxsdp_setup.sh", "a") as f:
                f.write(f"\n# Source QNX SDP environment\n")
                f.write(f"source {qnxsdp_env_path}\n")

            ### VRTE integration ###
            # Set environment variable with package path
            buildenv = VirtualBuildEnv(self)
            vrte_tool_path = self.dependencies["vrteb-conan2"].package_folder
            buildenv.environment().define("VRTE_TOOL_ROOT", vrte_tool_path + "/Tools")
            vrte_target_path = self.dependencies["prp-class1-target-package-conan2"].package_folder
            buildenv.environment().define("VRTE_TARGET_ROOT", vrte_target_path)
            buildenv.generate()

        # rabit toolchain quality builds
        else:
            tc = CMakeToolchain(self)

            self.rabbit_cmake_toolchain_base_setup(tc)

            if self.coco_build:
                tc.variables["MPC4_MPU_CODE_COVERAGE_ENABLED"] = "ON"
        
            if self.dependencies.build["ra6_btc"].cpp_info.get_property("coco_build"):
                tc.variables["RA6_ENABLE_COCO_REPORT_GENERATION"] = "ON"

            tc.variables["RA6_ENABLE_CCACHE"] = "ON"
            
            if self.conf.get("user.mpc4_mpu:doxygen_build_enabled", False):
                tc.variables["RA6_ENABLE_DOXYGEN"] = "ON"

            tc.variables["MPC4_MPU_CUSTOMER_PROJECT"] = str(self.customer_project)

            if self.conf.get("user.mpc4_mpu:unit_test_enabled", False):
                tc.variables["MPC4_MPU_UNIT_TEST_ENABLED"] = "ON"

            tc.generate()

            self.rabbit_generate_cmake_presets(alias=self.build_target)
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
