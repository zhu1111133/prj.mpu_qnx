# Build Infrastructure Module - Compiler Analysis

**Module Path:** `build/`  
**Build Systems:** Kbuild + CMake + Conan  
**Purpose:** Build system coordination and toolchain management  

## Module Overview

Build Infrastructure coordinates compilation across the entire project:

### Sub-modules
1. **Core Build System** - Main build orchestration (Kbuild)
2. **Customer Integration** - Vehicle-specific build configurations
3. **Toolchain Management** - Cross-compilation setup
4. **Package Generation** - Image and update package creation
5. **SDK Packaging** - Development SDK creation

## Overall Build Configuration

**Master Build Script:** `./build.sh -P ppj_fvg4`  
**Core Makefile:** `build/core/Makefile`  
**Target Platform:** QNX on ARM64  

### Core Build Settings
```makefile
# Basic compiler flags
CFLAGS = -Wall
CXXFLAGS = -Wall

# Debug/Release modes
ifeq ($(BUILD_TYPE), debug)
    CFLAGS += -g -O0
    CXXFLAGS += -g -O0
else
    CFLAGS += -O3
    CXXFLAGS += -O3
endif

# Library types
CFLAGS_DYNAMIC = -fPIC -shared
CFLAGS_STATIC = -rcs

# Cross compilation
CC = ${CROSS_COMPILE}gcc
```

## Build Process Flow

### 1. Environment Setup
```bash
# Initialize build environment
source ${ROOT_BUILD_PATH}/core/early_common_init.sh
```

### 2. Customer Platform Setup
```bash
# Load customer-specific configuration
source $ROOT_CUSTOMER_PATH/scripts/platform_build.sh
platform_setup
```

### 3. Module Compilation
- **J6B SDK Core:** ARM GNU Toolchain
- **AUTOSAR Modules:** QNX + CMake + Conan
- **System Services:** QNX + CMake

### 4. Package Generation
- System images
- OTA update packages
- Development SDK archives

## Toolchain Coordination

### ARM GNU Toolchain (J6B SDK)
```bash
export CROSS_COMPILE=aarch64-none-linux-gnu-
```

### QNX Toolchain (AUTOSAR/System)
```bash
export QNX_HOST=/path/to/qnx800/host/linux/x86_64
export QNX_TARGET=/path/to/qnx800/target/qnx
```

## Customer-Specific Configuration

**Customer:** PPJ FVG4  
**Configuration Path:** `customers/ppj_fvg4/`  
**Platform Script:** `customers/ppj_fvg4/scripts/platform_build.sh`  

## Detailed Sub-module Documentation

- [04b_TOOLCHAIN_DETAILED.md](04b_TOOLCHAIN_DETAILED.md) - Toolchain management and configuration details
