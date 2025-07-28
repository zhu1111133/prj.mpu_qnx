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
            'core-types/1.4.6@vrte-ci-prj4/stable',
            'log-framework-if/4.0.9-rc.1@vrte-ci-prj4/prerelease',
            'googletest-vrte/1.12.3@vrte-ci-prj4/stable'
        ]

        self.files_for_image_assembly = {
        }

        self.files_for_script_prep = {
            self.SCRIPTDIR / "qemu-config.json": self.SHRDIR,
            self.SCRIPTDIR / "swe_run.py": self.SHRDIR,
            self.SCRIPTDIR / "config.py": self.SHRDIR
        }


class bt_config(common_config):
    def __init__(self):
        super().__init__()

        self.conan_runtime_dependencies.append(
            "crypto-udsshm/5.3.0-rc.1@vrte-ci-prj4/prerelease"
        )

        self.files_for_image_assembly.update({
            self.PRJDIR / "_bin" / "share" / "test" / "bin" / "qt_localReporter":
            self.FSEDIR / "_bin" / "share" / "test" / "bin",
            self.PRJDIR / "_bin" / "share" / "test" / "testObjects" / "config" / "crypto__prp_class1_SWCL_flatcfg.bin":
            self.FSEDIR / "_bin" / "share" / "test" / "testObjects" / "config",
            self.PRJDIR / "_bin" / "share" / "test" / "testObjects" / "keyfiles" / "aes128_1_secoc.bin":
            self.FSEDIR / "_bin" / "share" / "test" / "testObjects" / "keyfiles",
        })

        self.files_for_script_prep.update({
            self.SCRIPTDIR / "test_BT.py": self.SHRDIR
        })


class ut_config(common_config):
    def __init__(self):
        super().__init__()

        self.files_for_script_prep.update({
            self.SCRIPTDIR / "test_UT.py": self.SHRDIR
        })


class ct_config(common_config):
    def __init__(self):
        super().__init__()

        self.files_for_image_assembly.update(
            {
                self.PRJDIR / "_bin" / "share": self.FSEDIR / "_bin/",
            }
        )

        self.conan_runtime_dependencies.append(
            "crypto-udsshm/5.3.0-rc.1@vrte-ci-prj4/prerelease"
        )

        self.files_for_script_prep.update(
            {self.SCRIPTDIR / "test_SCT.py": self.SHRDIR})
