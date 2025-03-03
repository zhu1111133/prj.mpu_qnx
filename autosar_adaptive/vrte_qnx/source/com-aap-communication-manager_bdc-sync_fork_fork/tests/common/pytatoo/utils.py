#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

import copy
import glob
import logging
import os
import re
import shutil
import subprocess
import sys
from os import makedirs
from pathlib import Path
from typing import List, Dict, Set, Optional
from pytatoo import App, AppConfig, FsRemoteScp
from pytatoo.target.machine_client import MachineClient

logger = logging.getLogger(__name__)


class BasicConfig():  # pylint: disable=too-few-public-methods
    """
    Common base configuration for utils functions.
    """

    def __init__(self, root_dir: Path, test_type: str, test_folder_name: str, os_name: str):
        """
        Create a new instance.

        :param root_dir: Path to the repository root directory.
        :param test_type: Type of tests. Can be ut, ct, bt or bm.
        :param test_folder_name: Folder name of the tests. Can be VRTE_UT, VRTE_CT, VRTE_BT or BMs.
        :param os_name: Name of the OS that is running in QEMU. Can be Linux or Neutrino.
        """
        self.root_dir = root_dir
        self.os_name = os_name
        self.test_type = test_type
        self.test_dir = root_dir / f"_{test_type}"
        self.reports_dir = root_dir / "_test_reports" / f"_{test_type}_reports"
        self.coverage_dir = root_dir / "_test_reports" / "_codecoverage_reports"
        self.qemu_config_dir = root_dir / "tests" / test_folder_name / "scripts"
        self.logs_dir = self.test_dir / "logs"
        self.tools_dir = root_dir / f"_{test_type}_tools"
        self.test_folder_name = test_folder_name
        self.current_test_name: Optional[str] = None


def copy_config_flatcfg_files(config: BasicConfig, machine_client: MachineClient, machine: str = "") -> None:
    """
    Copy flatcfg configuration files of the individual test to the defined path.

    :param config: The basic configuration.
    :param machine_client: Instance of the machine client on which the someip_domain_gateway daemon shall run.
    :param machine: Which machine to copy config flatcfg files for, e.g. "FS1".
    """
    test_dir = f"/opt/vrte/share/tests/{config.test_folder_name}/{config.current_test_name}"

    machine_client.execute('rm -rf /opt/vrte/rb-com/etc/flat-cfg')
    machine_client.execute('mkdir -p /opt/vrte/rb-com/etc/flat-cfg')
    machine_client.execute(f"cp -r {test_dir}/flatcfg/* /opt/vrte/rb-com/etc/flat-cfg")
    # in case of using different flatcfg files for different machines
    if machine and os.path.exists(f"_{config.test_type}_fs_extra/share/tests/{config.test_folder_name}/{config.current_test_name}/bin/{machine}/flatcfg"):
        machine_client.execute(f"cp -r {test_dir}/bin/{machine}/flatcfg/* /opt/vrte/rb-com/etc/flat-cfg")
    
    # Copy the log bin in every folder
    machine_client.execute(
        f"cd /opt/vrte/rb-com/etc/flat-cfg ; PROCESSES_DIR=`ls -d */` ; for PROCESS_DIR in $PROCESSES_DIR ; do cp log_generic_process__SWCL_flatcfg.bin $PROCESS_DIR ; done")
    # Copy the gateway com client flatcfg at the correct location
    machine_client.execute(
        f"cp /opt/vrte/bin/flatcfg/comclient_com_sipgateway__SWCL_1_flatcfg.bin /opt/vrte/rb-com/etc/flat-cfg/gateway/")
    # Add read rights for others and group
    machine_client.execute(f"chmod -R og+r /opt/vrte/rb-com/etc/flat-cfg")

def copy_config_secoc_files(config: BasicConfig, machine_client: MachineClient):
    """
    Copy secoc configuration files to the defined path.

    :config: The basic configuration.
    :param machine_client: Instance of the machine client on which the files shall be copied.
    """
    machine_client.execute("mkdir -p /opt/vrte/etc/config")
    machine_client.execute(f"cp -r /opt/vrte/share/tests/{config.test_folder_name}/{config.current_test_name}/secoc/* /opt/vrte/etc/config")

