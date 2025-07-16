# Diagnostic Sensor Example Application

This application implements the C++ ara::diag interfaces.

1. Prerequisite
---------------

Working development environment (https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/2365/Development-environment)

2. Build
--------

Building steps:

    cd example
    mkdir _build && cd _build

    conan install -u "system_variant_profiles/[^2.0.0]@vrte-ci/stable"
    conan install ../SensorApp/conanfile.txt -u -pr:b default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
    . activate.sh

    cd ..
    cmake -G"Eclipse CDT4 - Unix Makefiles" -S SensorApp/. -B _build -DCMAKE_TOOLCHAIN_FILE="$CONAN_CMAKE_TOOLCHAIN_FILE"
    cmake --build _build -j12

The built binary is available in `_build` folder.
