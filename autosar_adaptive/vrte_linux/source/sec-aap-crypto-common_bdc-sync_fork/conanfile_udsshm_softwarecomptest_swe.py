from six import StringIO
import os
import sys
from conanfile_udsshm_softwarecomptest import CryptoUdsShmConanSoftCompTest


class CryptoUdsShmConanSoftCompTestSwe(CryptoUdsShmConanSoftCompTest):
    name = CryptoUdsShmConanSoftCompTest.name + ".softComptest"
    description = (
        "Software component tests package for " + CryptoUdsShmConanSoftCompTest.name
    )

    def build(self):
        super().build(definitions=CryptoUdsShmConanSoftCompTest.build_definitions)

        # SWE framework
        variant_id = os.environ["VARIANT_ID"]
        domain = os.environ["DOMAIN"]
        VariantDataPackageName = os.environ["VARIANTDATAPACKAGENAME"]
        print(
            f"running swe_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}"
        )
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        ct_setup_out = StringIO()
        try:
            self.run(
                f"{sys.executable} -u tests/SweTestFramework/swe_setup.py -t CT -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug",
                output=ct_setup_out,
            )
        finally:
            self.output.warn(ct_setup_out.getvalue())

    def package(self):
        self.copy("_bin", src=os.path.join(self._bin_dir), keep_path=False)
        self.copy("_swe")
