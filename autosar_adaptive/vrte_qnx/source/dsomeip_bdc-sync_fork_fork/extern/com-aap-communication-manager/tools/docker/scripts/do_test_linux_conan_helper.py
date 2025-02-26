#! /usr/bin/python3

import datetime
import os
import re
import shutil
import subprocess
import time
from colorama import Fore, Style

CONAN_FILE = f"{os.getcwd()}/conanbuildinfo.cmake"
COM_FILES= f"{os.getcwd()}/_bin"
DOCKER_PATH = f"{os.getcwd()}/linux_tests"
SHARE_FOLDER = f"/opt/shared_folder"
VRTE_PATH = f"/opt/vrte"
VRTE_LIB_DIR = f"{VRTE_PATH}/lib"
VRTE_BIN_DIR = f"{VRTE_PATH}/bin"
VRTE_ETC_DIR = f"{VRTE_PATH}/etc"
VRTE_TEST_DIR = f"{VRTE_PATH}/share"
DOCKER_SDK_PATH = f"{DOCKER_PATH}/sdk"
DOCKER_SHARED_FOLDER = f"{DOCKER_PATH}/shared_folder"
DOCKER_SDK_LIB_DIR = f"{DOCKER_SDK_PATH}/{VRTE_LIB_DIR}"
DOCKER_SDK_BIN_DIR = f"{DOCKER_SDK_PATH}/{VRTE_BIN_DIR}"
DOCKER_SDK_ETC_DIR = f"{DOCKER_SDK_PATH}/{VRTE_ETC_DIR}"
DOCKER_SDK_TEST_DIR = f"{DOCKER_SDK_PATH}/{VRTE_TEST_DIR}"

SUBNET="com-test-net"
SUBNETMASK="192.168.111.0/24"
DOCKER_GATEWAY_ADDRESS="192.168.111.1"
DOCKER_BRIDGE_IF="br0"
SHMSIZE=500000000
MQSIZE=50000000
MQMSG_SIZE=131072

ut_list = []
ct_list = []
bt_list = []
com_example_list = []

CONAN_CRYPTO_BIN = ["CONAN_CRYPTO-DAEMON_ROOT"]

CONAN_LIB_VARS = ["CONAN_LIB_DIRS_FLATCFG-LIB", "CONAN_LIB_DIRS_SAFE-JSON-PARSER-LIB", "CONAN_LIB_DIRS_EXM-EXECUTIONCLIENT-LIB", 
                 "CONAN_LIB_DIRS_CORE-TYPES", "CONAN_LIB_DIRS_COM-SOMEIP", "CONAN_LIB_DIRS_LOG-FRAMEWORK-IF", 
                 "CONAN_LIB_DIRS_LOG-FRAMEWORK-CORE", "CONAN_LIB_DIRS_LOG-DLT-LIB", "CONAN_LIB_DIRS_SECOC-LIB",
                 "CONAN_LIB_DIRS_CRYPTO-API", "CONAN_LIB_DIRS_WOLFSSL", "CONAN_LIB_DIRS_GOOGLETEST-VRTE"]

class App:
    def __init__(self, path, name):
        self.name = name
        self.path = path
        self.flatbuffer = ""
        self.is_main = False

class MachineCfg:
    def __init__(self, id):
        self.id = id
        self.ip = "192.168.111.10"
        self.gateway_json = ""
        self.gateway_flatbuffer = ""
        self.arapipcd_flatbuffer = ""
        self.secoc_dir = ""
        self.apps = []



def show_help():
    help_str = f"""
    ./do_test_linux-conan.py OPTION

    OPTIONS:
    createImage                         - creates the docker image containing all the test applications.
                                      Before using this command, COM should be compiled with Conan.
                                      If the build was done for Yocto Linux, please make sure that an yocto base
                                      image is available locally with the tag 'yocto-image:latest'.
                                      If there is an yocto base image available locally but with a different name,
                                      please use 'docker tag <your_yocto_image:your_tag> yocto-image:latest'.
                                      For PiNTeam/Denso, the base yocto image can be obtained using:
                                            az acr login --name densovrte
                                            docker pull densovrte.azurecr.io/pinteam.eu/vrte-test-images/etas-linux
    
    stop                                - stops running containers
    clean                               - removes the created files from workarea
    run_all                             - run all the unit and integration tests
    help                                - shows this help

    Run a test by specifing the test name
    Unit tests list:
        {ut_list}
    Binary tests list:
        {bt_list}
    Component tests list:
        {ct_list}
    Com heap examples list:
        {com_example_list}
    
    If the tests lists are empty , the docker image needs to be created first
    """
    print(help_str)

