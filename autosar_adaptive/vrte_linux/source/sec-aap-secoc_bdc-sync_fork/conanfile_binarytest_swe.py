from six import StringIO
import os
import sys
from conanfile_binarytest import SecocLibConan

# this class builds the swe test image for binary test execution
# the conan class inherits from conanfile_udsshm_unittest.py because it needs that the
# unit tests executable are available


class SecocLibConan_BT_SWE(SecocLibConan):
    def build(self):
        super().build()
        # Do setup steps for BTs.
        variant_id = os.environ["VARIANT_ID"]
        domain = os.environ["DOMAIN"]
        VariantDataPackageName = os.environ["VARIANTDATAPACKAGENAME"]
        print(
            f"running bt_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}"
        )
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        bt_setup_out = StringIO()
        try:
            self.run(
                f"{sys.executable} -u tests/SweTestFramework/swe_setup.py --type BT -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug",
                output=bt_setup_out,
            )
        finally:
            self.output.warn(bt_setup_out.getvalue())

    def package(self):
        """Package all artifacts."""
        self.copy("_swe")
