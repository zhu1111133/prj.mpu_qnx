# hbbin Component — Bazel Migration Steps

**Component:** `hbbin` (Horizon J6B platform binaries)
**Build command:** `./build.sh -m hbbin`
**Bazel target:** `bazel build //chipcode/j6b_sdk/hbbin:hbbin_all`

---

## Build Mode Selection

| Flag | Values | Default |
|------|--------|---------|
| `--//chipcode/j6b_sdk/hbbin:build_mode` | `debug` / `release` | `debug` |
| `--//chipcode/j6b_sdk/hbbin/keyimage:enc_mode` | `fips` / `oscca` | `fips` |

---

## Migration Steps

| # | Architecture Step Name | Phase | Bazel Phase | Bazel Rule | Bazel Target | Build.sh Function | Source → Output | Status & Notes |
|---|------------------------|-------|-------------|------------|--------------|-------------------|-----------------|----------------|
| 1 | MCU SBL Binary Staging | Pre-build | Analysis | `filegroup` + `select()` | `//chipcode/j6b_sdk/hbbin/mcubin:sbl_bins` | `mk_sbl` | `mcubin/sbl/{debug,release}/` → `deploy/sbl/` | ✅ DONE — debug/release variant via `--//hbbin:build_mode` flag |
| 2 | MCU Product Binary Staging | Pre-build | Analysis | `filegroup` + `select()` | `//chipcode/j6b_sdk/hbbin/mcubin:mcu_product_bins` | `mk_mcu` | `mcubin/mcu_product_{debug,release}/` + `mcu/` → `deploy/mcu/` | ✅ DONE — shared `mcu/` concatenated with `+select()` for product bins |
| 3 | Flash Partition Table (FPT) PKG Generation | Build | Execution | `genrule` (writable copy) | `//chipcode/j6b_sdk/hbbin/fpt:fpt_pkgs` | `mk_fpt` (step 1) | `fpt/hpack/` + `fpt/fips/*.json` → `fpt.bin`, `fpt_L0.bin`, `fpt_nose.bin` | ✅ DONE — merged with Step 4 into single genrule; writable working copy; stubs when `HPACK_KEY_PATH` unset |
| 4 | FPT MAC Authentication (CMAC-KDF) | Build | Execution | `genrule` (combined with Step 3) | `//chipcode/j6b_sdk/hbbin/fpt:fpt_mac_signed` | `mk_fpt` (step 2) | `fpt.bin` + `hpack/keys/` → `fpt.bin` (MAC-signed in-place) | ✅ DONE — `add_mac` runs inside same writable copy as Step 3; uses `build-python3-env` python for `bitstruct` dependency |
| 5 | KMS HCK Root Key Derivation | Pre-build (CI only) | — | ⚠️ Manual CI pre-req | *(no Bazel rule)* | `mk_kms_preencrypt` | `system/security/kms/script/` → ephemeral `efuse_hck.key` | ⚠️ MANUAL — requires KMS smartcard; export `HPACK_KEY_PATH` before `bazel build` |
| 6 | BL31 Firmware Binary Staging | Build | Analysis | `filegroup` + `select()` | `//chipcode/j6b_sdk/hbbin/boot/j6b:bl31_bin` | `mk_bl31` | `boot/j6b/{debug,release}/bl31.bin` → `deploy/bl31/bl31.bin` | ✅ DONE — debug/release `select()` |
| 7 | BL31 Device Tree Blob (DTB) Compilation | Build | Execution | `genrule` (cpp + dtc + gcc parser) | `//chipcode/j6b_sdk/hbbin/boot/j6b/bl31-dts:bl31_dtb` | `mk_acore_cfg` | `bl31-dts/hobot-j6b-bl31.dts` + `src/*.c` → `hobot-j6b-bl31.dtb` | ✅ DONE — 4-stage: clang/cpp → dtc → gcc `bl31_config_parse` (host tool, `-lfdt`) → inject firewall/power/clock/IRQ configs; byte-identical size (342508 B) vs normal build, only embedded build-timestamp differs (non-deterministic, matches `main.c` `time(NULL)` usage) |
| 8 | HSM Firmware Packaging | Build | Execution | `genrule` (writable copy) | `//chipcode/j6b_sdk/hbbin/hsm:hsm_pkgs` | `mk_hsm` | `hsm/configs/` + `hsm/images/in/{debug,release}/` → `hsmfw_se{,_ohp,_L0}.pkg`, `cmd_{load,exit}_hsmfw{,_L0}`, `hsmfw_testkey.pkg` | ✅ DONE — writable working copy pattern; produces all 8 outputs (normal + OHP + L0 + testkey); `cmd_*` commands byte-identical, `.pkg` files same size but differ in GCM random IV (inherent non-determinism); stubs when `HPACK_KEY_PATH` unset; uses `build-python3-env` python3 |
| 9 | Key Image Staging | Build | Analysis | `filegroup` + `string_flag` | `//chipcode/j6b_sdk/hbbin/keyimage:keyimage_bins` | `mk_keyimage` | `keyimage/{fips,oscca}/` → `deploy/keyimage/` | ✅ DONE — `enc_mode` flag (`--//hbbin/keyimage:enc_mode=fips\|oscca`); default `fips` |
| 10 | DDR Controller Init Binary Build | Build | Execution | `genrule` (`local=True`, Kconfig/Make) | `//chipcode/j6b_sdk/hbbin/ddr:ddrc_init_bin` | `mk_ddr` | `ddr/` (board_j6b_r52) → `ddrc_init_r52.bin` | ✅ DONE — `local=True` (no sandbox); `ABS_RULEDIR` captured before `cd` to prevent source-tree pollution; exports SDK ARM cross-toolchain (`out/host/toolchain/arm-gnu-toolchain-*-arm-none-eabi/bin`) onto PATH so `arm-none-eabi-gcc` resolves; output 188 KB byte-identical-minus-3-date-bytes vs normal build |
| 11 | Misc Binary Staging | Build | Analysis | `filegroup` | `//chipcode/j6b_sdk/hbbin/misc:misc_bins` | `mk_misc` | `misc/` → `deploy/misc/` | ✅ DONE |
| 12 | Static Config Staging | Build | Analysis | `filegroup` | `//chipcode/j6b_sdk/hbbin/static_config:static_config_bins` | `mk_static_bin` | `static_config/` → `deploy/static_config/` | ✅ DONE |
| 13 | SCP Staging | Build | Analysis | `filegroup` | `//chipcode/j6b_sdk/hbbin/scp:scp_bins` | `mk_scp` | `scp/` → `deploy/` | ✅ DONE |
| 14 | R52 STL Binary Staging | Build | Analysis | `filegroup` | `//chipcode/j6b_sdk/hbbin/r52stl:r52stl_bin` | `mk_r52stl` | `r52stl/r52stl.bin` → `deploy/` | ✅ DONE |
| 15 | Static Indicator Benchmark Archive | Build | Execution | `genrule` (7z) | `//chipcode/j6b_sdk/hbbin/static_indicator_benchmark:benchmark_archive` | `mk_static_indicator_benchmark` | `static_indicator_benchmark/src/` → `static_indicator_benchmark_tool.7z` | ✅ DONE — packs with `7z a -t7z -mx=9` (matches normal build format); dereferences Bazel sandbox symlinks via `readlink -f` on `src/bench_run.sh` so binary contents (e.g. 860 KB `sysbench`) are archived, not link paths; tar.gz fallback available |
| 16 | QNX DTB Compilation | Build | Execution | `genrule` ×13 via `dtb()` macro | `//chipcode/j6b_sdk/hbbin/qnxdts:qnx_dtbs` | `mk_qnxdtb` | `qnxdts/*.dts` → `*.dtb` (5 debug + 5 release + 3 always) | ✅ DONE — `dtb()` macro in `dtb_rules.bzl`; mode-selected 5+5; 3 variant-independent DTBs always built |
| 17 | Secure Boot Image Signing | Post-build (CI only) | — | ⚠️ Manual CI post-step | *(no Bazel rule)* | `sign_secure_boot_images` | `deploy/{acore_cfg,optee,bl31}/` → AVB/vbmeta signed images | ⚠️ MANUAL — requires KMS smartcard; run `sign_secure_boot_images.sh` after `bazel build` |

