from pathlib import Path
from typing import List


class common_config:
    def __init__(self):
        self.PRJDIR = Path(__file__).parent.parent.parent.resolve()
        self.SCRIPTDIR = self.PRJDIR / "tests" / "SweTestFramework"
        self.OUTDIR = self.PRJDIR / "_swe"
        self.FSEDIR = self.OUTDIR / "_fs_extra"
        self.SHRDIR = self.OUTDIR / "_share"

        self.conan_runtime_dependencies: List[str] = [
            "core-types/1.4.6@vrte-ci-prj4/stable",
            "exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/prerelease",
            "flatcfg-lib/4.0.4@vrte-ci-prj4/stable",
            "wolfssl/1.3.0@vrte-ci-prj4/stable",
            "googletest-vrte/1.12.3@vrte-ci-prj4/stable",
        ]

        self.files_for_image_assembly = {}

        self.files_for_script_prep = {
            self.SCRIPTDIR / "qemu-config.json": self.SHRDIR,
            self.SCRIPTDIR / "swe_run.py": self.SHRDIR,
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
                self.SCRIPTDIR / "test_BT_keys.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_x509.py": self.SHRDIR,
                self.SCRIPTDIR / "test_BT_cryp_flatcfg.py": self.SHRDIR,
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

        self.files_for_script_prep.update({self.SCRIPTDIR / "test_SCT.py": self.SHRDIR})


class ut_config(common_config):
    def __init__(self):
        super().__init__()

        self.files_for_script_prep.update({self.SCRIPTDIR / "test_UT.py": self.SHRDIR})

        self.files_for_image_assembly.update(
            {
                self.PRJDIR / "_bin" / "lib": self.FSEDIR / "_bin/",
                self.PRJDIR / "_bin" / "share": self.FSEDIR / "_bin/",
            }
        )