def create_test_list():
    global ut_list
    global ct_list
    global bt_list
    global com_example_list

    if os.path.exists(f"{DOCKER_SDK_TEST_DIR}/tests/VRTE_UT"):
        folders = subprocess.check_output(f"ls {DOCKER_SDK_TEST_DIR}/tests/VRTE_UT", shell=True).decode("ascii").split()
        for folder in folders:
            if folder.endswith("_UT"):
                ut_list.append(folder)
    if os.path.exists(f"{DOCKER_SDK_TEST_DIR}/tests/VRTE_CT"):
        folders = subprocess.check_output(f"ls {DOCKER_SDK_TEST_DIR}/tests/VRTE_CT", shell=True).decode("ascii").split()
        for folder in folders:
            if folder.endswith("_CT"):
                ct_list.append(folder)
    if os.path.exists(f"{DOCKER_SDK_TEST_DIR}/tests/VRTE_BT"):
        folders = subprocess.check_output(f"ls {DOCKER_SDK_TEST_DIR}/tests/VRTE_BT", shell=True).decode("ascii").split()
        for folder in folders:
            if folder.startswith("BT_"):
                bt_list.append(folder)
    if os.path.exists(f"{DOCKER_SDK_TEST_DIR}/tests/examples_heap_free"):
        folders = subprocess.check_output(f"ls {DOCKER_SDK_TEST_DIR}/tests/examples_heap_free", shell=True).decode("ascii").split()
        for folder in folders:
            if folder.startswith("com_example"):
                com_example_list.append(folder)

def stop_running_containers(remove_shared_folder = True):
    print("Stop running com_test containers ...")
    running_container = subprocess.check_output("docker ps --filter ancestor=com_test -q", shell=True).decode('ascii')
    running_container += " " + subprocess.check_output("docker ps --filter ancestor=scapy -q", shell=True).decode('ascii')
    running_container = running_container.strip()
    for container in running_container.split():
        print(f"Killing container {container} ...")
        subprocess.Popen(f"docker kill {container}", shell=True).wait()

    if remove_shared_folder and os.path.exists(DOCKER_SHARED_FOLDER):
        subprocess.Popen(f"sudo rm -rf {DOCKER_SHARED_FOLDER}/*", shell=True).wait()

def copy_files(conan_vars, dest, suffix = None):
    file_content = open(CONAN_FILE, "r").read()
    for conan_var in conan_vars:
        r = re.search(f"set\({conan_var} \"(.*)\"\)", file_content)
        if r:
            src = r.group(1)
            if suffix is None:
                shutil.copytree(src, dest, dirs_exist_ok=True)
            else:
                shutil.copytree(f"{src}/{suffix}", dest, dirs_exist_ok=True)
        else:
            print(Fore.YELLOW + f"Warn: Copy files for {conan_var} failed!" + Style.RESET_ALL)

def copy_com_files():
    shutil.copytree(f"{COM_FILES}/lib", DOCKER_SDK_LIB_DIR, dirs_exist_ok=True)
    shutil.copytree(f"{COM_FILES}/rb-com/bin", DOCKER_SDK_BIN_DIR, dirs_exist_ok=True)
    shutil.copytree(f"{COM_FILES}/share", DOCKER_SDK_TEST_DIR, dirs_exist_ok=True)
    if os.path.exists(f"{COM_FILES}/share/tests/lib"):
        shutil.copytree(f"{COM_FILES}/share/tests/lib", DOCKER_SDK_LIB_DIR, dirs_exist_ok=True)

def create_env_file():
    env_file_content = f"""
export PATH={VRTE_BIN_DIR}:/bin:/usr/bin:/usr/local/bin:/usr/sbin
export LD_LIBRARY_PATH={VRTE_LIB_DIR}:/lib:/usr/lib:/usr/local/lib
"""
    env_file = open(f"{DOCKER_SDK_PATH}/{VRTE_PATH}/env.sh", "w")
    env_file.write(env_file_content)
    env_file.close()

