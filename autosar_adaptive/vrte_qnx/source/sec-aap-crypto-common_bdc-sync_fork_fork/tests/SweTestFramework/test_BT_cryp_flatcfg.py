from pytatoo.ssh.ssh_client import SshClient
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.process import Process
import test_BT_DN_cryp
from pathlib import Path
import time

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
)


class Crypto_BT(test_BT_DN_cryp.Crypto_BT):
    report_suffix = "flatcfg"

    def setUp(self):
        self.logs = []
        print("setUp()")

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
            executable_path=Path("/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon"),
            name="crypto_daemon",
            arguments=["-k", "ecucfg", "-c", "/opt/vrte/_bin/share/test/bin"],
            environment_variables={
                "LD_LIBRARY_PATH": "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib",
                "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/_bin/share/test/bin/flatcfgdata/",
            },
        )
        self.crypto_daemon_process = Process(self.ssh_client, crypto_daemon_config)

        # Copy flatbuffer file
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/etc")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/flatcfgdata/crypto__prp_class1_SWCL_flatcfg.bin /opt/vrte/crypto_daemon/etc"
        )

        # Copy the persistent keys
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/per/type2/")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/PersistentKeysRbQT/* /opt/vrte/crypto_daemon/per/type2/"
        )

        # launch the crypto daemon
        self.crypto_daemon_process.start()

        time.sleep(1)  # wait for daemon to start

    # This TC is specific for FlatCfg and thus only applicable with FlatCfg config
    def testQtKeyStorageProvider(self):
        assert self.run_test("qt_FlatCfgKeyStore"), "Test execution failed"
