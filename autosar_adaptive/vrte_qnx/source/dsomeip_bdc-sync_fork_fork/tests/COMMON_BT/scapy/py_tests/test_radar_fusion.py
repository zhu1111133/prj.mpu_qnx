from .utils import *
import logging
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig
import time
import pytest


logger = logging.getLogger()

TEST_TIMEOUT = 300

test_list = [
    'BT_Dynamic_6_1_SendNotification_UDP_radar_fusion',
]

xfail_list = [
]


host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = keep_existing(test_list, host_base_path)


def execute_output(machine_client: MachineClient, cmd: str):
    out, _, _ = machine_client.execute(cmd)
    logger.info("\n" + "\n".join(out))


@pytest.mark.skip("launcher only used for debugging, not a real test")
@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", test_list)
def test_launch_radar_fusion_scapy(
    test_name,
    machine_client_fs1: MachineClient,
    kill_apps_and_daemons_restart_arapipcd_fs1: App,
    machine_client_fs2: MachineClient,
    kill_apps_and_daemons_restart_arapipcd_fs2: App,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    malloc_stats_file: str,
    os_name_fs1: str,
    os_name_fs2: str
    , tcpdump_machine_client_scapy_fs3
):
    logger = logging.getLogger() 

    for idx, machine_client in enumerate([machine_client_fs1, machine_client_fs2]):
        fs = idx + 1
        copy_config_flatcfg_files(machine_client, test_name, root_test_location)
        test_suffix = 'radar' if fs == 1 else 'fusion'
        machine_client.execute(f'echo "*** Malloc stats for {test_name}.{test_suffix} ***" >> {malloc_stats_file}')
        create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, f'FS{fs}', f'MA{fs}', test_name, root_test_location)
        machine_client.start_all_daemons(timeout=30)
        time.sleep(3) # cannot check extended log of someip on 21-11 so sleeping more here.
        if fs == 1:
            create_radar_app(machine_client, f'FS{fs}', test_name, root_test_location)
        else:
            create_fusion_app(machine_client, f'FS{fs}', test_name, root_test_location)
        machine_client.start_all_apps(timeout=30)

    logger.info("Waiting for apps to connect")
    time.sleep(5)
    execute_output(machine_client_fs2, "ping -c 1 192.168.111.10")
    logger.info("Interface down")
    execute_output(machine_client_fs1, "ifconfig eth1 down")
    execute_output(machine_client_fs1, "ifconfig")
    execute_output(machine_client_fs2, "ping -c 1 192.168.111.10")
    time.sleep(20)
    execute_output(machine_client_fs1, "ifconfig eth1 192.168.111.10 up")
    execute_output(machine_client_fs1, "ifconfig")
    execute_output(machine_client_fs1, "route add -net 224.0.0.0 netmask 240.0.0.0 eth1")
    execute_output(machine_client_fs2, "ping -c 1 192.168.111.10")
    logger.info("Waiting for apps to reconnect")
    time.sleep(30)

    logger.info("Done")
