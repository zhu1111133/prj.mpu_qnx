from pathlib import Path
from typing import List


conan_runtime_dependencies: List[str] = [
    "core-types/4.1.6@vrte-ci-prj10/stable",
    "exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable",
    "flatcfg-lib/5.3.1@vrte-ci-prj10/stable",
    "wolfssl/2.3.1@vrte-ci-prj10/stable",
    "log-framework-if/5.2.14@vrte-ci-prj10/stable",
    "googletest-vrte/1.12.8@vrte-ci-prj10/stable",
]


class common_config:
    def __init__(self):
        self.PRJDIR = Path(__file__).parent.parent.parent.resolve()
        self.SCRIPTDIR = self.PRJDIR / "tests" / "SweTestFramework"
        self.OUTDIR = self.PRJDIR / "_swe"
        self.FSEDIR = self.OUTDIR / "_fs_extra"
        self.SHRDIR = self.OUTDIR / "_share"

        self.conan_runtime_dependencies = conan_runtime_dependencies

        self.files_for_image_assembly = {}

        self.files_for_script_prep = {
            self.SCRIPTDIR / "qemu-config.json": self.SHRDIR,
        }


class bt_config(common_config):
    def __init__(self):
        super().__init__()

        self.files_for_image_assembly.update(
            {
                self.PRJDIR / "_bin" / "crypto_daemon": self.FSEDIR / "_bin/",
                self.PRJDIR / "_bin" / "lib": self.FSEDIR / "_bin/",
                self.PRJDIR / "_bin" / "share": self.FSEDIR / "_bin/",
            }
        )

        self.files_for_script_prep.update(
            {
                self.SCRIPTDIR / "test_BT_RB.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_DN.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_DN_MCP.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_DN_cryp.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_seccfg.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_keys.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_x509.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_cryp_flatcfg.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_RB_MCP.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_cerststore_option.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_DN_common.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_keys_non_root.py": self.SHRDIR,
                self.SCRIPTDIR / "validators" / "rsa_kem.py": self.SHRDIR,
                self.SCRIPTDIR / "bt_run.py": self.SHRDIR,
            }
        )


class ct_config(common_config):
    def __init__(self):
        super().__init__()

        self.files_for_image_assembly.update(
            {
                self.PRJDIR / "_bin" / "share": self.FSEDIR / "_bin/",
            }
        )

        self.files_for_script_prep.update({self.SCRIPTDIR / "test_SCT.py": self.SHRDIR,
                                           self.SCRIPTDIR / "ct_run.py": self.SHRDIR, })


class ut_config(common_config):
    def __init__(self):
        super().__init__()

        self.files_for_script_prep.update({self.SCRIPTDIR / "test_UT.py": self.SHRDIR,
                                           self.SCRIPTDIR / "ut_run.py": self.SHRDIR, })

        self.files_for_image_assembly.update(
            {
                self.PRJDIR / "_bin" / "lib": self.FSEDIR / "_bin/",
                self.PRJDIR / "_bin" / "share": self.FSEDIR / "_bin/",
            }
        )

        self.conan_runtime_dependencies.append(
            "ctc/1.0.4@vrte-ci-prj10/stable"
        )
