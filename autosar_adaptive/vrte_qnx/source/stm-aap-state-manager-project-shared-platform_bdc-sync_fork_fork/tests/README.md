# How to build and run unit test (UT) , component test (CT) and binary test (BT)
## Setup evironment
- Install system variant package
  - `conan install system_variant_profiles/[^2]@vrte-ci/stable"`
- Install needed python tooling
  - `pip3 install antlr4-python3-runtime==4.9.3 pexpect pydantic paramiko scp pytest-html`
  - `pip3 install -r requirements.txt --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/`

## Unit tests
- Build UT
  - `make qnx-ut`
- Run UT
  - `make qnx-ut-run`
- Generate ctc report
  - `make qnx-ut-run CTC=1`
- Package binary test artifact`
  - `conan export-pkg tests/VRTE_UT/conanfile.py vrte-ci/baseline`

## Component tests
- Build CT
  - `make qnx-ct`
- Run CT
  - `make qnx-ct-run`
- Package component tests artifact`
  - `conan export-pkg tests/VRTE_CT/conanfile.py vrte-ci/baseline`

## Binary tests
- Pre-requirement:  `make qnx` must be performed at least one time first
- Build BT
  - `make qnx-bt`
- Run all testcases
  - `make qnx-bt-run`
- Run 1 testcase
  - `pytest <path to testcase script> --subdir _build/qnx_bt/_bt --logs-dir _build/qnx_bt/_bt`
- Package binary tests artifact`
  - `conan export-pkg tests/VRTE_BT/conanfile.py vrte-ci/baseline`
- [How to create flatcfg binaries for STM Binary Testing](https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_wiki/wikis/VRTE-StateManagement.wiki/10015/How-to-create-flatcfg-binaries-for-STM-Binary-Test)