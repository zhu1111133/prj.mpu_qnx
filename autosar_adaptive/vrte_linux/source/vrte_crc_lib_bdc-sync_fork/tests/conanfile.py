# copyright 2023 Robert Bosch GmbH. All rights reserved.
from conans import ConanFile
import os
import sys

# !!! This conanfile is only installing the globally defined dependencies !!!
# It is used to satisfy the dependencies for the test image generation in the pipeline


class CrcLibDummyTestsConan(ConanFile):
    name = "crc-lib-test"
    description = "Dummy file for the tests of package crc-lib"
    license = "proprietary"
    author = "DATA"
    url = "https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/vrte_crc_lib"
    revision = "auto"
