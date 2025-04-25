# ============================================================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------------------------------------
# copyright (C) 2022 Robert Bosch GmbH.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
# Maintainer(s): EXTERNAL Vladislav Tsendrovskii (XC-DX/ESW4)
# ============================================================================================================

import subprocess
import os
import tempfile
import shutil

from .machine import QualificationMachine, ExecutionResult


class LocalQualificationMachine(QualificationMachine):
    def __init__(self):
        self.cwd = tempfile.mkdtemp()

    def __exit__(self, exc_type, exc_value, traceback):
        if self.cwd:
            shutil.rmtree(self.cwd)
            self.cwd = None

    def execute(
        self, executable_path: str, args: list = [], env: dict = {}
    ) -> ExecutionResult:
        environ = os.environ.copy()
        environ.update(env)
        for var in env:
            if env[var] is None:
                env.pop(var)

        p = subprocess.Popen(
            [executable_path] + args,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            env=environ,
            cwd=self.cwd,
        )
        output, err = p.communicate(bytes())
        p.wait()
        return p.returncode, output.decode("utf-8")

    def download(self, cwd_path: str, to: str) -> bool:
        path = os.path.join(self.cwd, cwd_path)
        if not os.path.isfile(path):
            return False
        shutil.copy(path, to)
        return True
