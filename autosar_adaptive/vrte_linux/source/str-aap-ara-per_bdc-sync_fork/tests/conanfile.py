# copyright 2022 Robert Bosch GmbH. All rights reserved.
from conans import ConanFile

# !!! This conanfile is only installing the globally defined dependencies !!!
# It is used to satisfy the dependencies for the test image generation in the pipeline


class AraPerDummyTestsConan(ConanFile):
    name = "per-lib-test"
    description = "Dummy file for the tests of package per-lib"
    license = "proprietary"
    author = "DATA"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-StorageManagement/_git/str-aap-ara-per"
    revision = "auto"
