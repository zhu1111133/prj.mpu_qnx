#
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#

from six import StringIO
import os
import sys
from conanfile_udsshm_unittest import ConanCryptoUdsShmUnitTest

# this class builds the swe test image for unit test execution
# the conan class inherits from conanfile_udsshm_unittest.py because it needs that the
# unit tests executable are available


class SecACryptoCommonUnitTestConan(ConanCryptoUdsShmUnitTest):
    name = ConanCryptoUdsShmUnitTest.name + ".swe"
    description = "swe image creation for " + ConanCryptoUdsShmUnitTest.name

    def build(self):
        super().build(definitions=ConanCryptoUdsShmUnitTest.build_definitions)

        # Do setup steps for UTs.
        variant_id = os.environ["VARIANT_ID"]
        domain = os.environ["DOMAIN"]
        VariantDataPackageName = os.environ["VARIANTDATAPACKAGENAME"]
        print(
            f"running ut_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}"
        )
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        ut_setup_out = StringIO()
        try:
            self.run(
                f"{sys.executable} -u tests/SweTestFramework/swe_setup.py -t UT -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug",
                output=ut_setup_out,
            )
        finally:
            self.output.warn(ut_setup_out.getvalue())

    def package(self):
        """Package all artifacts."""
        # package the _ut folder content
        self.copy(os.path.join("_ut", "*"), src=".")
