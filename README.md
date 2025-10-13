
MPC4 Development environment
===============================

Refer below link for WSL2 setup and Linux configuration,

[Setup_Development_environment](https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/766664427/Onboarding#Onboarding-%F0%9F%8C%B1Developmentenvironment)


Conan environment preparation
=============================

So far not used for the build

```
conan install . -pr:h ./tools/conan/profiles/neutrino_armv8_qcc122_debug -of _build
```



MPU SW compilation
=====================
Refer below link for MPU repo configuration and SW compilation,

[MPU_QNX_compilation](https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/766664427/Onboarding#Onboarding-MPUcompilation)

To build only j6b sdk refer the below commands
## j6b_sdk

> [!WARNING]
> The following binary files are currently copied directly to the `chipcode/j6b_sdk` folder:
> ```
> - chipcode/j6b_sdk/hbbin/mcubin/mcu_product_debug/J6B_MCU_MPC4_1B_B0_V1.0.bin
> - chipcode/j6b_sdk/hbbin/mcubin/mcu_product_debug/J6B_MCU_MPC4_2B_B0_V1.0.bin
> - chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/J6_BootLoader_DEBUG.bin
> - chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/sbl_1B_B0.pkg
> - chipcode/j6b_sdk/hbbin/mcubin/sbl/debug/sbl_2B_B0.pkg
> ```

> [!TODO]
> **Action Required**: Modify the SDK build script `chipcode/j6b_sdk/build.sh` to call `build/core/copy_rpu_bin.sh` to copy binary files from the root repository to the SDK folder instead of manual placement.


Compile j6b_sdk inside devcontainer

```
cd chipcode/j6b_sdk
source build_tools/Compiler/qnx800/qnxsdp-env.sh
echo "3" | make lunch
source envsetup.sh full
export JLEVEL=15
./build.sh all
```


To build the complete SW refer the below commands

#### ppj_fvg4 variant
Compile in devcontainer and build SW from root

```
./build.sh -P ppj_fvg4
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

# To build SDK compilation

```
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
