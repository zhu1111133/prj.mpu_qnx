###############
Component Tests (CT)
###############

*****************************
Steps to execute Component tests
*****************************
- Pre-requisite (needed only once):
    - pip3 install antlr4-python3-runtime==4.9.3 pexpect pydantic paramiko scp pytest-html
    - pip3 install -r tests/SweTestFramework/requirements.txt --upgrade --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/
    - apt-get install qemu-utils qemu-system
- Install dependencies via conan
    - `conan install conanfile_udsshm_softwarecomptest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality` (QNX)
    - `conan install conanfile_udsshm_softwarecomptest.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality` (Linux)
- Build crypto-udsshm using conan
    - `conan build conanfile_udsshm_softwarecomptest.py`
- Create and assemble all unit test artifacts in folder `_swe`
    - `python tests/SweTestFramework/swe_setup.py -t CT -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86` (QNX)
    - `python tests/SweTestFramework/swe_setup.py -t CT -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86` (Linux)
    Hint: use the option `image+assembly` to skip installing jspl artifact each time. e.g.
        `python tests/SweTestFramework/swe_setup.py -t UT image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
- Launch the qemu image
    `(cd _swe/_share && python ../../tests/SweTestFramework/swe_run.py --wait -t CT --pytestFileOrFolder "../../tests/SweTestFramework/test_SCT.py")`