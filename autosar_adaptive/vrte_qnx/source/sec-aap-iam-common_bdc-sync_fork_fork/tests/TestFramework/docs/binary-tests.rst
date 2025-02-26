#################
Binary Tests (BT)
#################

*****************************
Steps to execute binary tests
*****************************
- Pre-requisite (needed only once):
    - pip3 install antlr4-python3-runtime==4.9.3 pexpect pydantic paramiko scp pytest-html
    - pip3 install -r requirements.txt --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/
- Install dependencies via conan
    - `conan install conanfile_binarytest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality` (QNX)
    - `conan install conanfile_binarytest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality` (Linux)
- Build sec-aap-iam-common using conan
    - `conan build conanfile_binarytest.py`
- Create and assemble all binary test artifacts in folder `_bt`
    - `python3 tests/TestFramework/bt_setup.py -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86` (QNX)
    - `python3 tests/TestFramework/bt_setup.py -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86` (Linux)
    Hint: use the option `image+assembly` to skip installing jspl artifact each time. e.g.
        `python3 tests/TestFramework/bt_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
- Launch the qemu image
    (cd _bt/ && python3 bt_run.py --pytestFileOrFolder "test_BT.py")
