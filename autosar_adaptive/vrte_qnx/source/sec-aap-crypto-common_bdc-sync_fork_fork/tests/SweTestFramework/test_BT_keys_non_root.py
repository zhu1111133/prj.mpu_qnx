# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2023 ETAS GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

from asyncio.log import logger
import unittest
from pytatoo.ssh.ssh_client import SshClient
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.process import Process
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pytatoo.variants import Variants
from pathlib import Path
import os
import pytest
import time

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
)


class Crypto_BT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"

    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"
    ecucfg_flatcfg_path = "/opt/vrte/_bin/share/test/bin/flatcfgdata/"
    variants: Variants = Variants()
    variants.load_from_store(store_tar_gz_path=Path("variant-store.tar.gz"))
    crypto_uid = 2001
    crypto_gid = crypto_uid
    dltd_sgid = 2002
    middleware_sgid = 500
    crypto_sgid = crypto_uid
    qt_app_correct_uid = 5001
    qt_app_incorrect_uid = 6009

    per_test_app1_uid = 5001
    per_test_app2_uid = 5002
    per_KeyManager_UID = 10002

    target_os = variants.variant_data.target_info.operating_system.name

    def executeAndAssert(self, cmd):
        assert self.ssh_client is not None, "self.ssh_client not initialized"
        exit_code, _, _ = self.ssh_client.exec_command_blocking(cmd)
        assert exit_code == 0, cmd

    def setUp(self):
        self.logs = []
        print("setUp()")
        if self.target_os != "Neutrino":
            pytest.skip(
                " Access control not supported Operating systems other than QNX yet!"
            )

        # Define connection details using the pytatoo framework.
        connection_details: ConnectionDetails = (
            ConnectionDetailsFactory()
            .with_name("qemu")
            .with_hostname("localhost")
            .with_port(2210)
            .with_credentials_from_variants()
            .build()
        )

        self.connection_details = connection_details
        self.ssh_client = SshClient(self.connection_details)
        self.ssh_client.connect()

        crypto_daemon_config = ProcessConfiguration(
            executable_path=Path("/opt/vrte/crypto_daemon/bin/crypto_daemon"),
            name="crypto_daemon",
            arguments=["-k", "ecucfg", "-c", "/opt/vrte/crypto_daemon/data"],
            uid=self.crypto_uid,
            gid=self.crypto_gid,
            sgids=[self.middleware_sgid, self.dltd_sgid],
        )
        crypto_daemon_config.set_environment_variable(
            "LD_LIBRARY_PATH", self.ld_library_path
        )
        crypto_daemon_config.set_environment_variable(
            "ECUCFG_ENV_VAR_ROOTFOLDER", self.ecucfg_flatcfg_path
        )

        # not elegant but a stop gap solution until security enabled image is available as part of pytatoo
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/bin")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/crypto_daemon/bin/crypto_daemon /opt/vrte/crypto_daemon/bin/"
        )
        self.executeAndAssert("cp /opt/vrte/_bin/lib/libcrypto_api.so /opt/vrte/lib/")
        self.executeAndAssert("chown -R 0:500 /opt/vrte/lib")
        self.executeAndAssert("chmod -R 0440 /opt/vrte/lib/* ")
        self.executeAndAssert("chmod -R 0550 /opt/vrte/lib ")
        self.executeAndAssert("chmod 0777 /tmp ")

        self.crypto_daemon_process = Process(self.ssh_client, crypto_daemon_config)

        # Copy flatbuffer file
        self.executeAndAssert(
            "mv /opt/vrte/_bin/share/test/bin/crypto__PerTest_SWCL_flatcfg.bin /opt/vrte/_bin/share/test/bin/flatcfgdata/"
        )
        # Copy the persistent keys
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/per/type2/")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/PersistentKeysRbQT/* /opt/vrte/crypto_daemon/per/type2/"
        )

        # launch the crypto daemon
        self.crypto_daemon_process.start()

        time.sleep(1)  # wait for daemon to start

    def tearDown(self):
        if self.target_os != "Neutrino":
            pytest.skip(
                " Access control not supported Operating systems other than QNX yet!"
            )

        print("tearDown()")
        self.crypto_daemon_process.stop()
        self.ssh_client.close()
        for line in self.logs:
            logger.info(line)

    def run_test(self, test_binary: str, uid, process_identifier: str) -> bool:

        # do not skip for Linux if UID is root / 0
        if self.target_os != "Neutrino" and uid != 0:
            pytest.skip(
                " Access control not supported Operating systems other than QNX yet!"
            )

        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        bin_path = "/opt/vrte/_bin/share/test/bin/qt"

        xml_report_path = f"/tmp/{test_binary}.xml"

        cmd = f"export {ld_path} && export PROCESSIDENTIFIER={process_identifier} && cd {bin_path} && on -u {uid}:{uid},{self.crypto_sgid},{self.middleware_sgid},{self.dltd_sgid} ./{test_binary} --gtest_output=xml:{xml_report_path}"
        print("cmd:", cmd)
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        stdout_lines = stdout.splitlines()
        stderr_lines = stderr.splitlines()

        for line in stdout_lines:
            self.logs.append(line)

        for line in stderr_lines:
            self.logs.append(line)

        test_passed = exit_code == 0

        with FsRemoteScp(self.connection_details) as myssh:
            local_report_path = Path.cwd()
            remote_path = Path(
                os.path.dirname(xml_report_path)
            )  # Convert the remote path to a Path object
            local_path = local_report_path / "BTReports"
            file_name = os.path.basename(xml_report_path)

            myssh.download(remote_path, local_path, file_name)
            os.system(f"mkdir {local_path}/share/")
            os.system(f"cp {local_path}/tmp/* {local_path}/share/")
        return test_passed

    def testKeySlot(self):
        assert self.run_test(
            "qt_KeySlotAccessControl",
            self.qt_app_correct_uid,
            process_identifier="CryptoQTProcess",
        ), "Test execution failed"
        assert self.run_test(
            "qt_MachineKeySlotAccessControl",
            self.qt_app_incorrect_uid,
            process_identifier="CryptoQTProcess",
        ), "Test execution failed"
        assert self.run_test(
            "qt_KeySlotAccessControlWAP",
            self.qt_app_correct_uid,
            process_identifier="CryptoQTWrongAccessProcess",
        ), "Test execution failed"
        assert self.run_test(
            "qt_PersistencyMachineKeySlot",
            self.per_test_app1_uid,
            process_identifier="PerMachineKeyTestProcess",
        ), "Test execution failed"
        assert self.run_test(
            "qt_PersistencyMachineKeySecondProcess",
            self.per_test_app2_uid,
            process_identifier="PersistencyUserProcess2",
        ), "Test execution failed"
        # this is to test application keyslot
        assert self.run_test(
            "qt_PersistencyMachineKey_KeyManagerAccess",
            self.per_KeyManager_UID,
            process_identifier="KeyManagerApplicationPer",
        ), "Test execution failed"