def create_someip_domain_gateway_daemon(config: BasicConfig, machine_client: MachineClient, someip_domain_gateway_config: AppConfig, use_mock_someip: bool = False) -> None:
    """
    Create and return an instance of the someip domain gateway

    :param config: The basic configuration.
    :param machine_client: Instance of the machine client on which the someip_domain_gateway daemon shall run.
    :param someip_domain_gateway_config: AppConfig for the someip_domain_gateway.
    :param use_mock_someip: Flag to use the actual someip_domain_gateway or a mocked version.
    """
    someip_domain_gateway_config_tmp: AppConfig = copy.deepcopy(
        someip_domain_gateway_config)
    someip_domain_gateway_config_tmp.name = f"{machine_client.name}/{someip_domain_gateway_config_tmp.name}"

    if use_mock_someip:
        someip_domain_gateway_config_tmp.env['LD_PRELOAD'] = "/opt/vrte/lib/libsomeip_mock_server.so"
    else:
        # due to different naming conventions, find test specific someip config file
        someip_conf_search_path = f"_{config.test_type}_fs_extra/share/tests/{config.test_folder_name}/{config.current_test_name}/bin/{machine_client.name}/config/Machine*.json"
        logger.info(f"create_someip_domain_gateway_daemon: searching config by: {someip_conf_search_path}")
        someip_conf_path = glob.glob(someip_conf_search_path)
        try:
            someip_conf_name = os.path.basename(someip_conf_path[0])
            someip_domain_gateway_config_tmp.env[
                'DSOMEIP_CONFIGURATION'] = f"/opt/vrte/share/tests/{config.test_folder_name}/{config.current_test_name}/bin/{machine_client.name}/config/{someip_conf_name}"
        except IndexError:
            logger.error("No someip configuration file found")

    someip_domain_gateway_daemon = machine_client.create_daemon(
        someip_domain_gateway_config_tmp)
    return someip_domain_gateway_daemon


def create_crypto_daemon_daemon(machine_client: MachineClient, crypto_daemon_config: AppConfig) -> App:
    """
    Create and return an instance of a crypto daemon (App) 

    :param machine_client: Instance of the machine client on which the crypto daemon shall run.
    :param crypto_daemon_config: AppConfig for the crypto daemon.
    """
    crypto_daemon = machine_client.create_daemon(crypto_daemon_config)
    return crypto_daemon


def create_scapy_app(machine_client: MachineClient, working_dir: Path, test_report_xml) -> App:
    """
    Create and return an instance of a scapy App

    :param machine_client: Instance of the machine client on which the application runs.
    :param working_dir: Working directory for the scapy application.
    :param test_report_xml: Destination of the generated test report.
    """
    scapy_app_config = AppConfig(
        exe_path='/usr/bin/pytest',
        name='pytest',
        args=[
            #           '-k', '"not log and not net_delay"', # Filtering disabled as we may have log-based test for error-logging requirements.
            '-p no:cacheprovider',
            '-v',
            '-s',
            f'--junitxml="{test_report_xml}"'
        ],
        env={
            'PYTHONUNBUFFERED': '1',
            'PYTHONPATH': '/opt/scapy_utils'
        }
    )
    scapy_app: App = machine_client.create_app(scapy_app_config)
    scapy_app.working_dir = working_dir
    return scapy_app


def find_app_names(config: BasicConfig, machine: str) -> List[str]:
    """
    Find and return a list of App names for a given test at the root test location

    :param config: The basic configuration.
    :param machine: Which machine to search Apps for, e.g. "FS1".
    """
    tmp_paths = glob.glob(
        f"_{config.test_type}_fs_extra/share/tests/{config.test_folder_name}/{config.current_test_name}/bin/{machine}/*")
    app_paths = [p for p in tmp_paths if not os.path.isdir(p)]
    app_names = [os.path.basename(p) for p in app_paths]
    return app_names


