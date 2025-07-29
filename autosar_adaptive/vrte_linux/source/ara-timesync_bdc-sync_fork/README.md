## TOC
1. Folder structure
2. Implemented features
3. Known limitations


## 1. Folder structure

This C++ code implements the *Time Synchronization* module for Adaptive Autosar.
The folder structure is:

 timesync
    ├── docs
    ├── demo
    ├── cmake
    ├── include
    │       └── ara
    │           └── tsync
    ├── src
    │    └── ara
    │         └── tsync
    │                └── lib
    │                └── daemon
    │                └── shared
    ├── tests
        └── VRTE_BT
        └── VRTE_UT
        └── VRTE_SCT


*  Folder `include` contains the API definitions of ARA TSYNC and the public headers.
*  Folder `src` contains source files of the ARA TSYNC implementation.
*  Folder `test` contains unit tests for the implemented classes.
*  Folder `demo` contains a small prove of concept timesync client that uses the library to obtain timebases
   from the daemon.


## 2. Implemented features

[Implemented features](https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-TimeManagement/tsync-lib/docs/product_doc/release-notes.html)


## 3. Known limitations

[Known limitations](https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-TimeManagement/tsync-lib/docs/product_doc/known-limitations.html)


## 4. Build

### Build with native toolchain

```console
$ ./do_complete_linux_build.sh
```

Display all build options.

```console
$ ./do_complete_linux_build.sh -h
```

### Conan build

#### QNX Neutrino

```console
$ conan install conanfile-lib.py \
-pr:b=default \
-pr:h=<path_to>/VRTE-Configuration/variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_QNX/VRTEonQNX/conan/build_tools_profile \
-pr:h=<path_to>/VRTE-Configuration/variant_config_sets_deploy/SystemVariants/PRP_Class_1_QEMU_QNX/VRTEonQNX/conan/domain_variant_profile \
-o DO_COVERAGE=OFF
$ source activate.sh
$ conan build conanfile-lib.py
$ cd _build
$ cmake --build . --target help
$ cmake --build . --target build_library
$ cd ..
$ source deactivate.sh

Note: Please have a look into the environment.sh.env file.

```

## 5. Build & Test TSYNC DSLs

1. Create the test environment with `vrte_fs`` in the `PATH`.

``` bash
conan install tests/studioartifacts/conanfile.txt --update
. activate.sh
```

2. Execute the test (same as in the pipeline).

```bash
python3 -u tests/studioartifacts/dsls/test_dsl_tsync.py
```

3. (opt) Update the expected results files.

```bash
python3 -u tests/studioartifacts/dsls/test_dsl_tsync.py --overwrite
```
