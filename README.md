
MPC4 Development environment
===============================

Refer below link for WSL2 setup and Linux configuration,

[Setup_Development_environment](https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/766664427/Onboarding#Onboarding-%F0%9F%8C%B1Developmentenvironment)


Preparing chipcode/j6b_sdk
==========================
For each SDK integration received from supplier a fresh integration is done.
Content is reset to received delivery from supplier and patches are applied on top.
In MPU repo modified files and applied patches are stored.
Therefore stored patches cannot be applied on the repo. They are just kept as reference.

# Order of applied patches
## BSP patches
### Complete patch for V3
Documented in https://inside-docupedia.bosch.com/confluence2/x/bgC8Nw (v13) <br>
Patch is taken from here:<br>
https://inside-docupedia.bosch.com/confluence2/download/attachments/935067758/All_in_one_BSP_SDK080.7z?version=1&modificationDate=1770195566000&api=v2  v.1
```
git apply --reject --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/All_in_one_BSP_SDK080.patch

--> Results in
Checking patch chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6B_BootLoader_DEBUG_NoDDR.bin...
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6B_BootLoader_DEBUG_NoDDR.bin' (02e2adc8c5c241dac1e4103efad09138436a0c80), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6B_BootLoader_DEBUG_NoDDR.bin: patch does not apply
Checking patch chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin...
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin' (bd8cf1a3af95662d05dba8cf160fb975685669d8), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin: patch does not apply
Checking patch chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6B_BootLoader_DEBUG_NoDDR.bin...
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6B_BootLoader_DEBUG_NoDDR.bin' (bdd65343ab35414347711d3e52d4d9e76c731e42), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6B_BootLoader_DEBUG_NoDDR.bin: patch does not apply
Checking patch chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin...
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin' (81a112fd2be2e1f9c67b584008a866d576bfee2b), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin: patch does not apply

Resolved by using files from https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/tree/release_0.8.0_sdk_for_BSP_V3<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f386eb50df8e135026e9c60dba7dad39bbc8f69e/hbbin/mcubin/sbl/debug/J6B_BootLoader_DEBUG_NoDDR.bin<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f386eb50df8e135026e9c60dba7dad39bbc8f69e/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f386eb50df8e135026e9c60dba7dad39bbc8f69e/hbbin/mcubin/sbl/release/J6B_BootLoader_DEBUG_NoDDR.bin<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f386eb50df8e135026e9c60dba7dad39bbc8f69e/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin<br>
```
Content after applying patch compared to tag --> almost equal (differences in .gitignore and .gitattributes)

## INT patches
```
git apply --directory=chipcode/j6b_sdk sdk_patches/int_patches/enable_bosch_adapter.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/int_patches/enable_cpj_variants.patch
```
## Viper patches

## Arch patches
Arch patches are provided in these PRs:<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/673<br>
```
git apply --directory=chipcode/j6b_sdk/ sdk_patches/arch_patches/arch_bind_mailbox_core3.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk/hardware/camsys/ sdk_patches/arch_patches/0001-feat-isp-RAT-10032-Optimize-Power-Bist-memory.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/arch_patches/arch_qnx_hang_secpol.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/arch_patches/arch_max_vpu_instance.patch --whitespace=nowarn
```

## SECURITY patches
Security patches provided in these PRs:<br>
```
git apply --directory=chipcode/j6b_sdk sdk_patches/security_patches/security_firewall_changes.patch --whitespace=nowarn
```

## ota patches
ota patches were provided in this PR:<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/335
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/690
```
git apply --directory=chipcode/j6b_sdk sdk_patches/ota_patches/01_patch_ota_version_check_disable.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/ota_patches/02_patch_ota_pkg_generation_script.patch
```


MPU SW compilation
=====================
Refer below link for MPU repo configuration and SW compilation,

[MPU_QNX_compilation](https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/766664427/Onboarding#Onboarding-MPUcompilation)

To build the complete SW refer the below commands

#### ppj_fvg4 variant
Compile in devcontainer and build SW from root

```
./build.sh -P ppj_fvg4
```

#### Build DV_TEST variant
To build DV_TEST variant add option **-d true** to the build commands. Refer below as example

```
./build.sh -P ppj_fvg4 -d true
```

#### cpj_nissan variant
Compile in devcontainer and build SW from root

```
./build.sh -P cpj_nissan
```

# How to switch to conan1 version in MPU:

By Default Conan2 is available as part of MPU Dev-container, if Conan1 is needed then use below command to switch the version

```
source /opt/python/conan1/bin/activate
```
#### cpj_byd variant
Compile in devcontainer and build SW from root

```
./build.sh -P cpj_byd
```

#### cpj_ghac variant
Compile in devcontainer and build SW from root

```
./build.sh -P cpj_ghac
```

#### cpj_gwm variant
Compile in devcontainer and build SW from root

```
./build.sh -P cpj_gwm
```

#### cpj_jetour variant
Compile in devcontainer and build SW from root

```
./build.sh -P cpj_jetour
```

#### cpj_chery variant
Compile in devcontainer and build SW from root

```
./build.sh -P cpj_chery
```

#### cpj_isuzu variant
Compile in devcontainer and build SW from root

```
./build.sh -P cpj_isuzu
```

# To build SDK compilation (executing from root of repository)
```
./build/core/copy_rpu_bin_to_sdk.sh
conan install . -pr:h ./tools/conan/profiles/neutrino_armv8_qcc122_debug -of _build
source _build/qnxsdp_setup.sh
cd chipcode/j6b_sdk
echo "1" | make lunch
source envsetup.sh full
export JLEVEL=15
./build.sh all
```

# How to get started writing requirements in RST
1. Add new rst and write requirements in it
2. Include rst file into index.rst -> toctree

    ```index.rst
        .. toctree::
            :maxdepth: 2
            :caption: <Add your title here>

            /path/to/new/rst/file.rst
    ```

## Build documentation

- Run command to build documents

NOTE: Make sure .devcontainer is initialized successfully.

    ```bash
    bash ./tools/docs/generate_sphinx_doc.sh
    ```
If you add new documentation file, make sure to check the `include_patterns` variable inside tools/docs/source/conf.py.
The path to the directory contains the documentation files should include your files.
The pattern should be specific file or contains `**` to be able to get the files recursively
Add the if it is not exists, or else, docs-as-code will not be able to find your newly added files.

- The output of the generated documentation should reside inside `.build` folder

MPU unit test framework
=======================
  Unit test build and execution for gcc on PC
   ```bash
   conan install . -pr:h tools/conan/profiles/ut_gcc_ppj_fvg4 --build=missing
   cmake --preset ut_gcc_ppj_fvg4
   cmake --build --preset ut_gcc_ppj_fvg4 --target mpc4_mcu_app_all_unit_tests
   cmake --build --preset ut_gcc_ppj_fvg4 --target test
   ```

  Coco and unit test build and execution for gcc on PC
   ```bash
   conan install . -pr:h tools/conan/profiles/coco_gcc --build=missing
   cmake --preset coco_gcc
   cmake --build --preset coco_gcc --target mpc4_mcu_app_all_unit_tests
   cmake --build --preset coco_gcc --target test
   ```
  Doxygen build and execution on PC
   ```bash
   conan install . -pr:h tools/conan/profiles/doxygen_ppj_fvg4 --build=missing
   cmake --preset doxygen_ppj_fvg4
   cmake --build --preset doxygen_ppj_fvg4 --target doxygen -j 12
   ```
