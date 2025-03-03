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
from .vsomeip_utils_qnx import SOURCE_DIR, create_client_app, create_server_app, copy_vsomeip_artifacts_to_machine


tp_test_types = [
    ('tp-subscribe-sample', 'tp-notify-sample', 800, 55680, "many_messages"),
    # ('tp-subscribe-sample', 'tp-notify-sample', 1, 4000000, "big_message"),
]


def counter_gen():
    counter = 0
    while True:
        yield counter
        counter += 1


tst_counter = counter_gen()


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
    logger.info("Starting server on machine1.")
    create_server_app(machine_client_fs1, exe_name=exe_server, config=f'../config/vsomeip-tp-service_{artifacts_subdir}.json', tp=True, nmessages=nmessages, tp_size=tp_size)
    machine_client_fs1.start_all_apps()
    # start client
    logger.info("Starting client on machine2.")
    create_client_app(machine_client_fs2, exe_name=exe_client, config=f'../config/vsomeip-tp-client_{artifacts_subdir}.json', tp=True, nmessages=nmessages, tp_size=tp_size)
    machine_client_fs2.start_all_apps()
    logger.info("Starting scapy")
    vsomeip_test_name = f'BT_{exe_client}_{exe_server}_{artifacts_subdir}_vsomeip_{next(tst_counter)}'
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
    download_and_validate_cpu_meter_files(source_file='/cpu_load.dat', test_name=vsomeip_test_name, port=2210, os_name=os_name_fs1)
    download_and_validate_cpu_meter_files(source_file='/cpu_load.dat', test_name=vsomeip_test_name, port=2211, os_name=os_name_fs2)
    machine_client_fs1.execute("rm -rf /cpu_load.dat")
    machine_client_fs2.execute("rm -rf /cpu_load.dat")
