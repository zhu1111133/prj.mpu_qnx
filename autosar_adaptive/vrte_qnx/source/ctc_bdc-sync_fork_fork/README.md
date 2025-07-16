# ctc

---

**Documentation**: [https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/ctc/](https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/ctc/)

**Source Code**: [https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/ctc](https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/ctc)

---

# Introduction

## What is the repo for?
- container for the pre-built commercial CTC tools
- Conan package the CTC tools
- Conan package the libctchota library with variant support for on-target use
- Provide CMake module as interface for instrumenting CMake targets for code coverage

# Build Documentation
    docker run -it --rm --user $(id -u) -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:1.2.1 make html

This will create the Sphinx documenation in the folder `_doc`

# Build library
## obtain the system variants
one way of obtaining the system variants is
    conan install system_variant_profiles/[^2.0.0]@vrte-ci/stable

## Library build
    conan install conanfile-lib.py -u -pr:b=default -pr:h=_sys_variants/${VRTE_VARIANT}_${VRTE_DOMAIN}
    conan build conanfile-lib.py
    conan export-pkg conanfile-lib.py ctc-lib/1.0.0@lcn2abt/local


# Build CTC tooling
Package the CTC host tooling.

    conan install conanfile.py
    conan build conanfile.py
    conan export-pkg conanfile.py ctc/1.0.0@testuser/local

# License

copyright 2022 Robert Bosch GmbH. All rights reserved.

[pypi]: https://pypi.org/
[pip]: https://pip.pypa.io/
