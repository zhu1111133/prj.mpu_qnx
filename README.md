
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
Documented in https://inside-docupedia.bosch.com/confluence2/x/fOUkMg (v21) <br>
Patches are taken from here:<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f94c6595dfb62a44476e307c61fc0fe4a7a995ab/rb/rb_patches/patch.zip
```
git apply --reject --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_patch_variant_handlingg_hr0.6.0.patch --whitespace=nowarn

--> Results in
Checking patch chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin...
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin' (30953ee49aff60af83071a732c5d8e202cb9ba04), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin: patch does not apply
Checking patch chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin...
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin' (9ad79221ce956b36de32d991f119819807a92b0d), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin: patch does not apply
```
Resolved by using files from https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/tree/release_0.6.0_sdk_for_BSP<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f94c6595dfb62a44476e307c61fc0fe4a7a995ab/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f94c6595dfb62a44476e307c61fc0fe4a7a995ab/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin<br>

Included additional patch rb/rb_patches/01_00_00_v0000_patch_variant_handling.patch is obsolete and removed.

```
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_camera_service_and_driver_hr0.6.0.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_partition_hr0.6.0.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_patch_eth_driver_stack_hr0.6.0.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_qnx_basic_configuration_hr0.6.0.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_emmc_configuration_hr0.6.0.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_patch_device_tree_hr0.6.0.patch --whitespace=nowarn
```

```
git apply --reject --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_temp_mcu_predelivery_hr0.6.0.patch --whitespace=nowarn
--> Results in
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/mcu_product_debug/J6B_MCU_MPC4_1B_B0_V1.0.bin' (d290b43e92e2b8bcea3501c72dedcfd8682a9e55), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/mcu_product_debug/J6B_MCU_MPC4_1B_B0_V1.0.bin: patch does not apply
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/mcu_product_debug/J6B_MCU_MPC4_2B_B0_V1.0.bin' (b1f6adc5fcc7745d38f34dfbdab12f6019d16975), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/mcu_product_debug/J6B_MCU_MPC4_2B_B0_V1.0.bin: patch does not apply
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/mcu_product_release/J6B_MCU_MPC4_1B_B0_V1.0.bin' (d290b43e92e2b8bcea3501c72dedcfd8682a9e55), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/mcu_product_release/J6B_MCU_MPC4_1B_B0_V1.0.bin: patch does not apply
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/mcu_product_release/J6B_MCU_MPC4_2B_B0_V1.0.bin' (b1f6adc5fcc7745d38f34dfbdab12f6019d16975), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/mcu_product_release/J6B_MCU_MPC4_2B_B0_V1.0.bin: patch does not apply
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin' (7d87dee51f3528a1014fa8a87e63685df7f44516), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin: patch does not apply
error: the patch applies to 'chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin' (7d87dee51f3528a1014fa8a87e63685df7f44516), which does not match the current contents.
error: chipcode/j6b_sdk/hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin: patch does not apply
```
Resolved by using files from https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/tree/release_0.6.0_sdk_for_BSP<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f94c6595dfb62a44476e307c61fc0fe4a7a995ab/hbbin/mcubin/mcu_product_debug/J6B_MCU_MPC4_1B_B0_V1.0.bin<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f94c6595dfb62a44476e307c61fc0fe4a7a995ab/hbbin/mcubin/mcu_product_debug/J6B_MCU_MPC4_2B_B0_V1.0.bin<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f94c6595dfb62a44476e307c61fc0fe4a7a995ab/hbbin/mcubin/mcu_product_release/J6B_MCU_MPC4_1B_B0_V1.0.bin<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/f94c6595dfb62a44476e307c61fc0fe4a7a995ab/hbbin/mcubin/mcu_product_release/J6B_MCU_MPC4_2B_B0_V1.0.bin<br>
No further changes in hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin and hbbin/mcubin/sbl/release/J6_BootLoader_DEBUG.bin as already replaced with files from tag in initial patch integration.

