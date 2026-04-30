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
import json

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
        if self.conf.get("user.mpc4_mpu:unit_test_enabled", False):
            if self.conf.get("user.mpc4_mpu:code_coverage_enabled", False):
                self.variant_name = "coco_gcc_"
            else:
                self.variant_name = "ut_gcc_"
            # Retreve the project variant
            self.project_variant = str(self.conf.get("user.mpc4_mpu:project_variant", ''))
            self.variant_name += str(self.project_variant)

            self.rabbit_layout_base(build_folder_base="_build", build_folder_name=self.variant_name)

        if self.conf.get("user.mpc4_mpu:doxygen_build_enabled", False):
            self.variant_name = "doxygen_ppj_fvg4"

            self.rabbit_layout_base(build_folder_base="_build", build_folder_name=self.variant_name)

    def requirements(self):
        if self.conf.get("user.mpc4_mpu:target_build_enabled", False):
            #integrate QNX toolchain
            # self.requires("qnx_build_tools_arm/8.0.2.1.0.1.02206t202512102320l-2@compiler-team/qoshrop_exp_c2_release")
            self.requires("qnx_toolchain/2.0.0@horizon_sdk/release")
            # integrate VRTE packages: SDK, target and VRTEB
            self.requires("prp-class1-sdk-package-conan2/23.4.0@vrte-ci-prj13/stable")
            self.requires("prp-class1-target-package-conan2/23.4.0@vrte-ci-prj13/stable")
            self.requires("vrteb-conan2/r26-01@vrte-ci-prj13/tools")

            # integrate MCU binaries
            customer = self.conf.get("user.mpc4_mpu:customer", "")
            if customer != "":
                # Load mcu_bin_version.json from ./mcubin/{customer} folder
                # mcu_bin_versions_path = (f"{os.path.dirname(os.path.abspath(__file__))}/mcubin/{customer}/mcu_bin_versions.json")
                base_dir = os.path.dirname(os.path.abspath(__file__))
                print("base path", base_dir)
                generic = f"{base_dir}/mcubin/{customer}/mcu_bin_versions.json"
                print("genric", generic)

                dv_variant = os.environ.get("DV_VARIANT", "false").strip().lower() == "true"
                series = os.environ.get("SERIES", "false").strip().lower() == "true"

                print(f"DV_VARIANT is set to {dv_variant}, SERIES is set to {series}")

                project_variant = os.environ.get("PROJECT_VARIANT", "").strip()
                print(f"variant is, {project_variant}")

                variant_file = None

                # ✅ DV build → force DV versions file
                if dv_variant:
                    variant_file = f"{base_dir}/mcubin/{customer}/mcu_bin_dv_versions.json"

                # ✅ Series build → use series variant file (if any)
                elif series or project_variant:
                    variant_file = f"{base_dir}/mcubin/{customer}/mcu_bin_{project_variant}_versions.json"

                # ✅ Fallback → generic
                mcu_bin_versions_path = (
                    variant_file if (variant_file and os.path.isfile(variant_file)) else generic
                )


                mcu_bin_versions_path = variant_file if (variant_file and os.path.isfile(variant_file)) else generic
                print(f"Using MCU bin versions file at: {mcu_bin_versions_path}")

                if not os.path.isfile(mcu_bin_versions_path):
                    tried = [p for p in [variant_file, generic] if p]
                    raise FileNotFoundError("MCU bin versions json not found. Tried:\n  - " + "\n  - ".join(tried))
                with open(mcu_bin_versions_path, "r") as json_file:
                    version_data = json.load(json_file)
                    #if customer == "ppj_fvg4":
                    dv_variant = os.environ.get("DV_VARIANT", "false").strip().lower() == "true"
                    series = os.environ.get("SERIES", "false").strip().lower() == "true"

                    for bin_name in list(version_data["versions"].keys()):
                        # Skip DV packages unless DV_VARIANT=true
                        if "_dv_" in bin_name and not dv_variant:
                            print(f"Skipping DV package (DV_VARIANT=false): {bin_name}")
                            continue

                        # Skip Series packages unless SERIES=true
                        if "_series_" in bin_name and not series:
                            print(f"Skipping SERIES package (SERIES=false): {bin_name}")
                            continue

                        mcu_bin_package_name = (
                            f"{bin_name}/{version_data['versions'][bin_name]}"
                            f"@{version_data['conan_user']}/{version_data['conan_channel']}"
                        )
                        print(f"Adding {mcu_bin_package_name} as Conan dependency")
                        self.requires(mcu_bin_package_name)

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
            #qnx_package_path = os.path.join(qnx_dep.package_folder, "qnx800")
            qnx_package_path = qnx_dep.package_folder
            
            # Generate script qnxsdp_setup.sh
            qnxsdp_env_path = os.path.join(qnx_package_path, "qnxsdp-env.sh")
            with open("qnxsdp_setup.sh", "w") as f:
                f.write(f"#!/bin/bash\n")
                f.write(f"# QNX toolchain setup\n")
                f.write(f"export QNX_TOOLCHAIN_PATH=\"{qnx_package_path}\"\n")
                f.write(f"echo QNX_TOOLCHAIN_PATH=$QNX_TOOLCHAIN_PATH\n")
                f.write(f"# Remove setup QNX license step out of SDP env script\n")
                f.write(f"sed -i '/if \\[ -f \"\\${{SCRIPT_DIR}}\\/license-env.sh\" \\]; then/,/fi/{{s/^/#/}}' {qnxsdp_env_path}\n")
                f.write(f"# Source QNX SDP environment\n")
                f.write(f"source {qnxsdp_env_path}\n")
                f.write(f"export QNX_LICENSE_QUEUE_TIMEOUT=2400\n")
                f.write(f"echo QNX_LICENSE_QUEUE_TIMEOUT=$QNX_LICENSE_QUEUE_TIMEOUT\n")
                f.write(f"export QNX_LICENSE_QUEUE_INFO=1\n")
                f.write(f"echo QNX_LICENSE_QUEUE_INFO=$QNX_LICENSE_QUEUE_INFO\n")
                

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


            ### MCU bin integration ###
            # integrate MCU binaries
            customer = self.conf.get("user.mpc4_mpu:customer", "")

            OPTIONAL_MCU_PKGS = {
                "app_1b":         "APP_1B_MCU_BIN_PATH",
                "app_2b":         "APP_2B_MCU_BIN_PATH",
                "sbl":            "SBL_MCU_BIN_PATH",   # will be treated as common below
                "app_1bb_b2":     "APP_1BB_B2_MCU_BIN_PATH",
                "app_2bb_b2":     "APP_2BB_B2_MCU_BIN_PATH",
                "app_2bb_b1_svc": "APP_2BB_B1_SVC_MCU_BIN_PATH",
                "app_2bb_b2_svc": "APP_2BB_B2_SVC_MCU_BIN_PATH",
                "dv_app_2bb_b2":  "DV_APP_2BB_B2_MCU_BIN_PATH",
                "dv_app_1bb_b2":  "DV_APP_1BB_B2_MCU_BIN_PATH",
                "dv_app_1bb_c0":  "DV_APP_1BB_C0_MCU_BIN_PATH",
                "series_2bb_b2":  "SERIES_2BB_B2_MCU_BIN_PATH",
                "series_1bb_b2":  "SERIES_1BB_B2_MCU_BIN_PATH",
            }

            # Conan 2: build dict name -> dep (use host deps)
            deps_host = {dep.ref.name: dep for dep in self.dependencies.host.values()}

            # ✅ customer bins are customer-prefixed, SBL is common (key "sbl")
            has_mcu_conan_pkgs = any(
                (("sbl" in deps_host) if suffix == "sbl" else (customer and f"{customer}_{suffix}" in deps_host))
                for suffix in OPTIONAL_MCU_PKGS
            )

            with open("mcu_bin_setup.sh", "w") as f:
                f.write("#!/bin/bash\n")

                if has_mcu_conan_pkgs:
                    f.write("# Take MCU binaries from Conan packages:\n")
                    f.write('export CONSUME_MCU_BINS_FROM_CONAN="True"\n')

                    for suffix, env_name in OPTIONAL_MCU_PKGS.items():
                        # ✅ SBL is common, everything else is customer-specific
                        dep_key = "ppj_fvg4_sbl" if suffix == "sbl" else f"{customer}_{suffix}"
                        print ("Looking for dep_key", dep_key, "in deps_host", deps_host.keys())
                        

                        if dep_key in deps_host:
                            dep = deps_host[dep_key]
                            f.write(f'export {env_name}="{dep.package_folder}"\n')
                            print("dep_key is", dep_key)
                        else:
                            f.write(f"# {dep_key} not present -> {env_name} not set\n")
                else:
                    f.write('export CONSUME_MCU_BINS_FROM_CONAN="False"\n')

            # customer = self.conf.get("user.mpc4_mpu:customer", "")
            # if customer == "ppj_fvg4":
            #     app_1b_mcu_bin_path = self.dependencies[f"{customer}_app_1b"].package_folder
            #     app_2b_mcu_bin_path = self.dependencies[f"{customer}_app_2b"].package_folder
            #     sbl_mcu_bin_path = self.dependencies[f"{customer}_sbl"].package_folder
            #     app_1bb_b2_bin_path = self.dependencies[f"{customer}_app_1bb_b2"].package_folder
            #     app_2bb_b2_bin_path = self.dependencies[f"{customer}_app_2bb_b2"].package_folder
            #     app_2bb_b1_svc_bin_path = self.dependencies[f"{customer}_app_2bb_b1_svc"].package_folder
            #     app_2bb_b2_svc_bin_path = self.dependencies[f"{customer}_app_2bb_b2_svc"].package_folder

            # with open("mcu_bin_setup.sh", "w") as f:
            #     f.write(f"#!/bin/bash\n")
            #     if customer == "ppj_fvg4":
            #         f.write(f"# Take MCU binaries from following Conan packages:\n")
            #         f.write(f"export CONSUME_MCU_BINS_FROM_CONAN=\"True\"\n")
            #         f.write(f"export APP_1B_MCU_BIN_PATH=\"{app_1b_mcu_bin_path}\"\n")
            #         f.write(f"export APP_2B_MCU_BIN_PATH=\"{app_2b_mcu_bin_path}\"\n")
            #         f.write(f"export SBL_MCU_BIN_PATH=\"{sbl_mcu_bin_path}\"\n")
            #         f.write(f"export APP_1BB_B2_MCU_BIN_PATH=\"{app_1bb_b2_bin_path}\"\n")
            #         f.write(f"export APP_2BB_B2_MCU_BIN_PATH=\"{app_2bb_b2_bin_path}\"\n")
            #         f.write(f"export APP_2BB_B1_SVC_MCU_BIN_PATH=\"{app_2bb_b1_svc_bin_path}\"\n")
            #         f.write(f"export APP_2BB_B2_SVC_MCU_BIN_PATH=\"{app_2bb_b2_svc_bin_path}\"\n")
            #     else:
            #         f.write(f"# Take MCU binaries from repository\n")
            #         f.write(f"export CONSUME_MCU_BINS_FROM_CONAN=\"False\"\n")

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

            if self.conf.get("user.mpc4_mpu:unit_test_enabled", False):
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
