# © [2023] DENSO CORPORATION. All rights reserved.

"""
vsomeip test launcher.
"""

import os
import subprocess
import time
import pytest
from pathlib import Path

from pytatoo.target.machine_client import MachineClient
from ..utils import logger, create_scapy_app, download_and_validate_cpu_meter_files
from .vsomeip_utils import SOURCE_DIR, SSH_IGNORE_KEY, create_client_app, create_server_app, copy_vsomeip_artifacts_to_machine

test_types = [
    # ('subscribe-sample', 'notify-sample'),
    # ('request-sample', 'response-sample'),
]


@pytest.mark.parametrize('test_type', test_types)
@pytest.mark.skipif(not os.path.exists(SOURCE_DIR), reason=f"./{SOURCE_DIR} dir containing vsomeip artifacts not present.")
def test_launch_vsomeip_client_server(
    test_type,
    machine_client_fs1: MachineClient,
    machine_client_fs2: MachineClient,
    copy_vsomeip_artifacts_fs1,
    copy_vsomeip_artifacts_fs2,
    kill_vsomeip_apps_fs1,
    kill_vsomeip_apps_fs2
    , tcpdump_machine_client_scapy_fs3
):
    """Run a server on machine 1 and a client on machine 2 according to test_type."""
    exe_client, exe_server = test_type
    # start server
    logger.info("Starting server on machine1.")
    create_server_app(machine_client_fs1, exe_name=exe_server)
    machine_client_fs1.start_all_apps()
    # start client
    logger.info("Starting client on machine2.")
    create_client_app(machine_client_fs2, exe_name=exe_client)
    machine_client_fs2.start_all_apps()
    time.sleep(20)


tp_test_types = [
    ('tp-subscribe-sample', 'tp-notify-sample', 800, 55680, "many_messages"),
    ('tp-subscribe-sample', 'tp-notify-sample', 1, 44544000, "big_message"),
]


def test_counter_gen():
    counter = 0
    while True:
        yield counter
        counter += 1


test_counter = test_counter_gen()


@pytest.mark.parametrize('test_type', tp_test_types)
@pytest.mark.skipif(not os.path.exists(SOURCE_DIR), reason=f"./{SOURCE_DIR} dir containing vsomeip artifacts not present.")
def test_launch_vsomeip_tp_client_server(
    test_type,
    machine_client_fs1: MachineClient,
    machine_client_fs2: MachineClient,
    kill_vsomeip_apps_fs1,
    kill_vsomeip_apps_fs2,
    machine_client_scapy_fs3,
    remove_scapy_fs3,
    ssh_scapy_fs3,
    cpu_load_fs1,
    os_name_fs1,
    cpu_load_fs2,
    os_name_fs2,
    root_test_location,
    request
    # , tcpdump_machine_client_scapy_fs3
):
    """Run a server on machine 1 and a client on machine 2 according to test_type."""
    exe_client, exe_server, nmessages, tp_size, artifacts_subdir = test_type
    os.system(f"rm -f {SOURCE_DIR}/vsomeip; ln -sf {artifacts_subdir} {SOURCE_DIR}/vsomeip")
    copy_vsomeip_artifacts_to_machine(machine_client_fs1)
    copy_vsomeip_artifacts_to_machine(machine_client_fs2)

    # rcv_buf_set = 'sysctl -w net.core.rmem_max=1000000'
    # snd_buf_set = 'sysctl -w net.core.wmem_max=1000000'
    # for cmd in (rcv_buf_set, snd_buf_set):
    #     for machine_client in (machine_client_fs1, machine_client_fs2):
    #         machine_client.execute(cmd)

    # Remove some unneeded tests to make room for tcpdump capture
    machine_client_scapy_fs3.execute('rm -rf /opt/BTs_DSOMEIP/BT_Dynamic_* /opt/BTs_DSOMEIP/BT_Multi* /opt/BTs_DSOMEIP/BT_Radar* /opt/BTs_DSOMEIP/BT_Static*')

    # cpu_load_fs1.snapshot(event_name = "BASELINE")
    # cpu_load_fs2.snapshot(event_name = "BASELINE")

    # start server
    logger.info("Starting server on machine1.")
    create_server_app(machine_client_fs1, exe_name=exe_server, config=f'../config/vsomeip-tp-service_{artifacts_subdir}.json', tp=True, nmessages=nmessages, tp_size=tp_size)
    machine_client_fs1.start_all_apps()
    # start client
    logger.info("Starting client on machine2.")
    create_client_app(machine_client_fs2, exe_name=exe_client, config=f'../config/vsomeip-tp-client_{artifacts_subdir}.json', tp=True, nmessages=nmessages, tp_size=tp_size)
    machine_client_fs2.start_all_apps()
    logger.info("Starting scapy")
    vsomeip_test_name = f'BT_{exe_client}_{exe_server}_{artifacts_subdir}_vsomeip_{next(test_counter)}'
    scapy_report_name = f'/opt/vrte/results/{vsomeip_test_name}_report.xml'
    scapy_app = create_scapy_app(
        machine_client_scapy_fs3,
        f'/opt/{root_test_location}/BT_API_Custom_GW_Performance_TP/test_control',
        scapy_report_name
    )
    scapy_app.start()
    logger.info('Done starting machines and scapy')
    app_result_scapy = scapy_app.result()
    assert app_result_scapy == 0
    temp_test_name = str(request.node.name)
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=vsomeip_test_name, port=2210, os_name=os_name_fs1)
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=vsomeip_test_name, port=2211, os_name=os_name_fs2)
    machine_client_fs1.execute("rm -rf /tmp/cpu_load.dat")
    machine_client_fs2.execute("rm -rf /tmp/cpu_load.dat")