def create_docker_img():
    file_content = open(CONAN_FILE, "r").read()
    distro = "Ubuntu"
    r = re.search(f"set\(CONAN_SETTINGS_OS_DISTRO \"(.*)\"\)", file_content)
    if r:
        distro = r.group(1)

    if distro == "Yocto":
        shutil.copy("tools/docker/dockerfiles/yocto/Dockerfile", DOCKER_PATH)
    else:
        shutil.copy("tools/docker/dockerfiles/ubuntu/Dockerfile", DOCKER_PATH)

    subprocess.Popen(f"docker build --tag com_test:latest {DOCKER_PATH}", shell=True).wait()
    subprocess.Popen(f"docker network rm {SUBNET}", shell=True).wait()
    subprocess.Popen(f"docker network create --driver=bridge -o com.docker.network.bridge.name={DOCKER_BRIDGE_IF} --gateway={DOCKER_GATEWAY_ADDRESS} --subnet={SUBNETMASK} {SUBNET}", shell=True).wait()
    subprocess.Popen(f"docker build -t scapy tools/docker/dockerfiles/scapy", shell=True).wait()

def create_test_image():
    if not os.path.exists(CONAN_FILE) or not os.path.exists(COM_FILES):
        print(Fore.RED + "Error: Conan file does not exist or Com _bin folder is missing!" + Style.RESET_ALL)
        exit(1)
    
    subprocess.Popen(f"sudo rm -rf {DOCKER_PATH}/*", shell=True).wait()
    os.makedirs(DOCKER_SHARED_FOLDER)
    os.makedirs(DOCKER_SDK_LIB_DIR)
    os.makedirs(DOCKER_SDK_BIN_DIR)
    os.makedirs(DOCKER_SDK_ETC_DIR)
    os.makedirs(DOCKER_SDK_TEST_DIR)
    copy_files(CONAN_LIB_VARS, DOCKER_SDK_LIB_DIR)
    copy_files(CONAN_CRYPTO_BIN, DOCKER_SDK_BIN_DIR, "crypto_daemon/bin")
    copy_com_files()
    create_env_file()
    subprocess.Popen(f"sudo chmod -R 777 {DOCKER_SDK_PATH}", shell=True).wait()
    create_docker_img()

def start_instance(ip, entrypoint_cmd):
    docker_cmd = f"gnome-terminal -- docker run -i \
        -v {DOCKER_SHARED_FOLDER}:{SHARE_FOLDER} \
        -v {DOCKER_SDK_PATH}/opt/vrte:/opt/vrte \
        --entrypoint /bin/bash \
        --shm-size={SHMSIZE} \
        --network={SUBNET} \
        --ip={ip} \
        --ulimit msgqueue={MQSIZE}:{MQSIZE} \
        --sysctl fs.mqueue.msgsize_max={MQMSG_SIZE} \
        --privileged \
        --rm -t com_test -c \"{entrypoint_cmd}\""
    print(docker_cmd)
    subprocess.Popen(f"{docker_cmd}", shell=True).wait()


def save_share_folder_logs(test_name):
    x = datetime.datetime.now()
    log_folder_path = f"{DOCKER_PATH}/logs/{test_name}_{x.strftime('%Y%m%d%H%M%S')}"
    os.makedirs(log_folder_path, exist_ok=True)
    shutil.copytree(DOCKER_SHARED_FOLDER, log_folder_path, dirs_exist_ok=True)

def waitForResult(timeout : int, test_name, apps, save_logs = True):
    print(f"Waiting for {test_name} to finish ...")
    result = 0
    for app in apps:
        if not app.is_main:
            continue
        while timeout > 0:
            if os.path.exists(f"{DOCKER_SHARED_FOLDER}/RESULT_{app.name}"):
                result += int(open(f"{DOCKER_SHARED_FOLDER}/RESULT_{app.name}", "r").read())
                print(f"App {app.name} from test {test_name} finished with code: {result}")
                break
            time.sleep(1)
            timeout -= 1
    
    if save_logs:
        save_share_folder_logs(test_name)

    if timeout == 0:
        print(Fore.RED + f"Test {test_name} did not finish in time" + Style.RESET_ALL)
        return 1
    return result

