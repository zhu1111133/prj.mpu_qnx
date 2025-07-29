###############
Unit Tests (UT)
###############

*****************************
Steps to execute unit tests
*****************************
- Pre-requisite (needed only once):
    - pip3 install antlr4-python3-runtime==4.9.3 pexpect pydantic paramiko scp pytest-html
    - pip3 install pytatoo --upgrade --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/
    - apt-get install qemu-utils qemu-system
    - (sudo) apt-get install sshpass
- Install dependencies via conan
    - `conan install . -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality` (QNX)
    - `conan install . -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality` (Linux)
- Build using conan
    - `conan build .`
- Create and assemble all unit test artifacts in folder `_UT`
    - `python tests/SweTestFramework/swe_setup.py --type UT -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86` (QNX)
    - `python tests/SweTestFramework/swe_setup.py --type UT -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86` (Linux)
    Hint: use the option `image+assembly` to skip installing jspl artifact each time. e.g.
        `python tests/SweTestFramework/swe_setup.py image+assembly --type UT -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86`
- Launch the qemu image
    `(cd _swe/_share && python ../../tests/SweTestFramework/swe_run.py --type=UT --pytestFileOrFolder ../../tests/SweTestFramework/test_UT.py)`

*****************************
Hints for debugging unit tests
*****************************
- Pause the qemu image after launch
    `(cd _swe/_share && python ../../tests/SweTestFramework/swe_run.py --wait=1 --type=UT --pytestFileOrFolder ../../tests/SweTestFramework/test_UT.py)`
- ssh into the target e.g using putty IP: 127.0.0.1 Port:2210
	- all test related artifacts are present inside `/opt/vrte/share/test`
	- execute the shell script `./run_all_ut_batches.sh`
	- detailed test execution will be present in `ut/function-cluster-unittest_reports.txt`