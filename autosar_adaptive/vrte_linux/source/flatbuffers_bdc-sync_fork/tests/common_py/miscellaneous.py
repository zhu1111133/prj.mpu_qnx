# copyright 2023 Robert Bosch GmbH. All rights reserved.

from datetime import datetime
from typing import List, Optional

import git
import pathlib
import subprocess


class Paths:

    @staticmethod
    def root_dir() -> pathlib.Path:
        return pathlib.Path(git.Repo(".", search_parent_directories=True).working_dir)

    @staticmethod
    def build_dir() -> pathlib.Path:
        return Paths.root_dir() / "_build"

    @staticmethod
    def bt_source_dir(name: Optional[str] = None) -> pathlib.Path:
        path = Paths.root_dir() / "tests" / "VRTE_BT"
        if name is not None:
            path /= name
        return path

    @staticmethod
    def bt_report_dir() -> pathlib.Path:
        return Paths.root_dir() / "_test_reports" / "_bt_reports"


class VrteFsCli:

    def __init__(self, pkg_dir: pathlib.Path):
        """
        :param pkg_dir: Path to vrte_fs_processor_cli package in conan cache
        """
        self._pkg_dir = pkg_dir

    @property
    def root(self) -> pathlib.Path:
        """Absolute path to root directory of package"""
        return self._pkg_dir

    @property
    def exe(self) -> pathlib.Path:
        """Absolute path to vrte_fs executable provided in package"""
        return self.root / "vrte_fs"

    @property
    def dsls(self) -> List[pathlib.Path]:
        """List of absolute paths to .ecucfgdsl files provided in package"""
        plugin_glob: str = "com.bosch.vrte.adaptive.ecucfg.dsls_*"
        dsls = list(self.root.glob(f"plugins/{plugin_glob}/dsls/*.ecucfgdsl"))
        return [self.root / dsl for dsl in dsls]

    def dsl_to_fbs(self, dsl_path: pathlib.Path, fbs_out_dir: pathlib.Path) -> pathlib.Path:
        """
        Converts an .ecucfgdsl file into a .fbs file.
        Output file name will be input file name converted to lower case.

        :param dsl_path: Path to .ecucfgdsl file obtained from this class
        :param fbs_out_dir: Path to directory to place generated .fbs file in
        :return: Absolute path to generated .fbs file
        """
        # check params
        if not fbs_out_dir.is_dir():
            raise RuntimeError(f"Parameter 'fbs_out_dir' ('{fbs_out_dir}') must point to a directory.")

        # run command
        cmd = f'{str(self.exe)} flatbuffers -dsl {str(dsl_path)} -o {str(fbs_out_dir)}'
        res = subprocess.run(cmd, shell=True, capture_output=True)

        # decode bytes into str
        out: str = res.stdout.decode("utf-8")
        err: str = res.stderr.decode("utf-8")

        # check we didn't get an error
        if res.returncode != 0:

            lines: List[str] = (out + err).replace('\r', "").split('\n')
            errors: List[str] = [e for e in lines if e.startswith("ERROR **")]
            raise RuntimeError(f"Command '{cmd}' failed with error(s): {errors}")

        # success
        return fbs_out_dir / f"{dsl_path.stem.lower()}_flatcfg.fbs"


def timestamp() -> str:
    """
    Create a timestamp of the current time in expected JUnit format.
    """
    dt = datetime.now()
    ts = dt.strftime("%Y-%m-%dT%H:%M:%S.%f")
    # %f is 6 digits, and we only want 3, so we remove last 3 characters
    return ts[:-3]