def get_flatbuffers(abs_test_path):
    if not os.path.exists(f"{abs_test_path}/flatcfg"):
        return dict()
    flatbuffers = dict()
    for root, _, files in os.walk(f"{abs_test_path}/flatcfg"):
        for file in files:
            if file.endswith(".bin"):
                flatbuffers[root[root.rfind("/") + 1:]] = root[root.rfind("linux_tests/sdk") + 16:]
    return flatbuffers

def get_machines_cfgs(abs_test_path, flatbuffers, is_main_str = ""):
    machine_cfgs : MachineCfg = []
    if not os.path.exists(f"{abs_test_path}/bin"):
        return machine_cfgs
    
    for machine in os.listdir(f"{abs_test_path}/bin"):
        if not os.path.isdir(f"{abs_test_path}/bin/{machine}"):
            continue
        machine_cfg = MachineCfg(machine)
        if "gateway" in flatbuffers:
            machine_cfg.gateway_flatbuffer = flatbuffers["gateway"]
        if "arapipcd" in flatbuffers:
            machine_cfg.arapipcd_flatbuffer = flatbuffers["arapipcd"]

        if os.path.exists(f"{abs_test_path}/secoc"):
            machine_cfg.secoc_dir = abs_test_path[abs_test_path.rfind("linux_tests/sdk") + 16:] + "/secoc"

        for root, _, files in os.walk(f"{abs_test_path}/bin/{machine}"):
            abs_dir = root[root.rfind("linux_tests/sdk") + 16:]
            for file in files:
                if file.endswith(".json"):
                    machine_cfg.gateway_json = os.path.join(abs_dir, file)
                    json_content = open(os.path.join(root, file), "r").read()
                    r = re.search(f"\"src_ipv4_address\": \"(.*)\"", json_content)
                    if r:
                        machine_cfg.ip = r.group(1)
                    else:
                        print(Fore.YELLOW + "Warn: Failed to get ip from json, using the default ip!" + Style.RESET_ALL)
                elif not "." in file:
                    app = App(abs_dir, file)
                    if file.lower() in flatbuffers:
                        app.flatbuffer = flatbuffers[file.lower()]
                    app.is_main = is_main_str in file
                    machine_cfg.apps.append(app)
        machine_cfgs.append(machine_cfg)

    return machine_cfgs

def get_machine_cmd(machine_cfg: MachineCfg, start_pipcd = False, use_someip_mock = False, use_iam_flag = False):
    cmd = f"""
        source /opt/vrte/env.sh
    """
    if start_pipcd:
        iam_flag = ""
        if use_iam_flag:
            iam_flag = "--use-iam"
        cmd += f"""
        export ECUCFG_ENV_VAR_ROOTFOLDER={machine_cfg.arapipcd_flatbuffer}
        arapipcd {iam_flag} 2&> {SHARE_FOLDER}/arapipcd_{machine_cfg.id}.log &
        """
    if (machine_cfg.gateway_json != "" or use_someip_mock) and machine_cfg.gateway_flatbuffer != "":
        if use_someip_mock:
            cmd += f"""
        export LD_PRELOAD=/opt/vrte/lib/libsomeip_mock_server.so
            """
        flatbuffer_folder = machine_cfg.gateway_flatbuffer[:machine_cfg.gateway_flatbuffer.rfind("/gateway")]
        cmd += f"""
        rm -rf /opt/vrte/rb-com/etc/flat-cfg
        mkdir -p /opt/vrte/rb-com/etc/flat-cfg
        cp -r {flatbuffer_folder}/* /opt/vrte/rb-com/etc/flat-cfg/
        """
        if (machine_cfg.secoc_dir != ""):
            cmd += f"""
            mkdir -p /opt/vrte/etc/config
            cp -r {machine_cfg.secoc_dir}/* /opt/vrte/etc/config/
            pushd /opt/vrte/bin
            (
                ./crypto_daemon -k seccfg -c /opt/vrte/etc/config &
            )
            popd
            """

        cmd += f"""
        cp /opt/vrte/bin/flatcfg/comclient_com_sipgateway__SWCL_1_flatcfg.bin {machine_cfg.gateway_flatbuffer}
        export ECUCFG_ENV_VAR_ROOTFOLDER={machine_cfg.gateway_flatbuffer}
        export DSOMEIP_CONFIGURATION={machine_cfg.gateway_json}
        someip_domain_gateway 2&> {SHARE_FOLDER}/someip_domain_gateway_{machine_cfg.id}.log &
        """
    for app in machine_cfg.apps:
        cmd += f"""
        (
        """
        if app.flatbuffer:
            cmd += f"""
        export ECUCFG_ENV_VAR_ROOTFOLDER={app.flatbuffer}
            """
        if app.is_main:
            cmd += f"""
        {app.path}/{app.name} --gtest_output=xml:{SHARE_FOLDER}/offline_{app.name}_test_result.xml 2>&1 | tee {SHARE_FOLDER}/{app.name}.log
        echo \$\u007bPIPESTATUS[0]\u007d > {SHARE_FOLDER}/RESULT_{app.name}
            """
        else:
            cmd += f"""
        {app.path}/{app.name} 2>&1 | tee {SHARE_FOLDER}/{app.name}.log
            """
        cmd += f"""
        ) &
        """
    cmd += f"""
        /bin/bash
    """
    return cmd

