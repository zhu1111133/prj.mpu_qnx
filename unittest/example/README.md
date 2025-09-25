How to execute unittest sample
===============================

Prerequisites
--------------

- CMake installed (Recommended version 3.24 - use `cmake --version` to check)
- Conan installed
- Conan remotes ready (For this execute the script `.devcontainer/setup_conan.sh`)
- `sofa-cli` installed (this should be already available if you use `.devcontainer` working environment)

Unittest execution using script (simple method)
------------------------------------------------

Just execute the script `unittest/example/execute_example_ut.sh`

Unittest manual execution
-------------------------

Step 1: Install conan requirements from `conanfile.py` (this code execution is from top-level project directory)

variant_a:

    conan install . -if ./build/conan_install -b missing -pr ./tools/conan/profiles/ut_gcc_variant_a_Release

variant_b:

    conan install . -if ./build/conan_install -b missing -pr ./tools/conan/profiles/ut_gcc_variant_b_Release

Step 2: Call `sofa-cli` to execute unittest

First execute this command to enable sofa-cli:

    source /opt/python/sofa-cli/bin/activate

variant_a:

    sofa-cli unittest full variant_a --input-folder unittest/example

variant_b:

    sofa-cli unittest full variant_b --input-folder unittest/example

The unittest results should be available in the `build/test_output/` folder.