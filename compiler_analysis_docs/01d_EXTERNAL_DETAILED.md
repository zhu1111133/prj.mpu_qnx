# External Libraries Sub-module - Detailed Compiler Analysis

**Path:** `chipcode/j6b_sdk/external/`  
**Build System:** QNX build system with qcc  
**Purpose:** Third-party libraries compiled for QNX target  

## Compiler Configuration

### QNX Toolchain Setup
```bash
# QNX compiler command
/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/host/linux/x86_64/usr/bin/qcc

# Target specification
-Vgcc_ntoaarch64

# Architecture
-EL  # Little endian
```

### Real Build Commands (from logs)
From build logs:
(`chipcode/j6b_sdk/out/debug-qnx-64/log/20250822-10-18/hbbin/external.log`)
(`chipcode/j6b_sdk/out/debug-qnx-64/log/20250822-10-18/hbbin/liblog/liblog.log`)

#### CJSON Library Build
```bash
# Compilation flags
qcc -Vgcc_ntoaarch64 -c -O2 -Wc,-Wall
-DCONFIG_ARCH_HOBOT_SOC_SIGIB=y
-DNDEBUG
-shared
-DVARIANT_so -DVARIANT_le -DBUILDENV_qss

# Include paths
-I/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx/usr/include

# Linking
qcc -Vgcc_ntoaarch64 -Wl,--no-keep-memory -shared
-Wl,-hlibccjson.so.1
-L/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx/aarch64le/lib
-L/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib
-Wl,--rpath-link,/home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx/aarch64le/lib
```

#### Archive Creation
```bash
qcc -Vgcc_ntoaarch64 -a libccjsonS.a cJSON.o -EL
```

## Build Outputs
- `libccjson.so` - Shared library
- `libccjsonS.a` - Static archive

## Key Findings
- **QNX-specific toolchain:** Uses `qcc` wrapper instead of direct GCC
- **Shared library focus:** Built for dynamic linking in QNX
- **Optimization level:** O2 for release builds
- **Platform defines:** QNX and architecture-specific defines
- **Library variants:** Both shared (.so) and static (.a) versions