def create_app(config: BasicConfig, machine_client: MachineClient, app_name: str, gtest: bool = False, benchmark: bool = False, extra_env: Dict[str, str] = dict(), report_extension: str = 'xml', index: str = "") -> App:
    """
    Create and return an instance of an App

    :param config: The basic configuration.
    :param machine_client: Instance of the machine client on which the application runs.
    :param app_name: Name of the application binary.
    :param gtest: Boolean flag to indicate if the App to be created is a googletest application.
    :param benchmark: Boolean flag to indicate if the App to be created is a google benchmark application.
    :param extra_env: Additional environment variables to be set.
    :param report_extension: If the application creates a report, this argument defines the file extension, defaulting to xml.
    :param index: Optional index value for report generation if there are multiple runs of the same test.
    """

    # setting the heap trace as a preload library in case the library exists
    preload_library=''
    if(os.path.isfile("_bin/lib/libheap_trace.so")):
        preload_library='/opt/vrte/lib/libheap_trace.so'
        
    env: Dict[str, str] = {
        'LD_LIBRARY_PATH': '/opt/vrte/lib',
        'ECUCFG_ENV_VAR_ROOTFOLDER': f'/opt/vrte/rb-com/etc/flat-cfg/{app_name.lower()}',
        **extra_env,
        'HEAP_TRACE_ENABLED_LATER': '1',
        'HEAP_TRACE': f'/opt/vrte/share/tests/{config.test_folder_name}/results/{app_name}_heap.log',
        'LD_PRELOAD': f'{preload_library}'
    }
    app_config = AppConfig(
        src_path=f"_{config.test_type}_fs_extra/share/tests/{config.test_folder_name}/{config.current_test_name}/bin/{machine_client.name}/{app_name}",
        tgt_path=f"/opt/vrte/share/tests/{config.test_folder_name}/{config.current_test_name}/bin/{machine_client.name}",
        exe_path=f"/opt/vrte/share/tests/{config.test_folder_name}/{config.current_test_name}/bin/{machine_client.name}/{app_name}",
        name=f"{machine_client.name}/{app_name}",
        env=env,
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )

    if gtest:
        app_config.args = {
            f'--gtest_output="xml:/opt/vrte/share/tests/{config.test_folder_name}/results/{config.current_test_name}_[{app_name}]_report{index}.{report_extension}"'}
    if benchmark:
        app_config.args = {
            f'--benchmark_out_format=csv --benchmark_out="/opt/vrte/share/tests/{config.test_folder_name}/results/{config.current_test_name}_{app_name}_benchmark.csv"'}

    app = machine_client.create_app(app_config)
    return app


def collect_futures_from_test_apps(test_apps: List[App]):
    """
    Collect and return all the futures from the given List of Apps.

    :param: test_apps: A list of all the Apps to collect the futures from.
    """
    futures = []
    for app in test_apps:
        futures.append(app.future)
    return futures


def keep_existing(test_list: List[str], host_base_path: Path) -> List[str]:
    """
    Filter out tests for which no folder with the same name as the test exists at host_base_path.

    :param test_list: A list of test names to be filtered.
    :param host_base_path: Base path to look for folders with the same name as the test.
    """
    return [test_name for test_name in test_list if os.path.exists(host_base_path.joinpath(test_name))]


