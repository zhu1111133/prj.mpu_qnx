# Diagnostic Sensor Example Application

This application implements the C++ ara::diag interfaces.

## Prerequisites

Ensure you have a working development environment. You can set it up following the instructions [here](https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/2365/Development-environment).

## Build

To build the application, follow these steps:

1. Run the following Conan command to build the application for a Linux environment:

    ```bash
    conan test example/ -u -pr:b default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality dia-diagnostic-manager/[^12.0.0]@vrte-ci/stable -tbf _build
    ```

    This command does the following:

    - `test example/`: Runs the package tests in the `example/` directory.
    - `-u`: Updates the dependencies.
    - `-pr:b default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality`: Specifies the build and host profiles.
    - `dia-diagnostic-manager/[^11.0.0]@vrte-ci/stable`: Specifies the package to be used.
    - `-tbf _build`: Sets the test build folder to `_build`.

2. Run the following Conan command to build the application for a QNX environment:

    ```bash
    conan test example/ -u -pr:b default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality dia-diagnostic-manager/[^12.0.0]@vrte-ci/stable -tbf _build
    ```

    This command is similar to the previous one but uses a different host profile for the QNX environment.

After running these commands, the built binary will be available in the `_build` folder.
