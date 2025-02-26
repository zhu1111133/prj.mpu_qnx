import pytest
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig

from .launchers import launch_scapy_radar
from .utils import *

TEST_TIMEOUT = 300

test_list = [
    ('BT_API_Custom_GW_3_1', 'BT_API_Custom_GW_3_1/BT_API_Custom_GW_3_1_custom_gw_BTs_DSOMEIP'),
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
    machine_client_scapy_fs2: MachineClient,
    remove_scapy_fs2,
    ssh_scapy_fs2,
    machine_client_fs1: MachineClient,
    ssh_fs1,
    kill_apps_and_daemons_restart_arapipcd_fs1: App,
    root_test_location: str,
    os_name_fs1,
    cpu_load_fs1
    # , tcpdump_machine_client_scapy_fs3
):
    test_name = test_name_custom_gw[0]
    custom_gw=f'/opt/vrte/share/tests/{root_test_location}/{test_name_custom_gw[1]}'
    machine_client = machine_client_fs1
    machine_client_scapy = machine_client_scapy_fs2
    copy_config_flatcfg_files(machine_client, test_name, root_test_location)
    create_custom_gw_daemon(
        machine_client, 'FS1', 'MA1', test_name, root_test_location, custom_gw)
    machine_client.start_all_daemons(pullrate=0.005)
    logger.info("Starting scapy")
    scapy_report_name = f'/opt/vrte/results/{test_name}_radar_custom_gw_report.xml'
    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{root_test_location}/{test_name}/scapy_custom_gw/FS1',
        scapy_report_name
    )
    scapy_app.start()
    scapy_result = scapy_app.result()
    logger.info('Scapy done')
    assert scapy_result == 0
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2210, os_name=os_name_fs1)
