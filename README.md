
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

Preparing chipcode/j6b_sdk
==========================
For each SDK integration received from supplier a fresh integration is done.
Content is reset to received delivery from supplier and patches are applied on top.
In MPU repo modified files and applied patches are stored.
Therefore stored patches cannot be applied on the repo. They are just kept as reference.

#### Order of applied patches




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
   conan install ./conanfile_ut_framework.py -pr:h tools/conan/profiles/ut_gcc --build=missing
   cmake --preset ut_gcc
   cmake --build --preset ut_gcc --target mpc4_mcu_app_all_unit_tests
   cmake --build --preset ut_gcc --target test
   ```

  Coco and unit test build and execution for gcc on PC
   ```bash
   conan install ./conanfile_ut_framework.py -pr:h tools/conan/profiles/coco_gcc --build=missing
   cmake --preset coco_gcc
   cmake --build --preset coco_gcc --target mpc4_mcu_app_all_unit_tests
   cmake --build --preset coco_gcc --target test
   ```