## INT patches
```
git apply --directory=chipcode/j6b_sdk sdk_patches/int_patches/enable_bosch_adapter.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/int_patches/provide_cpj_nissan.patch --whitespace=nowarn
```
## Viper patches
Viper patches were provided in these PRs:<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/257<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/261<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/612<br>
```
git apply --directory=chipcode/j6b_sdk sdk_patches/viper_patches/hbre_camsys_libcam_src_sensor_ovx8dstd_hr0.6.0.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/viper_patches/01_mirror_flip_settingfor2box_hr.0.6.0.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/viper_patches/hbre_camsys_libvpf_src_vpf_isp_tool_hb_isp_internal_data_hr_0.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/viper_patches/hbre_camsys_libvpf_src_vpf_isp_tool_hb_isp_internal_data_hr_1.patch

```
## Arch patches
Arch patches are provided in these PRs:<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/484<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/485<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/530<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/596<br>
```
git apply --directory=chipcode/j6b_sdk/ sdk_patches/arch_patches/arch_bind_mailbox_core3.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk/ sdk_patches/arch_patches/arch_qnx_hang_fix.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk/hardware/camsys/ sdk_patches/arch_patches/0001-feat-isp-RAT-10032-Optimize-Power-Bist-
memory.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk/hardware/basesys-qnx/ sdk_patches/arch_patches/arch_ram_opt_threadstack.patch
git apply --directory=chipcode/j6b_sdk/vdsp_fw/ sdk_patches/arch_patches/0001-fix-vdsp-J6BSOLUTIO-995-Fix-vdsp-rsc_table-addr.patch --whitespace=nowarn
```
## SECURITY patches
Security patches were provided in this PR:<br>
https://github.boschdevcloud.com/mpc4/prj.mpu_qnx/pull/260
```
git apply --directory=chipcode/j6b_sdk sdk_patches/security_patches/security_keyimage_changes.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/security_patches/secure_serial_scriptAdoptive_changes.patch --whitespace=nowarn
git apply --directory=chipcode/j6b_sdk sdk_patches/security_patches/security_firewall_custvar_changes.patch --whitespace=nowarn
```
## BSP V2 patches
Patches are taken from https://inside-docupedia.bosch.com/confluence2/download/attachments/819147757/patchV2.zip?version=1&modificationDate=1763454110000&api=v2 <br>
Documented here: <br>
https://inside-docupedia.bosch.com/confluence2/x/N4V0Mg (v24)

```
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_partition_hr0.6.0_v2.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_qnx_basic_configuration_hr0.6.0_v2.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_temp_mcu_predelivery_hr0.6.0_v2.patch
```

## ota patches
ota patches were provided in this PR:<br>
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/pull/139
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/pull/605
```
git apply --directory=chipcode/j6b_sdk sdk_patches/ota_patches/01_patch_ota_version_check_disable.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/ota_patches/02_patch_ota_generation_script.patch
```

## BSP V3 patches
Patches are taken from https://inside-docupedia.bosch.com/confluence2/download/attachments/860724149/V3_patch.zip?version=1&modificationDate=1764317260292&api=v2 <br>
Documented here: <br>
https://inside-docupedia.bosch.com/confluence2/x/tZtNMw (v3)

```
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_qnx_basic_configuration_hr0.6.0_v3.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_emmc_configuration_hr0.6.0_v3.patch
git apply --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_patch_device_tree_hr0.6.0_v3.patch

git apply --reject --directory=chipcode/j6b_sdk sdk_patches/bsp_patches/01_temp_mcu_predelivery_hr0.6.0_v3.patch
--> Results in 
error: the patch applies to 'chipcode/j6b_sdk/install/aarch64le/calib/MPC4_OneBoxIntrinsicCalibration.bin' (b30f1c00099ac7355ba519199ccce61b412b7594), which does not match the current contents.
error: chipcode/j6b_sdk/install/aarch64le/calib/MPC4_OneBoxIntrinsicCalibration.bin: patch does not apply
Resolved by using file from https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/tree/release_0.6.0_sdk_for_BSP_V3
https://github.boschdevcloud.com/mpc4/prj.j6b_sdk_origin/blob/3afe07c6f9b1bfba2aa1e6c6abde5490b641bf9c/install/aarch64le/calib/MPC4_OneBoxIntrinsicCalibration.bin
```

## Further INT patch
```
git apply --directory=chipcode/j6b_sdk sdk_patches/int_patches/adapt_qnx_toolchain_paths
```

## Further Viper patch
details see https://rb-tracker.bosch.com/tracker08/browse/MPCGIV-6470?focusedId=10300652&page=com.atlassian.jira.plugin.system.issuetabpanels:comment-tabpanel#comment-10300652
```
git apply --directory=chipcode/j6b_sdk sdk_patches/viper_patches/cim_fix.patch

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
cd chipcode/j6b_sdk
source build_tools/Compiler/qnx800/qnxsdp-env.sh
echo "3" | make lunch (choose options j6b_mpc4_debug_defconfig)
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
