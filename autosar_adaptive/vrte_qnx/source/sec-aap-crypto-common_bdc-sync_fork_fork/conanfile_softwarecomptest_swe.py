from six import StringIO
import os
import sys
from conanfile_softwarecomptest import CryptoConanSoftCompTest


class CryptoConanSoftCompTestSwe(CryptoConanSoftCompTest):
    name = CryptoConanSoftCompTest.name + ".softComptest"
    description = "Software component tests package for " + CryptoConanSoftCompTest.name

    def build(self):
        super().build(definitions=CryptoConanSoftCompTest.build_definitions)

        # SWE framework
        variant_id = os.environ["VARIANT_ID"]
        domain = os.environ["DOMAIN"]
        VariantDataPackageName = os.environ["VARIANTDATAPACKAGENAME"]
        ConanLockArg = os.environ.get(
            'CONAN_LOCKFILE_COMPONENT_TEST_RUNTIME_ARG')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        ct_setup_out = StringIO()
        print(
            f"running ut_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}"
        )
        try:
            if ConanLockArg is not None:
                self.run(
                    f'{sys.executable} -u tests/SweTestFramework/ct_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} {ConanLockArg} --debug')
            else:
                self.run(
                    f'{sys.executable} -u tests/SweTestFramework/ct_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

        finally:
            self.output.warn(ct_setup_out.getvalue())

    def package(self):
        self.copy("_bin", src=os.path.join(self._bin_dir), keep_path=False)
        self.copy("_swe")
