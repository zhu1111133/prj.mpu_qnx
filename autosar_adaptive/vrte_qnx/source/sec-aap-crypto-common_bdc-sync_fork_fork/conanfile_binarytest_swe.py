from six import StringIO
import os
import sys
from conanfile_binarytest import CryptoConanBinaryTest


class CryptoConanBinaryTestSwe(CryptoConanBinaryTest):
    name = CryptoConanBinaryTest.name + ".binarytest"
    description = "Qualification tests package for " + CryptoConanBinaryTest.name

    def build(self):
        super().build(definitions=CryptoConanBinaryTest.build_definitions)

        # SWE framework
        variant_id = os.environ["VARIANT_ID"]
        domain = os.environ["DOMAIN"]
        VariantDataPackageName = os.environ["VARIANTDATAPACKAGENAME"]
        ConanLockArg = os.environ.get(
            'CONAN_LOCKFILE_BINARY_TEST_RUNTIME_ARG')
        print(
            f'running ct_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}')
        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        bt_setup_out = StringIO()
        print(
            f"running u_setup.py with {sys.executable} for variant {variant_id} and domain {domain} with profiles {VariantDataPackageName}"
        )
        try:
            if ConanLockArg is not None:
                self.run(
                    f'{sys.executable} -u tests/SweTestFramework/bt_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} {ConanLockArg} --debug')
            else:
                self.run(
                    f'{sys.executable} -u tests/SweTestFramework/bt_setup.py -v {variant_id} -d {domain} -p {VariantDataPackageName} --debug')

        finally:
            self.output.warn(bt_setup_out.getvalue())

    def package(self):
        self.copy("_bin", src=os.path.join(self._bin_dir), keep_path=False)
        self.copy("_swe")
