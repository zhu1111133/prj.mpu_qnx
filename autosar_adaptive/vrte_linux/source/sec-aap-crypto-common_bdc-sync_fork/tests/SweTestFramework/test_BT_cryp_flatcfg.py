from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo.app_config import AppConfig
import test_BT_DN_cryp


class Crypto_BT(test_BT_DN_cryp.Crypto_BT):
    report_suffix = "flatcfg"

    def setUp(self):
        self.logs = []
        print("setUp()")

        machine_configuration = {
            "name": "qemu",
            "ip": "127.0.0.1",
            "port": 2210,
            "username": "root",
            "password": "root",
        }
        self.machine_config = MachineConfig(machine_configuration)
        self.machine_client = MachineClient(self.machine_config)

        crypto_appconfig = AppConfig(
            src_path="",
            tgt_path="/opt/vrte/_bin/crypto_daemon",
            exe_path="/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon",
            name="Crypto Daemon",
            args=["-k", "ecucfg", "-c", "/opt/vrte/_bin/share/test/bin"],
            env={
                "LD_LIBRARY_PATH": "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib",
                "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/_bin/share/test/bin/flatcfgdata/",
            },
        )
        self.machine_client.create_daemon(crypto_appconfig)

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
        self.machine_client.start_all_daemons()

    # This TC is specific for FlatCfg and thus only applicable with FlatCfg config
    def testQtKeyStorageProvider(self):
        assert self.run_test("qt_FlatCfgKeyStore"), "Test execution failed"