---

## File Structure Created

```
chipcode/j6b_sdk/hbbin/
├── BUILD.bazel                             ← root: build_mode flag + hbbin_all aggregator
├── mcubin/BUILD.bazel                      ← Steps 1–2
├── fpt/BUILD.bazel                         ← Steps 3–4
├── boot/BUILD.bazel                        ← package boundary
├── boot/j6b/BUILD.bazel                    ← Step 6
├── boot/j6b/bl31-dts/BUILD.bazel           ← Step 7
├── hsm/BUILD.bazel                         ← Step 8
├── keyimage/BUILD.bazel                    ← Step 9 (enc_mode flag)
├── ddr/BUILD.bazel                         ← Step 10
├── misc/BUILD.bazel                        ← Step 11
├── static_config/BUILD.bazel               ← Step 12
├── scp/BUILD.bazel                         ← Step 13
├── r52stl/BUILD.bazel                      ← Step 14
├── static_indicator_benchmark/BUILD.bazel  ← Step 15
├── qnxdts/BUILD.bazel                      ← Step 16
└── qnxdts/dtb_rules.bzl                    ← dtb() macro shared by Step 16
```

---

## Bazel Configuration

| File | Change |
|------|--------|
| `MODULE.bazel` | Renamed include to `j6b_sdk.MODULE.bazel`; added `rules_foreign_cc` |
| `.bazelrc` | Added `--symlink_prefix=build_bazel/` (keeps root clean) |
| `chipcode/BUILD.bazel` | Package boundary (required for label resolution) |
| `chipcode/j6b_sdk/BUILD.bazel` | Package boundary (required for `include()` in MODULE.bazel) |
