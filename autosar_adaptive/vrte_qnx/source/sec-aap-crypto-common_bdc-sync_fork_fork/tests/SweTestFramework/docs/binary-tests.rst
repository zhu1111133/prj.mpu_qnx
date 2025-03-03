###############
Binary Tests (BT)
###############

*****************************
Steps to execute binary tests
*****************************
- Pre-requisite (needed only once):
    - pip3 install antlr4-python3-runtime==4.9.3 pexpect pydantic paramiko scp pytest-html
    - pip3 install -r tests/SweTestFramework/requirements.txt --upgrade --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/
    - apt-get install qemu-utils qemu-system
- Install dependencies via conan
    - `conan install conanfile_binarytest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality` (QNX)
    - `conan install conanfile_binarytest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux` (Linux)
- Build crypto-udsshm using conan
    - `conan build conanfile_binarytest.py`
- Create and assemble all binary test artifacts in folder `_swe`
    - `python tests/SweTestFramework/bt_setup.py -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86` (QNX)
    - `python tests/SweTestFramework/bt_setup.py -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86` (Linux)
    Hint: use the option `image+assembly` to skip installing jspl artifact each time. e.g.
        `python tests/SweTestFramework/bt_setup.py  image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
- Run the tests(example for test_BT_RB.py, replace that with whatever test file you want to run or with test_BT_*.py if you want to run them all)
    `(cd _swe/_share && python ../../tests/SweTestFramework/bt_run.py --wait --pytestFileOrFolder "../../tests/SweTestFramework/test_BT_RB.py")`
