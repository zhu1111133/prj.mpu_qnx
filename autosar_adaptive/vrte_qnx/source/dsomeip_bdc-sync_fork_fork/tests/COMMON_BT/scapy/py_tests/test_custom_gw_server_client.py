import pytest
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig

from .launchers import launch_scapy_radar
from .utils import *
from pathlib import Path
from utils.cpu_load_utils import *
from .utils import download_and_validate_cpu_meter_files

TEST_TIMEOUT = 3600

test_list = [
    ('BT_API_Custom_GW_Performance_TP', 'BT_API_Custom_GW_Performance_TP/BT_API_Custom_GW_Performance_TP_custom_gw'),
    ('BT_API_Custom_GW_Multiple_Deploy', 'BT_API_Custom_GW_Multiple_Deploy/BT_API_Custom_GW_Multiple_Deploy_custom_gw'),
    ('BT_API_Custom_GW_MulticastLoopEnabled' , 'BT_API_Custom_GW_MulticastLoopEnabled/BT_API_Custom_GW_MulticastLoopEnabled_custom_gw'),
    ('BT_API_Custom_GW_MulticastLoopDisabled' , 'BT_API_Custom_GW_MulticastLoopDisabled/BT_API_Custom_GW_MulticastLoopDisabled_custom_gw'),
]


# These sporadically fail
xfail_list = [
]

def keep_existing(test_list, host_base_path):
    '''
    Filter non-existing tests in the list.
    '''
    return [test_name_custom_gw for test_name_custom_gw in test_list if os.path.exists(os.path.join(host_base_path, test_name_custom_gw[0]))]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = keep_existing(test_list, host_base_path)
xfail_list = keep_existing(xfail_list, host_base_path)


def create_custom_gw_daemon(
    machine_client: MachineClient,
    fs,
    ma,
    test_name,
    root_test_location,
    custom_gw
):
    # due to different naming conventions, find test specific someip config file
    someip_conf_path = glob.glob(
        f"_bin/share/tests/{root_test_location}/{test_name}/bin/{fs}/config/Machine*.json")
    try:
        someip_conf_name = os.path.basename(someip_conf_path[0])
    except IndexError:
        logger.error("No someip configuration file found")
    custom_gw_path = Path(custom_gw)
    custom_gw_exe = custom_gw_path.name
    custom_gw_tgt_path = custom_gw_path.parent
    custom_gw_config = AppConfig(
        src_path=str(Path('_build')/'bin'/custom_gw_exe),
        tgt_path=str(custom_gw_tgt_path),
        exe_path=custom_gw,
        name=custom_gw_exe,
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib',
            'PROCESSIDENTIFIER': custom_gw_exe,
            'DSOMEIP_CONFIGURATION': f"/opt/vrte/share/tests/{root_test_location}/{test_name}/bin/{fs}/config/{someip_conf_name}",
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg'
        },
        args={
            '--nmessages 5',
            '--size 20000'
            # '--nmessages 800',
            # '--size 55680'
            # '--nmessages 1',
            # '--size 44544000'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    custom_gateway_daemon = machine_client.create_daemon(
        custom_gw_config
    )
    return custom_gateway_daemon


@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name_custom_gw", test_list)
def test_launch_custom_gw(
    test_name_custom_gw,
    machine_client_fs1: MachineClient,
    ssh_fs1,
    kill_apps_and_daemons_mock_fs1: App,
    machine_client_fs2: MachineClient,
    ssh_fs2,
    kill_apps_and_daemons_mock_fs2: App,
    root_test_location: str,
    machine_client_scapy_fs3,
    remove_scapy_fs3,
    ssh_scapy_fs3,
    cpu_load_fs1,
    os_name_fs1,
    cpu_load_fs2,
    os_name_fs2,
    request
    # , tcpdump_machine_client_scapy_fs3
):
    # Remove some unneeded tests to make room for tcpdump capture
    machine_client_scapy_fs3.execute('rm -rf /opt/BTs_DSOMEIP/BT_Dynamic_* /opt/BTs_DSOMEIP/BT_Multi* /opt/BTs_DSOMEIP/BT_Radar* /opt/BTs_DSOMEIP/BT_Static*')

    test_name = test_name_custom_gw[0]
    custom_gw_server=f'/opt/vrte/share/tests/{root_test_location}/{test_name_custom_gw[1]}_server_BTs_DSOMEIP'
    custom_gw_client=f'/opt/vrte/share/tests/{root_test_location}/{test_name_custom_gw[1]}_client_BTs_DSOMEIP'
    machine_client_server = machine_client_fs1
    machine_client_client = machine_client_fs2
    machine_client_scapy = machine_client_scapy_fs3

    os_name = get_os_info(machine_client=machine_client_server).name
    if os_name == 'QNX':
        command = f"sshpass -p root ssh -p 2211 root@localhost 'sysctl -w kern.sbmax=26214400; sysctl -w net.inet.udp.recvspace=4160000'"
        os.system(command)
    if os_name == 'QNX' and 'Multiple_Deploy' in test_name:
        pytest.skip("Skipping Multiple_Deploy test for QNX")

    # cpu_load_fs1.snapshot(event_name = "BASELINE")
    # cpu_load_fs2.snapshot(event_name = "BASELINE")

    copy_config_flatcfg_files(machine_client_server, test_name, root_test_location)
    app_server = create_custom_gw_daemon(
        machine_client_server, 'FS1', 'MA1', test_name, root_test_location, custom_gw_server)
    machine_client_server.start_all_daemons(pullrate=0.005)

    copy_config_flatcfg_files(machine_client_client, test_name, root_test_location)
    app_client = create_custom_gw_daemon(
        machine_client_client, 'FS2', 'MA2', test_name, root_test_location, custom_gw_client)
    machine_client_client.start_all_daemons(pullrate=0.005)

    logger.info("Starting scapy")
    scapy_report_name = f'/opt/vrte/results/{test_name}_radar_custom_gw_report.xml'
    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{root_test_location}/{test_name}/test_control',
        scapy_report_name
    )
    scapy_app.start()
    logger.info('Done starting machines and scapy')

    app_result_server = app_server.result()
    app_result_client = app_client.result()
    app_result_scapy = scapy_app.result()

    assert app_result_server == 0
    assert app_result_client == 0
    assert app_result_scapy  == 0
    temp_test_name = str(request.node.name)
    temp_test_name = temp_test_name.split("test_launch_custom_gw[test_name_custom_gw")
    temp_test_name = temp_test_name[1].replace("]", "")
    test_name = test_name + "_" + temp_test_name
    logger.info(f"Test names:{test_name} {temp_test_name}")
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2210, os_name=os_name_fs1)
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2211, os_name=os_name_fs2)
    machine_client_fs1.execute("rm -rf /tmp/cpu_load.dat")
    machine_client_fs2.execute("rm -rf /tmp/cpu_load.dat")
