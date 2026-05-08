# Bazel BUILD Files for hbre

## Summary

A total of **93 BUILD.bazel files** were generated:
- **77** under `chipcode/j6b_sdk/hbre/` (primary targets)
- **16** under `chipcode/j6b_sdk/` outside hbre (dependency targets)

## Commands

### Log Parsing (76 primary + 16 dependency BUILD files)

Parses Make build logs to extract compiler flags, sources, includes, and dependencies:

```bash
python3 tools/make2bazel.py chipcode/j6b_sdk/hbre \
    --log-dir chipcode/j6b_sdk/out/debug-qnx-64/log \
    --recursive \
    --overwrite
```

### Static Makefile Parsing (1 BUILD file)

For components without build logs, parses the Makefile directly:

```bash
python3 tools/make2bazel.py chipcode/j6b_sdk/hbre/hbutils/hrut_boot_control \
    --overwrite
```

## Build

```bash
bazel build //chipcode/j6b_sdk/hbre/...
```

## Other Changes

### chipcode/j6b_sdk/build_tools/hobot_tools/core/build.sh

The original `cp -rf` command that copies prebuilt files to the install directory was replaced with `rsync` to exclude `BUILD.bazel` files:

```diff
- cp -rf ${HR_TOP_DIR}/prebuilt/* ${HR_TOP_DIR}/install
+ rsync -a --exclude="BUILD.bazel" ${HR_TOP_DIR}/prebuilt/ ${HR_TOP_DIR}/install/
```

Without this, the cp would overwrite `chipcode/j6b_sdk/install/BUILD.bazel` (which exposes prebuilt shared libraries to Bazel) with the prebuilt directory's own BUILD.bazel, breaking dependency resolution during the Bazel build.
