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
import paramiko
import scp
import logging

from .machine import QualificationMachine, ExecutionResult
from typing import Tuple


class RemoteConnection(object):
    def __init__(self, host, port, username, password):
        self.host = host
        self.port = port
        self.username = username
        self.password = password
        self.ssh = paramiko.SSHClient()
        self.ssh.load_system_host_keys()
        self.ssh.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        logging.getLogger("paramiko").setLevel(logging.WARNING)

    def upload(self, local_path, remote_path):
        self.ssh.connect(
            hostname=self.host,
            port=self.port,
            username=self.username,
            password=self.password,
        )
        with scp.SCPClient(self.ssh.get_transport()) as scpconn:
            scpconn.put(local_path, remote_path)
        self.ssh.close()

    def download(self, remote_path, local_path):
        err = False
        self.ssh.connect(
            hostname=self.host,
            port=self.port,
            username=self.username,
            password=self.password,
        )
        with scp.SCPClient(self.ssh.get_transport()) as scpconn:
            try:
                scpconn.get(remote_path, local_path)
            except Exception as e:
                logging.error("Error downloading file %s: %s" % (remote_path, e))
                err = True

        self.ssh.close()
        return not err

    def read_file(self, remote_path):
        self.ssh.connect(
            hostname=self.host,
            port=self.port,
            username=self.username,
            password=self.password,
        )
        with self.ssh.open_sftp() as sftp_client:
            with sftp_client.open(remote_path) as remote_file:
                try:
                    content = remote_file.read()
                except Exception as e:
                    content = ""
        self.ssh.close()
        return content

    def execute(self, cmd, env, cwd=None):
        for var in env:
            if env[var] is None:
                env.pop(var)

        if cwd is not None:
            logging.debug("Go to dir %s" % cwd)
            cmd = ("cd %s && " % cwd) + cmd
        logging.debug("Execute: %s" % cmd)
        self.ssh.connect(
            hostname=self.host,
            port=self.port,
            username=self.username,
            password=self.password,
        )
        stdin, stdout, stderr = self.ssh.exec_command(cmd, environment=env)
        stdin.close()
        exit_status = stdout.channel.recv_exit_status()
        result = stdout.read()
        err = stderr.read()
        stdout.close()
        stderr.close()
        self.ssh.close()
        return exit_status, result, err


class RemoteQualificationMachine(QualificationMachine):
    def __init__(self, connection):
        self.connection = connection
        self.cwd = "/tmp/qualification"

    @staticmethod
    def escape_argument(arg):
        if " " in arg:
            arg = '"' + arg + '"'
        return arg

    def execute(
        self, executable_path: str, args: list = [], env: dict = {}
    ) -> ExecutionResult:
        qname = self.cwd + "/" + "qualification_bin"
        self.connection.execute("rm -rf %s" % self.cwd, {})
        self.connection.execute("mkdir %s" % self.cwd, {})
        self.connection.upload(executable_path, qname)
        self.connection.execute("chmod +x %s" % qname, {})
        args_esc = []
        for arg in args:
            arg = self.escape_argument(arg)
            args_esc.append(arg)
        code, result, _ = self.connection.execute(
            "%s %s" % (qname, " ".join(args_esc)), env, self.cwd
        )
        return code, result.decode("utf-8")

    def download(self, src: str, dest: str) -> bool:
        path = self.cwd + "/" + src
        logging.debug("Trying to download %s" % path)
        return self.connection.download(path, dest)
