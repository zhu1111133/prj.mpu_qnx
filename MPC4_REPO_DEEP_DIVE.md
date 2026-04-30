# MPC4 MPU QNX Repository — Complete Deep Dive Guide

> **Audience**: Software engineers (especially from a CS/IT background) who are new to automotive embedded systems, QNX, and this codebase.
>
> **What is MPC4?** MPC4 stands for **Multipurpose Camera 4** — it is a Bosch automotive camera product used in cars for features like lane detection, traffic sign recognition, pedestrian detection, etc. This repository builds the **software** that runs on that camera's processor.

---

## Table of Contents

1. [Big Picture — What This Project Is](#1-big-picture--what-this-project-is)
2. [Key Concepts You Need to Know First](#2-key-concepts-you-need-to-know-first)
3. [Complete Folder Structure Explained](#3-complete-folder-structure-explained)
4. [The Build Flow — Step by Step](#4-the-build-flow--step-by-step)
5. [Build Flow Diagram](#5-build-flow-diagram)
6. [How Each File Calls the Next File](#6-how-each-file-calls-the-next-file)
7. [Customer Variants Explained](#7-customer-variants-explained)
8. [Detailed Component Descriptions](#8-detailed-component-descriptions)
9. [Common Build Commands](#9-common-build-commands)
10. [Glossary of Terms](#10-glossary-of-terms)

---

## 1. Big Picture — What This Project Is

### The Hardware

The MPC4 camera is a small box mounted behind a car's windshield. Inside it has:

| Component | What It Is | Analogy (PC World) |
|-----------|-----------|---------------------|
| **MPU** (Main Processing Unit) | Horizon Robotics J6B chip — runs QNX OS, camera processing, AI | Like the main CPU + GPU in your laptop |
| **MCU / RPU** (Microcontroller / Remote Processing Unit) | Small real-time processor for safety-critical tasks | Like an Arduino doing simple time-sensitive work |
| **BPU** (Brain Processing Unit) | AI accelerator built into the J6B chip | Like an NVIDIA GPU for neural networks |
| **VDSP** (Vector DSP) | Signal processing unit for image pre-processing | A specialized math coprocessor |
| **ISP** (Image Signal Processor) | Converts raw camera sensor data into usable images | Like the image pipeline in your phone's camera app |
| **eMMC** | Built-in flash storage (like an SSD) | The hard drive |

### The Software

This repo builds **everything** that runs on the MPU side:

```
┌─────────────────────────────────────────────────────────────┐
│                     MPC4 Camera                             │
│                                                             │
│  ┌─────────────────────────────────────────────────────┐    │
│  │  MPU (Horizon J6B) — This Repo Builds This          │    │
│  │  ┌──────────────────────────────────────────────┐   │    │
│  │  │  Applications Layer                          │   │    │
│  │  │  ┌──────────┐ ┌─────────┐ ┌──────────────┐  │   │    │
│  │  │  │ Diag App │ │ OTA App │ │ Persistency  │  │   │    │
│  │  │  └──────────┘ └─────────┘ └──────────────┘  │   │    │
│  │  │  ┌──────────────┐ ┌───────────────────────┐  │   │    │
│  │  │  │ Security/KMS │ │  ARACOM Gateway       │  │   │    │
│  │  │  └──────────────┘ └───────────────────────┘  │   │    │
│  │  ├──────────────────────────────────────────────┤   │    │
│  │  │  AUTOSAR / VRTE Middleware                   │   │    │
│  │  │  (Communication, Diagnostics, Persistency)   │   │    │
│  │  ├──────────────────────────────────────────────┤   │    │
│  │  │  Camera / BPU / VDSP Drivers (Horizon SDK)  │   │    │
│  │  ├──────────────────────────────────────────────┤   │    │
│  │  │  QNX 8.0 Real-Time Operating System          │   │    │
│  │  │  (Board Support Package / BSP)               │   │    │
│  │  └──────────────────────────────────────────────┘   │    │
│  └─────────────────────────────────────────────────────┘    │
│                                                             │
│  ┌─────────────────────────┐                                │
│  │  MCU/RPU (Separate CPU) │  ← Firmware binaries in       │
│  │  Safety-critical tasks  │    mcubin/ (not built here,   │
│  └─────────────────────────┘    just packaged into image)  │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

### Who Are the "Customers"?

Bosch sells this camera to different car manufacturers. Each car maker needs slightly different configurations:

| Folder Name | Car Manufacturer | Type |
|-------------|-----------------|------|
| `ppj_fvg4` | Bosch Internal Pre-Production / FVG4 reference platform | Platform Project |
| `cpj_byd` | BYD (Chinese EV maker) | Customer Project |
| `cpj_chery` | Chery (Chinese automaker) | Customer Project |
| `cpj_gwm` | Great Wall Motors | Customer Project |
| `cpj_isuzu` | Isuzu (Japanese trucks) | Customer Project |
| `cpj_jetour` | Jetour (Chery sub-brand) | Customer Project |
| `cpj_msil` | Maruti Suzuki India Limited | Customer Project |
| `cpj_nissan` | Nissan | Customer Project |

- `ppj_` = Platform Pre-production Project
- `cpj_` = Customer Production Project

---

## 2. Key Concepts You Need to Know First

### What is QNX?

**QNX** is a real-time operating system (RTOS) — think of it as a super-reliable version of Linux designed for systems where failure could be dangerous (cars, medical devices, nuclear plants). Key differences from Linux:

| Feature | Linux | QNX |
|---------|-------|-----|
| Type | General-purpose OS | Real-time microkernel OS |
| Reliability | Good | Extremely high (certified for automotive safety) |
| Kernel | Monolithic (everything in kernel space) | Microkernel (minimal kernel, everything else runs as services) |
| License | Open source (GPL) | Commercial (by BlackBerry QNX) |
| Used in | Servers, desktops, phones | Cars, medical devices, nuclear plants |

In this project, QNX 8.0 (codenamed "Neutrino") runs on the ARM aarch64 processor (the J6B chip).

### What is AUTOSAR?

**AUTOSAR** (AUTomotive Open System ARchitecture) is a standardized software framework for automotive ECUs. Think of it as a set of "APIs and rules" that all car software must follow so that components from different companies can work together.

**VRTE** (Vector RunTime Environment) is Bosch/Vector's implementation of the AUTOSAR Adaptive platform. It provides:
- `ara::com` — Communication between software components (like gRPC/REST but for cars)
- `ara::diag` — Diagnostic services (so mechanics can plug in and read error codes)
- `ara::per` — Persistency (saving data that survives reboots, like NVRAM/database)
- `ara::log` — Logging framework

### What is Conan?

**Conan** is a C/C++ package manager (like npm for JavaScript or pip for Python). This project uses Conan to download:
- The QNX compiler toolchain
- VRTE SDK libraries
- MCU firmware binaries
- Test frameworks (Google Test)

### What is a BSP?

**BSP** (Board Support Package) = the layer of software that makes an OS work on a specific hardware board. It includes drivers, device trees, and boot configuration. In this project, the BSP is inside `chipcode/j6b_sdk/`.

### What is a Cross-Compiler?

You develop on a PC (x86_64 Linux), but the camera runs on ARM aarch64. A **cross-compiler** runs on your PC but generates code for ARM. The QNX compiler (`qcc`) is the cross-compiler used here.

### What is Docker Used For Here?

The build environment runs inside a Docker container to ensure everyone builds with the exact same tools, libraries, and OS version. Think of it as a "portable build machine".

---

## 3. Complete Folder Structure Explained

```
prj.mpu_qnx/                        ← Root of the repository
│
├── build.sh                         ← SYMLINK → build/build.sh (ENTRY POINT for builds)
├── build_docker.sh                  ← SYMLINK → tools-bosch-shared/docker/build_docker.sh
├── kms_build.sh                     ← SYMLINK → system/security/platform_qnx/kms_sign/kms_build.sh
├── run_docker_env.sh                ← Script to start Docker development environment
├── docker-compose.yml               ← Docker container definition for dev environment
├── CMakeLists.txt                   ← Top-level CMake config (for unit tests and Doxygen only)
├── conanfile.py                     ← Conan package manager recipe (defines ALL dependencies)
├── conanconf_version.txt            ← Conan configuration version identifier ("mcu-mpu-v8")
├── CODEOWNERS                       ← GitHub code ownership rules (who reviews what)
├── README.md                        ← Project overview and SDK patch instructions
├── index.rst                        ← Sphinx documentation TOC (generates HTML docs)
│
├── 3rdparty/                        ← Third-party components
│   └── firmware/
│       └── eth_switch/              ← Ethernet switch firmware
│           └── ppj_fvg4/            ← For FVG4 platform
│
├── arch/                            ← Software architecture documentation
│   └── doc/
│       ├── index.rst                ← Architecture doc structure
│       └── mpc4hw_plus/             ← HW+ platform architecture docs
│
├── boschadpter/                     ← Bosch Adapter Layer (bridges Horizon SDK ↔ Bosch apps)
│   ├── packages/                    ← Bosch-specific build packages
│   │   ├── vrte/                    ← VRTE integration (CMakeLists.txt, Kconfig, build.sh)
│   │   ├── diag_app/               ← Diagnostic app adapter
│   │   ├── ota/                     ← OTA adapter
│   │   ├── persistency_manager/    ← Persistency adapter
│   │   ├── emmcdvtestapp/          ← eMMC test adapter
│   │   └── secmanager/             ← Security manager adapter (build.sh, CMakeLists.txt)
│   └── scripts/
│       ├── extbuild.sh             ← Extended build functions (allwithvrte, modulewithvrte, etc.)
│       └── install_symbol_files.sh ← Installs debug symbol files for debugging
│
├── build/                           ← ★ BUILD SYSTEM (the brain of the build process)
│   ├── build.sh                     ← ★ MAIN BUILD SCRIPT (called from root build.sh)
│   └── core/
│       ├── early_common_init.sh    ← Initialize default parameters & validate customer
│       ├── main_build.sh           ← Orchestrates setup → build sequence
│       ├── platform_build.sh       ← Horizon SDK setup & build commands
│       ├── copy_rpu_bin.sh         ← Copies MCU/RPU binaries into SDK image
│       ├── copy_rpu_bin_to_sdk.sh  ← Standalone script for RPU bin copy
│       ├── xgenbuild.sh            ← Module dependency resolution & build ordering
│       ├── Makefile                ← Generic cross-compilation Makefile template
│       └── mainbuild.mk           ← Makefile include for C/C++ compilation rules
│
├── built-in_quality/                ← Quality assurance tools
│   ├── coverage/
│   │   ├── check_coverage_threshold.sh       ← Verify code coverage meets minimum %
│   │   └── generate_overall_coverage_report.sh ← Combine coverage reports
│   └── utac-tool/
│       └── utac_script.sh          ← Bosch UTAC (Unit Test Automation Cockpit) integration
│
├── chipcode/                        ← ★ HARDWARE SDK (Horizon Robotics J6B)
│   └── j6b_sdk/                     ← Complete Horizon J6B SDK
│       ├── build.sh                ← → build_tools/hobot_tools/core/build.sh
│       ├── envsetup.sh             ← → build_tools/hobot_tools/core/envsetup.sh
│       ├── Makefile                ← → build_tools/kbuild_tools/Makefile (defconfig system)
│       ├── build_tools/            ← Build infrastructure
│       │   ├── hobot_tools/        ← Horizon build tools
│       │   │   ├── core/           ← build.sh, envsetup.sh, core-utils.sh
│       │   │   ├── secure_tools/   ← AVB signing, KMS packaging
│       │   │   ├── ota_tools/      ← OTA package creation
│       │   │   ├── sdk_tools/      ← SDK generation
│       │   │   ├── partition_tools/ ← Disk partition management
│       │   │   ├── keyimage_tools/ ← Cryptographic key image creation
│       │   │   ├── flashkey_tools/ ← Flash encryption key management
│       │   │   └── misc_tools/     ← Utilities (make_ext4fs, merge_bin.py)
│       │   ├── kbuild_tools/       ← Linux-style Kconfig system for configuration
│       │   ├── Compiler/           ← Toolchain references
│       │   └── android_tools/      ← Android-compat tools (some bits reused from Android)
│       ├── device/                 ← Board definitions & device tree files
│       │   ├── common/             ← Shared device configurations
│       │   └── horizon/            ← Horizon-specific boards (J6, J6E, J6B variants)
│       ├── hardware/               ← Hardware abstraction layers
│       │   ├── camsys/             ← Camera system (ISP, sensors, MIPI, codecs)
│       │   ├── bpu/               ← Brain Processing Unit (AI accelerator) drivers
│       │   ├── vdsp/              ← Vector DSP subsystem
│       │   ├── basesys-qnx/       ← QNX base OS support
│       │   ├── minsys-qnx/        ← Minimal QNX system
│       │   ├── osal/              ← OS Abstraction Layer
│       │   ├── ide/               ← IPC (Inter-Processor Communication)
│       │   ├── bsp-qnx/           ← QNX Board Support Package
│       │   └── videosys/          ← Video processing system
│       ├── hbbin/                  ← Pre-built binaries from Horizon
│       │   └── mcubin/            ← MCU firmware binaries (SBL, app images)
│       ├── hbre/                   ← Horizon Runtime Engine (19+ libs)
│       │   ├── libhb_mem/         ← Memory management
│       │   ├── libhb_crypto/      ← Cryptographic operations
│       │   ├── libhb_ipc/         ← Inter-process communication
│       │   ├── libhb_dispatch/    ← Event dispatch
│       │   └── ... (more libs)    ← Lifecycle, timer, etc.
│       ├── rb/                     ← Reference boot / Bosch boot patches
│       ├── optee/                  ← OP-TEE (Trusted Execution Environment)
│       ├── uboot/                  ← U-Boot bootloader
│       ├── vdsp_fw/               ← Vector DSP firmware binaries
│       ├── install/               ← Installation/deployment configs
│       ├── external/              ← Third-party dependencies
│       ├── tools/                 ← SDK utilities
│       └── test/                  ← SDK test code
│
├── cmake/                          ← CMake utilities
│   └── unit_test/                  ← Unit test CMake configuration and helpers
│
├── customers/                      ← ★ CUSTOMER-SPECIFIC CONFIGURATIONS
│   ├── ppj_fvg4/                   ← Bosch FVG4 reference platform
│   │   ├── macros.cmake           ← set(TARGET "QNX")
│   │   ├── vrte_cfg/             ← VRTE configuration for this customer
│   │   ├── aracom_gw/             ← ARACOM gateway config
│   │   ├── diag/                  ← Diagnostic config
│   │   ├── ota/                   ← OTA update config
│   │   └── keys/                  ← Security keys (QTD public keys)
│   ├── cpj_byd/                   ← BYD-specific config
│   ├── cpj_chery/                 ← Chery-specific config
│   ├── cpj_gwm/                   ← Great Wall Motors config
│   ├── cpj_isuzu/                 ← Isuzu config
│   ├── cpj_jetour/                ← Jetour config
│   ├── cpj_msil/                  ← Maruti Suzuki config
│   └── cpj_nissan/                ← Nissan config
│
├── cx-scripts/                     ← Code utility scripts
│   ├── collect_source_files.py    ← Source file collection for analysis
│   └── README.md
│
├── doc/                            ← Project documentation
│   ├── project_doc/               ← Project-level documents
│   ├── swcdd-template/            ← SW Component Design Description templates
│   └── tools/                     ← Documentation tooling
│
├── log/                            ← Log collection
│   └── CollectLogs                ← Log collection scripts/configs
│
├── mcubin/                         ← ★ MCU/RPU FIRMWARE BINARIES (per customer)
│   ├── ppj_fvg4/                  ← FVG4 MCU bins + mcu_bin_versions.json
│   ├── ppj_fvg4_dv/              ← FVG4 Design Verification variant
│   ├── ppj_fvg4_series/          ← FVG4 Series production variant
│   ├── cpj_byd/                   ← BYD MCU firmware
│   ├── cpj_chery/                 ← Chery MCU firmware
│   ├── cpj_chery_dv/             ← Chery DV variant
│   ├── cpj_gwm/                   ← GWM MCU firmware
│   ├── cpj_isuzu/                 ← Isuzu MCU firmware
│   ├── cpj_jetour/                ← Jetour MCU firmware
│   ├── cpj_msil/                  ← MSIL MCU firmware
│   └── cpj_nissan/                ← Nissan MCU firmware
│
├── sdk_patches/                    ← Patches applied on top of Horizon SDK
│   ├── arch_patches/              ← Architecture patches (mailbox, security policy, VPU)
│   ├── bsp_patches/               ← BSP patches (camera, ethernet, partition, eMMC, device tree)
│   ├── flash_patchs/              ← Flash tool patches (recovery removal)
│   ├── int_patches/               ← Integration patches (Bosch adapter, customer variants)
│   ├── ota_patches/               ← OTA patches (version check, signing, KMS)
│   └── security_patches/          ← Security patches (QTD, firewall, keyimage)
│
├── system/                         ← ★ BOSCH APPLICATION SOFTWARE
│   ├── aracom_gw/                 ← ARA-COM Gateway (AUTOSAR communication proxy)
│   ├── diag_app/                  ← Diagnostic Application (UDS services)
│   ├── emmcdvtestapp/             ← eMMC Design Verification test app
│   ├── ota_app/                   ← Over-The-Air Update Application
│   ├── persistency_manager/       ← Data Persistence Service
│   ├── qnx_bsp/                   ← QNX BSP documentation
│   └── security/                  ← Security framework
│       ├── firewall/              ← Network firewall rules
│       ├── kms/                   ← Key Management System
│       ├── qtd/                   ← QNX Trusted Domain
│       ├── keyinjection/          ← Key injection application
│       ├── keyimage/              ← Key image generation
│       ├── security_policy/       ← Security policy definitions
│       └── test/                  ← Security tests
│
├── test/                           ← Integration & system tests
│   ├── camera_dv_test/            ← Camera design verification tests
│   └── test_management/           ← Test management framework
│
├── tools/                          ← ★ DEVELOPMENT & CI/CD TOOLS
│   ├── conan/                     ← Conan package manager configs
│   │   └── profiles/             ← Build profiles for different targets
│   ├── cx-scripts/                ← Build utilities, credential management
│   ├── dafuq_tool/                ← Build quality analysis & BOM generation
│   ├── docs/                      ← Sphinx documentation generator
│   ├── doxy/ & doxygen/           ← Doxygen API documentation config
│   ├── et_container_creation_script/ ← Docker container for execution tests
│   ├── fetch-pr-jira-data-between-two-commits/ ← CI: PR/JIRA data extraction
│   ├── jira_quality_diff_ticket_creation/      ← Auto-create JIRA quality tickets
│   ├── pdx/                       ← PDX (Partition Definition Export) generator
│   ├── qemuimg/                   ← QEMU image support for virtual testing
│   ├── sdk_package_generate/      ← SDK packaging scripts
│   ├── sw_int_test/               ← Software integration test framework
│   └── taco_mpu/                  ← Taco test framework (pytest + Kafka)
│
├── tools-bosch-proprietary/       ← Bosch-internal tools
│   ├── compiler-warnings/         ← Compiler warning analysis & visualization
│   ├── conanfile/                 ← Pre-built Conan package recipes
│   ├── daily/                     ← Jenkins daily/nightly build scripts
│   ├── rcore/                     ← MCU build info extraction
│   ├── sca_tools/                 ← Static Code Analysis (Coverity, QAC)
│   ├── sca_utils/                 ← SCA report utilities
│   ├── ticket/                    ← JIRA ticket helpers
│   ├── tool_api/                  ← Python APIs (Artifactory, Bitbucket, JIRA, MySQL)
│   └── unittest/                  ← Unit test report tools (gtest2html)
│
├── tools-bosch-shared/            ← Shared Bosch tools (used across projects)
│   ├── buildinfo/                 ← Build metadata generation (buildinfo.sh)
│   └── docker/                    ← Docker build environment (Dockerfile, entrypoint.sh)
│
└── unittest/                       ← Unit test infrastructure
    ├── do_build_unitest.sh        ← Main unit test build script
    ├── common/                    ← Shared test utilities (coco, gtest baremetal)
    ├── example/                   ← Example unit test
    ├── linux_x86/                 ← Linux x86 unit tests
    ├── qnx_aarch64/              ← QNX aarch64 unit tests
    └── toolchains/               ← Compiler toolchain configs for tests
        ├── gcc.cmake              ← GCC toolchain for Linux tests
        └── qnx_toolchain_file... ← QNX aarch64 toolchain for target tests
```

---

## 4. The Build Flow — Step by Step

When someone runs the build command, here is **exactly** what happens, file by file:

### Step 0: Start Docker (Optional but typical)

```bash
# Developer starts Docker container
docker compose build dev-env && docker compose run --rm dev-env
```

This uses `docker-compose.yml` which:
- Mounts the workspace into the container at `~/mnt/ws`
- Shares QNX licenses (`~/.qnx`), Conan cache, ccache, git config
- Gives the container access to loop devices (for filesystem image creation)
- Runs in privileged mode (needed for creating disk partition images)

### Step 1: Run the Build Command

```bash
# Typical build command
./build.sh -P ppj_fvg4 -t debug -m all
```

The root `build.sh` is a **symlink** to `build/build.sh`. Let's follow the flow:

### Step 2: `build/build.sh` — The Main Entry Point

**File**: `build/build.sh`

```
Line-by-line what happens:
─────────────────────────────────────────────────────────────

1.  set -e                          ← Exit immediately on any error
2.  export ROOT_PATH=$(pwd)         ← Save the repo root directory
3.  export ROOT_BUILD_PATH=${ROOT_PATH}/build
4.  source build/core/early_common_init.sh     ← Load helper functions
5.  init_early_variables             ← Set ROOT_CUSTOMERS_PATH
6.  initialize_parameters            ← Set ALL defaults (see below)
```

**Default parameters set by `initialize_parameters()`:**
```
CLEAN=false                    ← Don't clean, do a build
LIST=false                     ← Don't list modules
BUILD_TYPE="debug"             ← Debug build (with symbols)
CUSTOMER="ppj_fvg4"           ← Default customer
PROJECT_VARIANT=""             ← No specific variant
MODULE_TYPE="all"              ← Build everything
TARGET_ARCHITECTURE="aarch64"  ← ARM 64-bit (the J6B chip)
BUILD_MODULES_ONLY=false       ← Full build (not just compile)
DV_VARIANT=false               ← Not a Design Verification build
SERIES=false                   ← Not a series/production build
SW_VERSION="develop"           ← Development version
BUILD_HR_OTAPKG=false          ← Don't build OTA packages
```

Then command-line arguments override these defaults:
```
-P ppj_fvg4     → CUSTOMER="ppj_fvg4"
-t debug        → BUILD_TYPE="debug"
-m all          → MODULE_TYPE="all"
-c              → CLEAN=true (delete build folder)
-a aarch64      → TARGET_ARCHITECTURE="aarch64"
-d true         → DV_VARIANT=true
-b true         → SERIES=true
-v FVG4_2512.4  → PROJECT_VARIANT="FVG4_2512.4"
-O full         → BUILD_HR_OTAPKG="full" (build OTA package)
```

### Step 3: Validate Parameters

```
build/build.sh calls:
  → check_parameter_valid()          [defined in early_common_init.sh]
    → check_customers_valid()        [checks if customer folder exists in customers/]
    → validate smartcard PIN format  [6 digits, for secure signing]
    → print_early_parameters()       [prints all settings to console]
```

### Step 4: Conan Dependency Installation

```
build/build.sh calls:
  → setup_conan()                    [defined in build/build.sh itself]
    → set_conan_profile()            [picks profile based on customer]
    → conan install . -pr:h ./tools/conan/profiles/${CONAN_PROFILE} -of _build
```

**What Conan does here:**
1. Reads `conanfile.py` (the recipe at repo root)
2. Downloads the QNX compiler toolchain (`qnx_build_tools_arm/8.0.2...`)
3. Downloads VRTE SDK (`prp-class1-sdk-package-conan2/23.3.0`)
4. Downloads VRTE target libraries (`prp-class1-target-package-conan2/23.3.0`)
5. Downloads VRTEB tools (`vrteb-conan2/r26-01`)
6. Downloads MCU binaries (from `mcu_bin_versions.json` for the customer)
7. Generates setup scripts in `_build/`:
   - `_build/qnxsdp_setup.sh` → sets QNX_TOOLCHAIN_PATH, sources QNX env
   - `_build/vrte_setup.sh` → sets VRTE_SDK_PATH, VRTE_TOOL_ROOT, VRTE_TARGET_ROOT
   - `_build/mcu_bin_setup.sh` → sets paths to MCU binary packages

Then sources these scripts to load environment variables:
```bash
source _build/qnxsdp_setup.sh    ← Now QNX compiler is on PATH
source _build/vrte_setup.sh       ← Now VRTE paths are available
```

### Step 5: Build Info Generation

```
build/build.sh calls:
  → buildinfo()                     [defined in build/build.sh]
    → tools-bosch-shared/buildinfo/gen_buildinfo.sh   ← Generate build metadata
    → tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_MODE ...
    → tools-bosch-shared/buildinfo/buildinfo.sh add CUSTOMER ...
    → tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_TYPE ...
    → ... (records version info, customer, tags for traceability)
```

### Step 6: Source main_build.sh & Call main_setup()

```
build/build.sh calls:
  → source build/core/main_build.sh ${CUSTOMER} ${PROJECT_VARIANT}
  → main_setup()
    → main_build_variables_init()    ← Set ROOT_CUSTOMER_PATH
    → source build/core/platform_build.sh
    → platform_setup()              ← ★ THIS IS WHERE THE SDK IS CONFIGURED
```

### Step 7: `platform_setup()` — Configure the Horizon SDK

**File**: `build/core/platform_build.sh`

This is a crucial step. Here's what happens:

```bash
# 1. Navigate to the Horizon SDK directory
cd chipcode/j6b_sdk/

# 2. Select board configuration based on BUILD_TYPE and DV_VARIANT
#    This uses the Kconfig system (like Linux kernel menuconfig)
make CHIP_DIR=j6 j6b_mpc4_debug_defconfig
#    (or j6b_mpc4_release_defconfig, or j6b_mpc4_dvt_debug_defconfig)

# 3. Enable QTD (QNX Trusted Domain)
sed -i '/^export QTD_ENABLE=.*/c\export QTD_ENABLE="yes"' out/.config

# 4. Source the environment setup — THIS LOADS EVERYTHING
source envsetup.sh full
```

**What `envsetup.sh full` does inside `chipcode/j6b_sdk/`:**
- Reads `out/.config` (board configuration)
- Sets up QNX toolchain paths (`QNX_HOST`, `QNX_TARGET`)
- Configures Python paths for build tools
- Sets up secure tool paths
- Configures ccache (compiler cache for faster rebuilds)
- Exports 50+ environment variables needed by the build system

Then `platform_setup()` creates `tmp_environment_variables.sh` with:
```bash
export ROOT_PROJECT_PATH=...
export ROOT_CUSTOMER_PATH=...
export RB_BUILD_TYPE=debug
export RB_CUSTOMER_NAME=ppj_fvg4
export PROJECT_VARIANT=...
export RB_TARGET_ARCHITECTURE=aarch64
export VRTEB_SDK_COMPILER_HOME1=... (ARM GCC toolchain path)
export RB_VRTE_6I_SDK_QNX8_HOME=... (QNX base path)
```

### Step 8: `main_build()` — Execute the Actual Build

```
build/build.sh calls:
  → main_build()                     [defined in main_build.sh]
    → platform_build "build" "all" "${project_variant}"
                                     [defined in platform_build.sh]
```

### Step 9: `platform_build()` — The Heart of Compilation

**File**: `build/core/platform_build.sh`

When `action="build"` and `modulename="all"`:

```bash
# 1. Copy MCU/RPU firmware binaries into the SDK image directory
source build/core/copy_rpu_bin.sh "$project_variant"
copy_rpu_bin
# This copies .bin files from mcubin/ (or Conan packages) into
# chipcode/j6b_sdk/hbbin/mcubin/mcu_product_debug/

# 2. Build ALL modules + VRTE
$HR_TOP_DIR/build.sh allwithvrte
# This calls chipcode/j6b_sdk/build.sh which calls
# build_tools/hobot_tools/core/build.sh → eventually calls
# boschadpter/scripts/extbuild.sh → build_allwithvrte()
# Which triggers parallel compilation of all modules via paral_build.py

# 3. Build recovery image
build.sh img recovery
# Creates a fallback image for OTA recovery scenarios

# 4. Install debug symbols
$HR_TOP_DIR/build.sh installsymbols
# Copies .sym files for post-mortem debugging
```

**What `build.sh allwithvrte` actually compiles (simplified):**

```
┌─────────────────────────────────────────────────────────┐
│  paral_build.py build all                               │
│  (Parallel build of all configured modules)             │
├─────────────────────────────────────────────────────────┤
│                                                         │
│  1. QNX BSP components (kernel modules, drivers)        │
│  2. Horizon hardware libs (camera, BPU, VDSP, etc.)    │
│  3. Horizon runtime libs (hbre/*)                       │
│  4. VRTE middleware (configured via boschadpter/vrte)   │
│  5. Bosch applications:                                 │
│     - diag_app (diagnostic services)                    │
│     - ota_app (over-the-air updates)                    │
│     - persistency_manager                               │
│     - security components (firewall, KMS, QTD)          │
│     - aracom_gw (AUTOSAR communication gateway)         │
│  6. Customer-specific configurations from customers/    │
│  7. Generate filesystem images (ext4, GPT partitions)   │
│  8. Package into flashable images                       │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

### Step 10: `post_build()` — OTA Package Generation

```
build/build.sh calls:
  → post_build()                     [defined in build/build.sh]
    → copies GPT config to ota_tools/
    → if BUILD_HR_OTAPKG != false:
        → build_hr_ota_package "$BUILD_HR_OTAPKG"
          → calls ota_tools/ota_pack_tool.sh
          → generates OTA update packages (full, sys, asw, bsw, mcu, etc.)
```

### Build Output

After a successful build, the output is in `chipcode/j6b_sdk/out/`:
```
chipcode/j6b_sdk/out/
├── images/                    ← Flashable images
│   ├── system.img             ← Main system partition
│   ├── recovery.img           ← Recovery partition
│   ├── boot.img               ← Boot image
│   ├── gpt.json               ← Partition table definition
│   └── ota_tools/             ← OTA packages
├── modules/                   ← Compiled modules
├── symbols/                   ← Debug symbols
└── .config                    ← Board configuration used
```

---

## 5. Build Flow Diagram

```
Developer runs: ./build.sh -P ppj_fvg4 -t debug -m all
                     │
                     ▼
        ┌─────────────────────────┐
        │  build/build.sh         │  (1) Entry point
        │  - Parse CLI arguments  │
        │  - Set defaults         │
        └────────────┬────────────┘
                     │
                     ▼
        ┌─────────────────────────┐
        │  early_common_init.sh   │  (2) Initialize variables
        │  - Set ROOT paths       │      Validate customer
        │  - check_parameter_valid│
        └────────────┬────────────┘
                     │
                     ▼
        ┌─────────────────────────┐
        │  setup_conan()          │  (3) Download dependencies
        │  conanfile.py +         │      via Conan pkg manager
        │  conan profiles         │
        │  ─────────────────      │
        │  Downloads:             │
        │  • QNX 8.0 compiler     │
        │  • VRTE SDK + target    │
        │  • MCU firmware bins    │
        │  Generates:             │
        │  • qnxsdp_setup.sh     │
        │  • vrte_setup.sh        │
        │  • mcu_bin_setup.sh     │
        └────────────┬────────────┘
                     │
                     ▼
        ┌─────────────────────────┐
        │  buildinfo()            │  (4) Record build metadata
        │  gen_buildinfo.sh       │
        └────────────┬────────────┘
                     │
                     ▼
        ┌─────────────────────────┐
        │  main_build.sh          │  (5) Orchestrator
        │  → main_setup()         │
        └────────────┬────────────┘
                     │
                     ▼
        ┌─────────────────────────┐
        │  platform_build.sh      │  (6) Configure Horizon SDK
        │  → platform_setup()     │
        │  ───────────────────    │
        │  cd chipcode/j6b_sdk    │
        │  make j6b_mpc4_*_defconfig │
        │  source envsetup.sh full│
        │  Export env variables   │
        └────────────┬────────────┘
                     │
                     ▼
        ┌─────────────────────────┐
        │  platform_build.sh      │  (7) Execute build
        │  → platform_build()     │
        └────────────┬────────────┘
                     │
          ┌──────────┼──────────────────┐
          ▼          ▼                  ▼
    ┌──────────┐ ┌────────────────┐ ┌────────────┐
    │copy_rpu_ │ │build.sh        │ │build.sh    │
    │bin.sh    │ │allwithvrte     │ │img recovery│
    │          │ │                │ │            │
    │Copies MCU│ │                │ │Creates     │
    │firmware  │ │                │ │recovery    │
    │into SDK  │ │                │ │image       │
    └──────────┘ └───────┬────────┘ └────────────┘
                         │
                         ▼
              ┌──────────────────────┐
              │ boschadpter/scripts/ │
              │ extbuild.sh          │  (8) VRTE integration
              │ → build_allwithvrte()│
              │ → configure VRTE env │
              │ → paral_build.py     │
              │   build all          │
              └──────────┬───────────┘
                         │
          ┌──────────────┼──────────────────┐
          │              │                  │
          ▼              ▼                  ▼
    ┌──────────┐  ┌──────────────┐  ┌──────────────┐
    │ BSP &    │  │ System Apps  │  │ Filesystem   │
    │ Drivers  │  │ (diag, ota,  │  │ Image Gen    │
    │ (QNX     │  │ persist,     │  │ (ext4, GPT)  │
    │ camera,  │  │ security)    │  │              │
    │ ethernet)│  │              │  │              │
    └──────────┘  └──────────────┘  └──────────────┘
                         │
                         ▼
              ┌──────────────────────┐
              │  post_build()        │  (9) OTA package
              │  ota_pack_tool.sh    │      generation
              │  (full/sys/asw/bsw/  │
              │   mcu/dataset)       │
              └──────────────────────┘
                         │
                         ▼
              ┌──────────────────────┐
              │  BUILD COMPLETE      │
              │  Output in:          │
              │  chipcode/j6b_sdk/   │
              │    out/images/       │
              └──────────────────────┘
```

---

## 6. How Each File Calls the Next File

Here is the **exact call chain** showing which file calls which:

```
./build.sh (symlink)
  │
  └──→ build/build.sh
        │
        ├── source build/core/early_common_init.sh
        │     ├── init_early_variables()        → sets ROOT_CUSTOMERS_PATH
        │     ├── initialize_parameters()       → sets all default values
        │     └── check_parameter_valid()       → validates CUSTOMER exists
        │           └── check_customers_valid() → checks customers/ folder
        │
        ├── setup_conan()   [defined in build/build.sh]
        │     ├── set_conan_profile()
        │     │     └── selects tools/conan/profiles/{profile}
        │     ├── conan install . -pr:h ...
        │     │     └── conanfile.py
        │     │           ├── requirements()     → declares package dependencies
        │     │           ├── build_requirements() → test dependencies (gtest)
        │     │           └── generate()         → creates setup shell scripts
        │     │                 ├── writes → _build/qnxsdp_setup.sh
        │     │                 ├── writes → _build/vrte_setup.sh
        │     │                 └── writes → _build/mcu_bin_setup.sh
        │     ├── source _build/qnxsdp_setup.sh  → QNX env ready
        │     └── source _build/vrte_setup.sh     → VRTE env ready
        │
        ├── buildinfo()  [defined in build/build.sh]
        │     ├── tools-bosch-shared/buildinfo/gen_buildinfo.sh
        │     └── tools-bosch-shared/buildinfo/buildinfo.sh add ...
        │
        ├── source build/core/main_build.sh ${CUSTOMER} ${PROJECT_VARIANT}
        │
        ├── main_setup()  [defined in main_build.sh]
        │     ├── main_build_variables_init()
        │     │     └── sets ROOT_CUSTOMER_PATH = customers/{CUSTOMER}
        │     ├── source build/core/platform_build.sh
        │     └── platform_setup()  [defined in platform_build.sh]
        │           ├── cd chipcode/j6b_sdk/
        │           ├── make CHIP_DIR=j6 j6b_mpc4_debug_defconfig
        │           │     └── chipcode/j6b_sdk/Makefile
        │           │           └── build_tools/kbuild_tools/Makefile
        │           │                 └── Loads Kconfig, generates out/.config
        │           ├── source envsetup.sh full
        │           │     └── chipcode/j6b_sdk/envsetup.sh
        │           │           └── build_tools/hobot_tools/core/envsetup.sh
        │           │                 └── Reads out/.config
        │           │                 └── Sets QNX paths, toolchain, python
        │           └── writes → out/tmp_environment_variables.sh
        │
        ├── main_build()  [defined in main_build.sh]
        │     └── platform_build("build", "all", project_variant)
        │           │                             [defined in platform_build.sh]
        │           ├── source build/core/copy_rpu_bin.sh "$project_variant"
        │           │     ├── source ../../_build/mcu_bin_setup.sh
        │           │     └── copy_rpu_bin()
        │           │           └── copies mcubin/{customer}/*.bin
        │           │               → chipcode/j6b_sdk/hbbin/mcubin/
        │           │
        │           ├── $HR_TOP_DIR/build.sh allwithvrte
        │           │     └── chipcode/j6b_sdk/build.sh
        │           │           └── build_tools/hobot_tools/core/build.sh
        │           │                 └── boschadpter/scripts/extbuild.sh
        │           │                       ├── configure_vrte_environment()
        │           │                       │     └── sets VRTE paths, copies configs
        │           │                       └── build_allwithvrte()
        │           │                             └── paral_build.py build all
        │           │                                   └── Parallel compilation of
        │           │                                       ALL configured modules
        │           │
        │           ├── build.sh img recovery
        │           │     └── Creates recovery filesystem image
        │           │
        │           └── $HR_TOP_DIR/build.sh installsymbols
        │                 └── boschadpter/scripts/install_symbol_files.sh
        │
        └── post_build()  [defined in build/build.sh]
              ├── copies GPT config to ota_tools/
              └── build_hr_ota_package()  (if OTA requested)
                    └── ota_tools/ota_pack_tool.sh
                          └── Creates OTA update packages
```

---

## 7. Customer Variants Explained

Each car manufacturer needs the camera to work differently. The `customers/{customer}/` folder controls:

### Configuration Files Per Customer

| File/Folder | Purpose | Example |
|-------------|---------|---------|
| `macros.cmake` | Build target and defines | `set(TARGET "QNX")`, `add_definitions(-DVRTE_R2408)` |
| `vrte_cfg/` | VRTE middleware configuration | Service discovery, communication setup |
| `aracom_gw/` | AUTOSAR communication gateway settings | Network topology, signal routing |
| `diag/` | Diagnostic service configuration | Which UDS services to support |
| `ota/` | OTA update behavior | Update strategies, partition schemes |
| `keys/` | Security keys | Public keys for secure boot verification |
| `security/firewall/` | Firewall rules | Which network ports/services are allowed |

### Hardware Variants

For some customers (like Nissan), there are multiple hardware configurations:

```
cpj_nissan/
├── l21c      ← Nissan variant L21C (1-box hardware)
├── pk2c      ← Nissan variant PK2C (1-box hardware, different PCB)
└── l42p      ← Nissan variant L42P (2-box hardware)
    ├── l42p_2b        ← 2-box base
    ├── l42p_2bb_b2    ← 2-box type B2
    └── l42p_2bb_b2_svc ← 2-box B2 service variant
```

"1-box" = camera + processor in one physical unit.  
"2-box" = camera and processor in separate physical units connected by cable.

---

## 8. Detailed Component Descriptions

### 8.1 `system/diag_app/` — Diagnostic Application

**What it does**: When a mechanic plugs a diagnostic tool into the car's OBD-II port, this application handles the requests. It speaks the **UDS** (Unified Diagnostic Services) protocol.

Key diagnostic services implemented:
| SID (Service ID) | Name | What It Does |
|-------------------|------|-------------|
| 0x11 | ECU Reset | Reboots the camera ECU |
| 0x14 | Clear DTCs | Clears stored error codes |
| 0x19 | Read DTCs | Reads stored fault/error codes |
| 0x27 | Security Access | Authentication for protected operations |
| 0x28 | Communication Control | Enable/disable certain communications |
| 0x85 | Control DTC Setting | Turn DTC recording on/off |

**Build**: Uses CMake, links against AUTOSAR `ara::diag` API from VRTE.

### 8.2 `system/ota_app/` — Over-The-Air Update Application

**What it does**: Manages software updates delivered wirelessly to the car. This is how the camera gets firmware updates without visiting a service center.

Features:
- Full system update (replace everything)
- Partial updates (ASW = Application Software, BSW = Base Software)
- MCU firmware updates
- **Rollback support** — if update fails, revert to previous version
- **Recovery mode** — emergency recovery if main system is corrupted
- Supports differential (delta) updates to minimize download size

Uses the POCO C++ library for HTTP/networking and JSON parsing.

### 8.3 `system/persistency_manager/` — Data Persistence Service

**What it does**: Saves data that must survive reboots — calibration data, learned parameters, accumulated error counts. Uses the AUTOSAR `ara::per` persistent storage API.

Think of it as a key-value database that writes to eMMC flash storage.

### 8.4 `system/aracom_gw/` — AUTOSAR Communication Gateway

**What it does**: The bridge between different communication buses in the car. Routes messages between:
- Ethernet (within the camera system)
- CAN bus (classic car network for connecting to other ECUs)
- Some/IP (AUTOSAR service-oriented communication)

### 8.5 `system/security/` — Security Framework

| Component | What It Does |
|-----------|-------------|
| `firewall/` | Network packet filtering rules — blocks unauthorized access to camera services |
| `kms/` | Key Management System — stores and manages cryptographic keys securely |
| `qtd/` | QNX Trusted Domain — hardware-backed secure execution environment |
| `keyinjection/` | Injects unique keys into each camera during manufacturing |
| `keyimage/` | Creates signed key images for secure boot verification |
| `security_policy/` | Defines what each software component is allowed to do (like SELinux policies) |

### 8.6 `chipcode/j6b_sdk/hardware/` — Hardware Drivers

| Component | What It Does |
|-----------|-------------|
| `camsys/` | Camera pipeline: sensor → MIPI interface → ISP (image processing) → output frames |
| `bpu/` | Controls the AI accelerator for running neural networks (pedestrian detection, etc.) |
| `vdsp/` | Controls the vector DSP for high-speed math operations on image data |
| `basesys-qnx/` | Core QNX system services (process management, timers) |
| `minsys-qnx/` | Minimal QNX system (for early boot before full system starts) |
| `osal/` | OS Abstraction Layer — so code can run on QNX or Linux without changes |

### 8.7 `boschadpter/` — The Adapter Layer

This is the "glue" between the Horizon Robotics SDK and Bosch's software:

```
Horizon SDK (Chinese supplier)  ←→  boschadpter/  ←→  Bosch Applications
(build system, drivers, tools)       (adapter)        (diag, OTA, security)
```

Key files:
- `extbuild.sh` — Adds Bosch-specific build steps (VRTE integration) to the Horizon build system
- `install_symbol_files.sh` — Copies debug symbols for crash analysis
- `packages/vrte/` — Integrates the VRTE middleware into the Horizon build

### 8.8 MCU Binaries (`mcubin/`)

The MCU (Microcontroller Unit) runs separate firmware that is NOT built in this repo. It's built in a different project and the compiled `.bin` files are stored here (or downloaded from Conan).

Binary types:
| Binary | What It Is |
|--------|-----------|
| `*_app_1b.bin` | MCU application for 1-box hardware |
| `*_app_2b.bin` | MCU application for 2-box hardware |
| `*_app_1bb_b2.bin` | MCU application for 1-box B2 hardware revision |
| `*_app_2bb_b2.bin` | MCU application for 2-box B2 hardware revision |
| `*_sbl.bin` | Secondary Boot Loader (runs before main MCU app) |
| `*_app_recovery.bin` | Recovery MCU application |
| `sbl.pkg` | Signed SBL package |

---

## 9. Common Build Commands

### Full System Build
```bash
# Build everything for FVG4 platform in debug mode
./build.sh -P ppj_fvg4 -t debug -m all

# Build for Nissan customer in release mode
./build.sh -P cpj_nissan -t release -m all -v l21c

# Build DV (Design Verification) variant
./build.sh -P ppj_fvg4 -t debug -m all -d true

# Build series/production variant
./build.sh -P ppj_fvg4 -t release -m all -b true
```

### Build Specific Module Only
```bash
# Build only the OTA application
./build.sh -P ppj_fvg4 -t debug -m ota_app

# Compile all modules without creating images
./build.sh -P ppj_fvg4 -t debug -m all -M true
```

### Clean Build
```bash
# Clean everything and rebuild
./build.sh -P ppj_fvg4 -t debug -m all -c
```

### OTA Package Generation
```bash
# Build + create full OTA package
./build.sh -P ppj_fvg4 -t debug -m all -O full

# Build + create MCU-only OTA package
./build.sh -P ppj_fvg4 -t debug -m all -O mcu

# Other OTA types: full, sys, full_signed, sys_signed, asw, bsw, asw_bsw, dataset, mcu, mcu_signed
```

### Unit Tests
```bash
# Run unit tests
cd unittest
./do_build_unitest.sh -t debug -a x86_64 -P ppj_fvg4
```

### List All Build Modules
```bash
./build.sh -P ppj_fvg4 -l
```

---

## 10. Glossary of Terms

| Term | Full Form | Meaning |
|------|-----------|---------|
| **MPC4** | Multipurpose Camera 4 | Bosch's 4th generation camera for ADAS |
| **MPU** | Main Processing Unit | The main application processor (Horizon J6B) |
| **MCU** | Microcontroller Unit | Small real-time processor for safety tasks |
| **RPU** | Remote Processing Unit | Same as MCU in this context |
| **BPU** | Brain Processing Unit | AI/neural network accelerator on J6B chip |
| **VDSP** | Vector Digital Signal Processor | Math coprocessor for image processing |
| **ISP** | Image Signal Processor | Converts raw camera data to usable images |
| **QNX** | QNX (not an acronym) | Real-time OS by BlackBerry, used in safety-critical systems |
| **RTOS** | Real-Time Operating System | OS that guarantees response times |
| **BSP** | Board Support Package | Drivers & config that make an OS work on specific hardware |
| **AUTOSAR** | AUTomotive Open System ARchitecture | Standard framework for automotive software |
| **VRTE** | Vector RunTime Environment | Bosch/Vector's AUTOSAR implementation |
| **VRTEB** | VRTE Build | Build tools for VRTE |
| **UDS** | Unified Diagnostic Services | Protocol for car diagnostics (ISO 14229) |
| **DTC** | Diagnostic Trouble Code | Error codes stored when something goes wrong |
| **OTA** | Over-The-Air | Wireless software update mechanism |
| **OBD-II** | On-Board Diagnostics II | Physical port where mechanics plug in diagnostic tools |
| **eMMC** | embedded MultiMediaCard | Built-in flash storage (like an SSD for embedded) |
| **ADAS** | Advanced Driver Assistance Systems | Camera-based safety features (lane keep, AEB, etc.) |
| **SBL** | Secondary Boot Loader | Small program that runs before the main firmware |
| **AVB** | Android Verified Boot | Secure boot verification (ensures firmware isn't tampered) |
| **KMS** | Key Management System | Manages cryptographic keys securely |
| **QTD** | QNX Trusted Domain | Hardware security environment on QNX |
| **OP-TEE** | Open Portable Trusted Execution Environment | Secure OS running alongside QNX |
| **GPT** | GUID Partition Table | Disk partition layout format |
| **ext4** | Fourth Extended Filesystem | Linux/QNX filesystem format |
| **CAN** | Controller Area Network | Classic car communication bus |
| **SOME/IP** | Scalable service-Oriented MiddlewarE over IP | Car Ethernet communication protocol |
| **Conan** | (name) | C/C++ package manager (like npm/pip for C++) |
| **CMake** | Cross-platform Make | Build system generator (generates Makefiles) |
| **ccache** | Compiler Cache | Caches compilation results for faster rebuilds |
| **Kconfig** | Kernel Configuration | Linux-style menu configuration system |
| **defconfig** | Default Configuration | Predefined board configuration file |
| **aarch64** | ARM Architecture 64-bit | The ARM 64-bit CPU architecture |
| **DV** | Design Verification | Testing phase to verify hardware design works |
| **PV** | Production Verification | Testing phase before mass production |
| **CI/CD** | Continuous Integration/Delivery | Automated build & test pipeline |
| **SCA** | Static Code Analysis | Automated code quality checking without running code |
| **Coverity** | (tool name) | Commercial static analysis tool by Synopsys |
| **QAC** | Quality Assurance for C/C++ | Automotive static analysis tool |
| **1-box / 2-box** | Hardware form factor | Camera+processor together vs separate units |
| **HR** | Horizon Robotics | Chinese AI chip company, maker of J6B processor |
| **J6B** | (chip name) | Horizon Robotics J6B SoC used in MPC4 |
| **MIPI** | Mobile Industry Processor Interface | High-speed camera connection standard |
| **Kconfig** | Kernel Configuration | Text-based hardware configuration system (like a menu) |
| **ra6 / rabbit** | (internal names) | Bosch's CMake/Conan build framework |
| **UTAC** | Unit Test Automation Cockpit | Bosch's test automation platform |
| **PDX** | Partition Definition Export | Tool to export partition layouts |

---

## Appendix A: File Extension Quick Reference

| Extension | What It Is |
|-----------|-----------|
| `.sh` | Bash shell script |
| `.py` | Python script |
| `.cmake` | CMake script |
| `.mk` | Makefile include file |
| `.bin` | Binary firmware file |
| `.pkg` | Signed firmware package |
| `.patch` | Code diff/patch file |
| `.rst` | reStructuredText (documentation format, like Markdown) |
| `.json` | JSON configuration/data file |
| `.yml` / `.yaml` | YAML configuration file |
| `.groovy` | Groovy script (used for Jenkins CI/CD pipelines) |
| `.xslt` | XML transformation (used for test report formatting) |

## Appendix B: Which Tools Are For What

| Need | Tool/Folder |
|------|-------------|
| Build the entire firmware | `./build.sh` |
| Start Docker dev environment | `docker compose run --rm dev-env` |
| Run unit tests | `unittest/do_build_unitest.sh` |
| Generate documentation | CMake with `RA6_ENABLE_DOXYGEN=ON` |
| Manage dependencies | `conanfile.py` + `tools/conan/profiles/` |
| Static code analysis | `tools-bosch-proprietary/sca_tools/` |
| Check code coverage | `built-in_quality/coverage/` |
| Integration tests | `tools/sw_int_test/` |
| Create OTA packages | `build_tools/hobot_tools/ota_tools/` |
| Security signing | `build_tools/hobot_tools/secure_tools/` |
| JIRA integration | `tools-bosch-proprietary/ticket/` + `tool_api/` |
| Jenkins CI/CD | `tools-bosch-proprietary/daily/` |

---

> **Note**: This document was auto-generated by analyzing the repository structure and build scripts. Some internal details may vary based on the specific branch or SDK version being used.