def create_arapipcd(basic_config: BasicConfig, machine_client: MachineClient, enable_iam: bool = False, preallocate_threads = False) -> None:
    """
    Add arapipcd daemon to given machine client.
    
    :param machine_client: The machine client to add the arapipcd to.
    :param enable_iam: Start arapipcd with Iam ON (True) or OFF (False)
    """
    tgt_bin_dir = '/opt/vrte/bin'

    # setting the heap trace as a preload library in case the library exists
    preload_library=''
    if(os.path.isfile("_bin/lib/libheap_trace.so")):
        preload_library='/opt/vrte/lib/libheap_trace.so'
        
    arapipcd_config = AppConfig(
        src_path=str(Path('_bin')/'rb-com'/'bin'/'arapipcd'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/arapipcd',
        name=f'{machine_client.name}/arapipcd',
        env={
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/arapipcd',
            'LD_LIBRARY_PATH': '/opt/vrte/lib',
            'HEAP_TRACE_ENABLED_LATER': '1',
            'HEAP_TRACE': f"/opt/vrte/share/tests/{basic_config.test_folder_name}/results/{basic_config.current_test_name}_arapipcd_heap.log",
            'LD_PRELOAD': f'{preload_library}'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )

    if enable_iam:
        arapipcd_config.args.append("--use-iam")

    if preallocate_threads:
        arapipcd_config.env['PIPC_PREALLOCATE_THREADS'] = 'ON'

    arapipcd = machine_client.create_daemon(arapipcd_config)


def reset_report_dir(config: BasicConfig, clean: bool) -> None:
    """
    Remove an existing report directory if it exists.
    
    :param config: The basic configuration.
    :param clean: True if the report and coverage directories shall be removed.
    """
    if clean:
        if config.reports_dir.exists():
            shutil.rmtree(config.reports_dir)
        if config.coverage_dir.exists():
            shutil.rmtree(config.coverage_dir)

    makedirs(config.reports_dir, exist_ok=True)
    makedirs(config.coverage_dir, exist_ok=True)

    if config.logs_dir.exists():
        shutil.rmtree(config.logs_dir)
    makedirs(config.logs_dir)


def add_multicast_route(machine_client: MachineClient, ip: str) -> None:
    """
    Add a multicast route for a given machine.
    
    :param machine_client: Client to access the machine.
    :param ip: Ip address to use.
    """
    # Determine OS via SSH since QNX tests use Linux and QNX images
    stdout, _, _ = machine_client.execute("uname -sr")
    logger.info("Getting os info: %s", stdout)
    name, _ = stdout[0].split()

    action = 'Adding multicast route'
    if name == "Linux":
        linux_mcast_route_cmd = 'route add -net 224.0.0.0 netmask 240.0.0.0 eth1'
        logger.debug(f'{action}: {linux_mcast_route_cmd}')
        _, _, status = machine_client.execute(linux_mcast_route_cmd)
    elif name == "QNX":
        if ip is None:
            raise RuntimeError(f'Invalid IP for QNX machine: {ip}')
        
        qnx_mcast_route_cmd = f'route -n add 224.0.0.0 -netmask 240.0.0.0 {ip}'
        logger.debug(f'{action}: {qnx_mcast_route_cmd}')
        _, _, status = machine_client.execute(qnx_mcast_route_cmd)
    else:
        logger.error("Unknown OS!")
        status = 1

    if status != 0:
        logger.error(f'{action} failed!')


def setup_core_dumps(config: BasicConfig, machine_client: MachineClient):
    """
    Setup prerequisites for creating and analyzing core dumps.
    
    :param config: The basic configuration.
    :param machine_client: Client to access the machine.
    """
    machine_client.execute(
        '''
        rm -rf /opt/vrte/core_dumps
        mkdir -p /opt/vrte/core_dumps
        '''
    )

    if config.os_name == "Linux":
        machine_client.execute(
            '''
            echo /opt/vrte/core_dumps/%e.%p.core > /proc/sys/kernel/core_pattern
            '''
        )
    elif config.os_name == "Neutrino":
        machine_client.execute(
            '''
            /proc/boot/dumper -w -n -d /opt/vrte/core_dumps &
            '''
        )
    else:
        logger.error("Unknown OS!")


def consume_core_dumps(config: BasicConfig, machine_client: MachineClient, remote_scp: FsRemoteScp) -> None:
    """
    Download core dumps and analyse them.

    :param config: The basic configuration.
    :param machine_client: Machine client to execute commands.
    :param remote_scp: Client for remote file access.
    """
    tmp_dir = config.reports_dir / f'core_dumps_{config.os_name.lower()}'
    dump_dir = tmp_dir / config.current_test_name / machine_client.name.lower()

    try:
        remote_scp.download(Path('/opt/vrte/core_dumps/'),
                            tmp_dir, skip_last_folder=True)
        
        files = glob.glob(f"{tmp_dir}/*.*")
        if files:
            dump_dir.mkdir(parents=True, exist_ok=True)
            for file in files:
                file_name = os.path.basename(file)
                shutil.move(file, f"{dump_dir}/{file_name}")

            _print_core_dumps(config, dump_dir)
    except Exception as e:
        logger.error(str(e))
        logger.error("Failed to download core dumps.")

    machine_client.execute("rm -rf /opt/vrte/core_dumps/*")


def _print_core_dumps(config: BasicConfig, dump_dir: Path) -> None:
    """
    Print core dumps.
    
    :param config: The basic configuration.
    :param dump_dir: Path to the directory where the coredumps are in.
    """
    lib_paths = ':'.join([
        str(path)
        for path in _find_dependent_lib_paths(config)
    ])

    if config.os_name == 'Linux':
        sys_root = os.getenv('OECORE_TARGET_SYSROOT')

        if sys_root is None:
            logger.warning(
                "Couldn't print stack trace, please make sure to source the environment")
            return
        
        if os.path.exists(dump_dir):
            for filename in os.listdir(dump_dir):
                dump_file = os.path.join(dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(
                        f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = _get_executable_name_linux(dump_file)
                    if executable is not None:
                        gdb_cmd = f"x86_64-boschdenso-linux-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'thread apply all bt' -ex 'q'"
                        logger.info(
                            "Getting core dump information: %s", gdb_cmd)
                        logger.info(os.popen(gdb_cmd).read())
                    else:
                        logger.warning(
                            f"Could not find executable for: {filename}")
    elif config.os_name == 'Neutrino':
        sys_root = os.getenv('QNX_TARGET')

        if sys_root is None:
            logger.warning(
                "Couldn't print stack trace, please make sure to source the environment")
            return

        if os.path.exists(dump_dir):
            for filename in os.listdir(dump_dir):
                dump_file = os.path.join(dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(
                        f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = _get_executable_name_qnx(dump_file)
                    if executable is not None:
                        gdb_cmd = f"ntox86_64-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'thread apply all bt' -ex 'q'"
                        logger.info(
                            "Getting core dump information: %s", gdb_cmd)
                        logger.info(os.popen(gdb_cmd).read())
                    else:
                        logger.warning(
                            f"Could not find executable for: {filename}")
    else:
        logger.error("Unknown OS!")


def _find_dependent_lib_paths(config: BasicConfig) -> Set[Path]:
    """
    Find sub folders with shared libraries in it.

    :param config: The basic configuration.
    :return: Set of sub directory paths containing shared libraries.
    """
    lib_paths = set([config.root_dir / "_bin" / "lib"])

    for root, _, files in os.walk(config.tools_dir):
        for file in files:
            if file.find(".so") != -1:
                lib_paths.add(Path(root))

    return lib_paths


def _get_executable_name_qnx(coredump_file_name: str) -> Optional[str]:
    """
    Get the name of the executable that caused the core dump for QNX systems.

    :param coredump_file_name: Path to the coredump file.
    :return: The name of the executable that caused the core dump or None if it
             could not be determined.
    """
    out = subprocess.check_output(
        ('coreinfo', '-l', coredump_file_name)).decode('ascii')

    # To determine the executable name, we look for "soname: PIE"
    # and then we read the executable path from the next line that
    # looks like "path: /opt/vrte/share/tests/.../<exe>"
    # For example:
    #   0: load base: 0x0000001e08d6a000
    #         soname: PIE
    #           path: /opt/vrte/share/tests/BTs_DSOMEIP/IT_DSOMEIP_Dynamic_3_1_RequestResponse_UDP_and_TCP/bin/FS2/IT_DSOMEIP_Dynamic_3_1_RequestResponse_UDP_and_TCP_Fusion_BTs_DSOMEIP
    #       build id: (GNU) a4948928faa29a7ae99412f047755b14
    #   1: load base: 0x00000029f472e000
    #         soname: librb-aralog-if.so
    #           path: /opt/vrte/lib/librb-aralog-if.so
    #       build id: (GNU) 3edc40dae5837ec6318e384b52c0f994

    r = re.search(r"soname: PIE\s+path: (.+)\n", out)
    if r:
        executable = r.group(1)
        if "tests" not in executable:
            return executable.replace('/opt/vrte/', '_bin/rb-com/')
        else:
            return executable.replace('/opt/vrte/', '_bin/')
    return None


def _get_executable_name_linux(coredump_file_name: str) -> Optional[str]:
    """
    Get the name of the executable that caused the core dump for Linux systems.

    :param coredump_file_name: Path to the coredump file.
    :return: The name of the executable that caused the core dump or None if it
             could not be determined.
    """
    out = subprocess.check_output(['file', coredump_file_name]).decode('ascii')

    # To determine the executable path, we check the "execfn: '/opt/vrte/share/tests/.../<exe>'"
    # in the output of the file command.

    r = re.search("execfn: '(.+)', platform", out)
    if r:
        executable = r.group(1)
        if "tests" not in executable:
            return executable.replace('/opt/vrte/', '_bin/rb-com/')
        else:
            return executable.replace('/opt/vrte/', '_bin/')
    return None


def specify_variant_store(store_path: str) -> None:
    """Add the variant store to the program arguments if not already present."""
    if "-s" not in sys.argv and "--variant-store" not in sys.argv:
        sys.argv.insert(1, "--variant-store")
        sys.argv.insert(2, store_path)
