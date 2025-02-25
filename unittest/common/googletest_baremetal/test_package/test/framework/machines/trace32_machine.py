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

import logging
import subprocess
import os
import tempfile
import uuid
import shutil

from .machine import QualificationMachine, ExecutionResult


class Trace32QualificationMachine(QualificationMachine):
    def __init__(self, trace32_path: str, config_file: str, cmm_file: str, cpu: str):
        self.trace32 = trace32_path
        self.config_file = config_file
        self.cmm_file = cmm_file
        self.cpu = cpu
        self.cwd = tempfile.mkdtemp()

    def __exit__(self, exc_type, exc_value, traceback):
        if self.cwd:
            shutil.rmtree(self.cwd)
            self.cwd = None

    def execute(
        self, executable_path: str, args: list = [], env: dict = {}
    ) -> ExecutionResult:
        if len(args) > 0:
            logging.warn("Ignore args!")
        if len(env) > 0:
            logging.warn("Ignore env!")

        output_log = os.path.join(self.cwd, str(uuid.uuid1()) + ".txt")
        launch_args = [
            self.trace32,
            "-c",
            self.config_file,
            "-s",
            self.cmm_file,
            self.cpu,
            executable_path,
            output_log,
        ]
        logging.debug(f"Execute: {' '.join(launch_args)}")
        p = subprocess.Popen(
            launch_args,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            cwd=self.cwd,
        )
        p.communicate()
        p.wait()
        with open(output_log, "rb") as f:
            output = f.read()
        os.remove(output_log)
        return p.returncode, output.decode("utf-8")

    def download(self, src: str, dest: str) -> bool:
        path = os.path.join(self.cwd, src)
        if not os.path.isfile(path):
            return False
        shutil.copy(path, dest)
        return True