def start_scapy(specific_test, machine_id):
    scapy_ip = "192.168.111.10"
    scapy_dir = "FS1"
    if machine_id == "FS1":
        scapy_ip = "192.168.111.11"
        scapy_dir = "FS2"

    scapy_scripts_location = f"{os.getcwd()}/tests/VRTE_BT/{specific_test}/scapy"
    if '_cfg_IAM_enabled' in specific_test:
        base_test_name = specific_test.split("_cfg_IAM_enabled")[0]
        scapy_scripts_location = f"{os.getcwd()}/tests/VRTE_BT/{base_test_name}/scapy"
    scapy_utils_location=f"{os.getcwd()}/tests/common/scapy_utils"
    scapy_working_dir = f"/opt/scapy_test_scripts/{scapy_dir}"
    junit_xml_output=f"{SHARE_FOLDER}/offline_scapy_{specific_test}_{scapy_dir}_test_result.xml"
    log_file=f"{SHARE_FOLDER}/{specific_test}_{scapy_dir}_scapy.log"
    result_file=f"{SHARE_FOLDER}/RESULT_scapy_{specific_test}_{scapy_dir}"
    pytest_test_file = ""
    for file in os.listdir(f"{scapy_scripts_location}/{scapy_dir}"):
        if os.path.isfile(f"{scapy_scripts_location}/{scapy_dir}/{file}") and file.endswith(".py"):
            pytest_test_file = file
            break

    entrypoint_cmd = f"""
    pytest -p no:cacheprovider -v -s --junitxml={junit_xml_output} {pytest_test_file} > {log_file} 2>&1
    retval=\$?
    pretty_print_xml.py {junit_xml_output} > {junit_xml_output}.formatted
    mv {junit_xml_output}.formatted {junit_xml_output}
    cat {log_file}
    echo \$retval > {result_file}
    """

    scapy_docker_cmd = f"docker run --rm \
        --network={SUBNET} \
        --ip={scapy_ip} \
        --env PYTHONDONTWRITEBYTECODE=1 \
        --env PYTHONUNBUFFERED=1 \
        --env PYTHONPATH=/opt/scapy_utils \
        -v {DOCKER_SHARED_FOLDER}:{SHARE_FOLDER} \
        -v {scapy_scripts_location}:/opt/scapy_test_scripts \
        -v {scapy_utils_location}:/opt/scapy_utils \
        -w {scapy_working_dir} \
        --entrypoint /bin/bash \
        scapy -c \"{entrypoint_cmd}\""
    print(scapy_docker_cmd)
    subprocess.Popen(f"{scapy_docker_cmd}", shell=True).wait()

def run_ut(specific_test):
    test_path = f"{DOCKER_SDK_TEST_DIR}/tests/VRTE_UT/{specific_test}"
    if not os.path.exists(test_path):
        print(Fore.RED + f"Error: Test {specific_test} does not exist!" + Style.RESET_ALL)
        exit(1)

    machines_cfgs = get_machines_cfgs(test_path, {})
    cmd = get_machine_cmd(machines_cfgs[0])
    start_instance(machines_cfgs[0].ip, cmd)
    return waitForResult(60, specific_test, machines_cfgs[0].apps)


