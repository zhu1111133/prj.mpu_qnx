#
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#

from six import StringIO
import os
import sys
from conanfile_daemon_unittest import ConanCryptoDaemonUnitTest

# this class builds the swe test image for unit test execution
# the conan class inherits from conanfile_udsshm_unittest.py because it needs that the
# unit tests executable are available


class SecACryptoDaemonUnitTestConan(ConanCryptoDaemonUnitTest):
    name = ConanCryptoDaemonUnitTest.name + ".swe"
    description = "swe image creation for " + ConanCryptoDaemonUnitTest.name

    def build(self):
        super().build(definitions=ConanCryptoDaemonUnitTest.build_definitions)

        # Do setup steps for UTs.
        variant_id = os.environ["VARIANT_ID"]
        domain = os.environ["DOMAIN"]
        VariantDataPackageName = os.environ["VARIANTDATAPACKAGENAME"]
        ConanLockArg = os.environ.get(
            'CONAN_LOCKFILE_UNIT_TEST_RUNTIME_ARG')
        print(
            f'running ct_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        ut_setup_out = StringIO()
        print(
            f"running u_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}"
        )
        try:
            if ConanLockArg is not None:
                self.run(
                    f'{sys.executable} -u tests/SweTestFramework/ut_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} {ConanLockArg} --debug')
            else:
                self.run(
                    f'{sys.executable} -u tests/SweTestFramework/ut_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

        finally:
            self.output.warn(ut_setup_out.getvalue())

    def package(self):
        """Package all artifacts."""
        # package the _ut folder content
        self.copy(os.path.join("_ut", "*"), src=".")
