# How to Generate Bazel BUILD Files for External Libraries

This document describes how the Bazel BUILD files were generated for each external library
using the `tools/make2bazel.py` script.

## Commands Used Per Library

### cjson
- **Method**: Static Makefile parsing
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/cjson -w /home/<ntid>/mnt/ws --overwrite
  ```
- **Build verification**:
  ```bash
  bazel build //chipcode/j6b_sdk/external/cjson:all --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
  ```

### hpatchz
- **Method**: Static Makefile parsing (script follows `make -C builds/android_ndk_jni_mk/` delegation)
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/hpatchz -w /home/<ntid>/mnt/ws --overwrite
  ```
- **Build verification**:
  ```bash
  bazel build //chipcode/j6b_sdk/external/hpatchz:all --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
  ```

### jsoncpp
- **Method**: Static Makefile parsing
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/jsoncpp -w /home/<ntid>/mnt/ws --overwrite
  ```
- **Build verification**:
  ```bash
  bazel build //chipcode/j6b_sdk/external/jsoncpp:all --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
  ```

### liblog
- **Method**: Build log parsing
- **Log file**: `chipcode/j6b_sdk/out/debug-qnx-64/log/20260428-11-20/chipcode/j6b_sdk/external/liblog/liblog.log`
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/liblog \
      --build-log chipcode/j6b_sdk/out/debug-qnx-64/log/20260428-11-20/chipcode/j6b_sdk/external/liblog/liblog.log \
      -w /home/<ntid>/mnt/ws --overwrite
  ```
- **Build verification**:
  ```bash
  bazel build //chipcode/j6b_sdk/external/liblog:all --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
  ```

### minizip
- **Method**: Static Makefile parsing
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/minizip -w /home/<ntid>/mnt/ws --overwrite
  ```
- **Build verification**:
  ```bash
  bazel build //chipcode/j6b_sdk/external/minizip:all --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
  ```

### optee_client (3 sub-libraries)

The parent `optee_client/` directory uses a delegating Makefile (`recurse.mk`) and cannot be
processed directly. Each sub-library must be processed individually.

**Not built in production** (skipped): `libseteec/`, `libteeacl/`

#### optee_client/libckteec
- **Method**: Static Makefile parsing
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/optee_client/libckteec -w /home/<ntid>/mnt/ws --overwrite
  ```

#### optee_client/libteec
- **Method**: Static Makefile parsing
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/optee_client/libteec -w /home/<ntid>/mnt/ws --overwrite
  ```

#### optee_client/tee-supplicant
- **Method**: Static Makefile parsing
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/optee_client/tee-supplicant -w /home/<ntid>/mnt/ws --overwrite
  ```

#### Build verification (all 3):
```bash
bazel build //chipcode/j6b_sdk/external/optee_client/libckteec:all \
    //chipcode/j6b_sdk/external/optee_client/libteec:all \
    //chipcode/j6b_sdk/external/optee_client/tee-supplicant:all \
    --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
```

### qnx_tools/devmem
- **Method**: Build log parsing
- **Log file**: `chipcode/j6b_sdk/out/debug-qnx-64/log/20260428-11-20/chipcode/j6b_sdk/external/qnx_tools/devmem/devmem.log`
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/qnx_tools/devmem \
      --build-log chipcode/j6b_sdk/out/debug-qnx-64/log/20260428-11-20/chipcode/j6b_sdk/external/qnx_tools/devmem/devmem.log \
      -w /home/<ntid>/mnt/ws --overwrite
  ```
- **Build verification**:
  ```bash
  bazel build //chipcode/j6b_sdk/external/qnx_tools/devmem:all --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
  ```

### qnx_tools/mem-dumper
- **Method**: Build log parsing
- **Log file**: `chipcode/j6b_sdk/out/debug-qnx-64/log/20260428-11-20/chipcode/j6b_sdk/external/qnx_tools/mem-dumper/memdumper.log`
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/qnx_tools/mem-dumper \
      --build-log chipcode/j6b_sdk/out/debug-qnx-64/log/20260428-11-20/chipcode/j6b_sdk/external/qnx_tools/mem-dumper/memdumper.log \
      -w /home/<ntid>/mnt/ws --overwrite
  ```
- **Build verification**:
  ```bash
  bazel build //chipcode/j6b_sdk/external/qnx_tools/mem-dumper:all --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
  ```

### zlib
- **Method**: Static Makefile parsing (standard autoconf-generated Makefile)
- **Command**:
  ```bash
  python3 tools/make2bazel.py chipcode/j6b_sdk/external/zlib -w /home/<ntid>/mnt/ws --overwrite
  ```
- **Build verification**:
  ```bash
  bazel build //chipcode/j6b_sdk/external/zlib:all --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
  ```

## Build All External Libraries

```bash
bazel build \
    //chipcode/j6b_sdk/external/cjson:all \
    //chipcode/j6b_sdk/external/hpatchz:all \
    //chipcode/j6b_sdk/external/jsoncpp:all \
    //chipcode/j6b_sdk/external/liblog:all \
    //chipcode/j6b_sdk/external/minizip:all \
    //chipcode/j6b_sdk/external/optee_client/libckteec:all \
    //chipcode/j6b_sdk/external/optee_client/libteec:all \
    //chipcode/j6b_sdk/external/optee_client/tee-supplicant:all \
    //chipcode/j6b_sdk/external/qnx_tools/devmem:all \
    //chipcode/j6b_sdk/external/qnx_tools/mem-dumper:all \
    //chipcode/j6b_sdk/external/zlib:all \
    --platforms=//toolchain/qnx_aarch64:qnx_aarch64_platform
```

## Notes

- **external.log** at `chipcode/j6b_sdk/out/debug-qnx-64/log/20260428-11-20/chipcode/j6b_sdk/external/external.log`
  is a master log containing compile commands for cjson, hpatchz, jsoncpp, liblog, minizip, and optee_client.
  It cannot be used directly with `--build-log` for individual libs (it mixes all libs' commands).
  Individual per-lib logs (liblog.log, devmem.log, memdumper.log) are recommended instead.

- **Directories not converted** (no C/C++ sources or not built in production):
  - `chipcode/j6b_sdk/external/glm/` — header-only library
  - `chipcode/j6b_sdk/external/libdrm/` — not in build log
  - `chipcode/j6b_sdk/external/selinux/` — not in build log
  - `chipcode/j6b_sdk/external/vulkan_loader/` — not in build log
  - `chipcode/j6b_sdk/external/wayland/` — not in build log
  - `chipcode/j6b_sdk/external/optee_client/libseteec/` — not compiled in production
  - `chipcode/j6b_sdk/external/optee_client/libteeacl/` — not compiled in production