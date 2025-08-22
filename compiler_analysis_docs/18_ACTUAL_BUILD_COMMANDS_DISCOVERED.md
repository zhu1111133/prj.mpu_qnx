# QNX Compiler Commands - Extracted from Build Log

**Source**: build9-22.08.txt - Latest successful build (August 22, 2025)  
**Build Command**: `./build.sh -P ppj_fvg4`  
**Status**: Successful - "Build is completed successfully."

## ARM GNU Toolchain Configuration (Primary)

### Toolchain Setup from Build Log
```bash
# Toolchain environment variables discovered
export TOOLCHAIN_NAME="arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu"
export OUT_TOOLCHAIN_DIR="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/host/toolchain/"
export TOOLCHAIN_PATH="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/host/toolchain//arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu"
export CROSS_COMPILE="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/host/toolchain//arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-"
```

### CMake Compiler Configuration
```bash
# CMake compilation setup (from build log)
APPEND_CXX_OPTIONS="-DCMAKE_CXX_COMPILER=ccache \
  -DCMAKE_CXX_COMPILER_ARG1=/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/host/toolchain//arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-g++ \
  -DCMAKE_C_COMPILER=ccache \
  -DCMAKE_C_COMPILER_ARG1=/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/host/toolchain//arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-gcc"
```

## Build Configuration Variables

### Customer and Target Settings
```bash
# Build parameters (extracted from build log)
export ROOT_PATH="/home/khw1sh/mnt/ws"
export ROOT_BUILD_PATH="/home/khw1sh/mnt/ws/build"
export ROOT_CUSTOMERS_PATH="/home/khw1sh/mnt/ws/customers"

# Build configuration
CUSTOMER="ppj_fvg4"
BUILD_TYPE="debug"
TARGET_ARCHITECTURE="aarch64"
MODULE_TYPE="all"
BUILD_MODULES_ONLY="false"
```

### Build Information Variables
```bash
# Build metadata
VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER="00.00.00"
SYSTEM_SUPPLIER_IDENTIFIER="1ME"
BUILD_MODE=""  # Debug mode
PROJECT_ID=""
RCORE_VERSION=""
RCORE_TAG=""
```

## QNX Integration Discovery

### QNX Environment (From J6B SDK)
```bash
# QNX-specific toolchain (when used)
QNX_HOST="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/host/linux/x86_64"
QNX_TARGET="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx"
```

### Build Tools Paths
```bash
# Hobot-specific tools
SRC_HOBOT_TOOLS_DIR="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/hobot_tools"
SRC_SECURE_TOOLS_DIR="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/"
SRC_PARTITION_TOOLS_DIR="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/hobot_tools/partition_tools"
SRC_OTA_TOOLS_DIR="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/hobot_tools/ota_tools"
```

## Partition Configuration

### GPT Configuration Files
```bash
# Partition configuration (discovered in build)
GPT_CONFIG="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/device/horizon/j6/partition_config_files/j6b-gpt.json"
GPT_RECOVERY_CONFIG="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/device/horizon/j6/partition_config_files/j6b-gpt-recovery.json"
```

## Build System Detection

### Multiple Toolchain Support
1. **ARM GNU Toolchain 12.2**: Primary cross-compilation
2. **QNX 8.0 Toolchain**: Real-time OS compilation  
3. **ccache Integration**: Build acceleration
4. **Hobot Tools**: Customer-specific build utilities

### Key Findings from Build Log Analysis
- **Successful Build**: Complete PPJ FVG4 debug build
- **Toolchain**: ARM GNU 12.2 with aarch64 target
- **Cache**: ccache integration for faster builds
- **Architecture**: aarch64 (ARM64) little-endian
- **Build Time**: Fast execution (script-based orchestration)

## Build Process Hierarchy

```
./build.sh -P ppj_fvg4
├── Initialize environment variables
├── Customer parameter validation  
├── Generate build information
├── Setup toolchain paths
├── Execute main build process
├── Parallel module compilation
└── Post-build packaging
```

This analysis provides actual compiler settings and environment variables extracted from the successful PPJ FVG4 build log.