def run_ct(specific_test):
    test_path = f"{DOCKER_SDK_TEST_DIR}/tests/VRTE_CT/{specific_test}"
    if not os.path.exists(test_path):
        print(Fore.RED + f"Error: Test {specific_test} does not exist!" + Style.RESET_ALL)
        exit(1)
    
    flatbuffers = get_flatbuffers(test_path)
    machines_cfgs = get_machines_cfgs(test_path, flatbuffers)
    cmd = get_machine_cmd(machines_cfgs[0])
    start_instance(machines_cfgs[0].ip, cmd)
    return waitForResult(60, specific_test, machines_cfgs[0].apps)

def run_bt(specific_test):
    test_path = f"{DOCKER_SDK_TEST_DIR}/tests/VRTE_BT/{specific_test}"
    if not os.path.exists(test_path):
        print(Fore.RED + f"Error: Test {specific_test} does not exist!" + Style.RESET_ALL)
        exit(1)

    flatbuffers = get_flatbuffers(test_path)
    machines_cfgs = get_machines_cfgs(test_path, flatbuffers, is_main_str="_gtest")
    use_scapy = os.path.exists(f"{os.getcwd()}/tests/VRTE_BT/{specific_test}/scapy")
    use_someip_mock = "_someip_mock" in specific_test
    use_iam_flag = machines_cfgs[0].arapipcd_flatbuffer != ""

    # This might need to be extended for scapy tests with multiple configs, maybe just check for '_cfg_*'?
    if '_cfg_IAM_enabled' in specific_test:
        base_test_name = specific_test.split("_cfg_IAM_enabled")[0]
        use_scapy = os.path.exists(f"{os.getcwd()}/tests/VRTE_BT/{base_test_name}/scapy")

    result = 0

    if use_scapy:
        for index, machine_cfg in enumerate(machines_cfgs):
            is_last = index == len(machines_cfgs) - 1
            cmd = get_machine_cmd(machine_cfg, start_pipcd=True, use_iam_flag=use_iam_flag)
            start_instance(machine_cfg.ip, cmd)
            start_scapy(specific_test, machine_cfg.id)
            scapy_app = App("", "")
            scapy_app.is_main = True
            if machine_cfg.id == "FS1":
                scapy_app.name = f"scapy_{specific_test}_FS2"
            else:
                scapy_app.name = f"scapy_{specific_test}_FS1"
            result += waitForResult(300, specific_test, [scapy_app], False)
            result += waitForResult(300, specific_test, machine_cfg.apps, is_last)
            stop_running_containers(is_last)
    else:
        for machine_cfg in machines_cfgs:
            cmd = get_machine_cmd(machine_cfg, start_pipcd=True, use_someip_mock=use_someip_mock, use_iam_flag=use_iam_flag)
            start_instance(machine_cfg.ip, cmd)
        for index, machine_cfg in enumerate(machines_cfgs):
            is_last = index == len(machines_cfgs) - 1
            result += waitForResult(300, specific_test, machine_cfg.apps, is_last)
    return result

def run_com_example(specific_test):
    test_path = f"{DOCKER_SDK_TEST_DIR}/tests/examples_heap_free/{specific_test}"
    if not os.path.exists(test_path):
        print(Fore.RED + f"Error: Test {specific_test} does not exist!" + Style.RESET_ALL)
        exit(1)

    flatbuffers = get_flatbuffers(test_path)
    machines_cfgs = get_machines_cfgs(test_path, flatbuffers, is_main_str="proxy")

    result = 0

    for machine_cfg in machines_cfgs:
        cmd = get_machine_cmd(machine_cfg, start_pipcd=True)
        start_instance(machine_cfg.ip, cmd)
    for index, machine_cfg in enumerate(machines_cfgs):
        is_last = index == len(machines_cfgs) - 1
        result += waitForResult(300, specific_test, machine_cfg.apps, is_last)

    return result

def run_all_tests():
    failed_tests = []
    for ut in ut_list:
        if run_ut(ut) != 0:
            failed_tests.append(ut)
        stop_running_containers()

    for ct in ct_list:
        if run_ct(ct) != 0:
            failed_tests.append(ct)
        stop_running_containers()

    for bt in bt_list:
        print(f"Executiong bt: {bt}")
        if run_bt(bt) != 0:
            failed_tests.append(bt)
        stop_running_containers()

    for com_example in com_example_list:
        if run_com_example(com_example) != 0:
            failed_tests.append(com_example)
        stop_running_containers()

    if len(failed_tests) > 0:
        print(Fore.RED + f"Failed tests: {failed_tests}" + Style.RESET_ALL)
