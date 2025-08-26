#
# Copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
#

# execute the binary tests - script must be executed in the folder where it is located

import os
import sys
import argparse
import logging
import shutil
import time
from pathlib import Path
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo.variant_management import VariantManagement
from distutils.util import strtobool

sys.path.append("./pytest/")
import lib.dia_startup_watcher as startup_watcher
from netconfig import netConfig

bt_dir = Path.cwd()
bt_logs_dir = bt_dir/"logs"
bt_reports_dir = bt_dir/"BTReports"

if __name__ == '__main__':
    logging.basicConfig(
        level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

    # Restore variant data.
    variant_management: VariantManagement = VariantManagement.instance(profiles=Path.cwd(), from_store=True)

    # target info
    target_info = variant_management.variant_data.target_info
    logging.info('os: %s v%s', target_info.operating_system.name,
                 target_info.operating_system.version)
    logging.info('architecture: %s', target_info.architecture)

    # -x : stop on 1st failing test
    PYTEST_ARGS = ""
    if target_info.operating_system.name == 'Linux':
        PYTEST_ARGS = "-v -x -m \"not unstable_on_target_linux {andLongRunningActive}\""
    if target_info.operating_system.name == 'Neutrino':
        PYTEST_ARGS = "-v -x -m \"not unstable_on_target_qnx {andLongRunningActive}\""
    PYTEST_ARGS_DEFAULT = PYTEST_ARGS.format(
        andLongRunningActive="and not longrunning")

    parser = argparse.ArgumentParser("bt_run")
    parser.add_argument(
        "--longRunning", help="execute long running tests or not", type=lambda x:bool(strtobool(x)), nargs='?', const=True, default=False)
    parser.add_argument(
        "--pytestArgs", help="additional args to pytest", default=PYTEST_ARGS_DEFAULT)
    parser.add_argument("--pytestFileOrFolder",
                        help="pytest file or folder to execute (path relative to location of this script)",
                        default="pytest/BT")
    parser.add_argument(
        "--wait", help="wait for key press before terminating QEMU", type=bool, default=False)
    args = parser.parse_args()

    # execute the long running tests if requested via command line
    if args.longRunning:
        args.pytestArgs = PYTEST_ARGS.format(andLongRunningActive="")

    # create log files dir from scratch
    if bt_logs_dir.exists():
        shutil.rmtree(bt_logs_dir)
    bt_logs_dir.mkdir()

    # create report files dir from scratch
    if bt_reports_dir.exists():
        shutil.rmtree(bt_reports_dir)
    bt_reports_dir.mkdir()

    # copy over the qcow2 image, that the original qcow2 stays unchanged
    shutil.copy(bt_dir/'qemu-disk.qcow2', bt_dir/'qemu-disk-bt-tmp.qcow2')

    # start target (QEMU)
    qemu = QemuCtrl("qemu-config.json")
    # We use the start_raw() API to start QEMU instead of start().
    # start() API starts and controls QEMU using pexpect.
    # This had some problems while executing ecu-reset use cases on Linux target.
    # For more info please refer to Problem WI #27334.
    qemu.start_raw()

    # Wait for ssh connection to be established to determine startup of qemu
    SSH_COMMAND = f'ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress} pwd > /dev/null'
    if target_info.operating_system.name == 'Neutrino':
        # we have a password on QNX image, so we need to enter password as well.
        SSH_COMMAND = 'sshpass -p \'root\' ' + SSH_COMMAND

    ATTEMPT_CTR = 0
    STARTUP_DONE = False
    while ATTEMPT_CTR < 5:
        if os.system(SSH_COMMAND) == 0:
            print('Qemu startup successful.')
            STARTUP_DONE = True
            break
        else:
            ATTEMPT_CTR += 1
            print('Still waiting for Qemu to start.')
            time.sleep(5)
    if not STARTUP_DONE:
        print('Qemu startup failed. Please see qemu.log for more information.')
        RESULT = os.system("cp execution_error.xml BTReports")
        print('cp execution_error.xml returned value:', RESULT)
        sys.exit(0)

    # Remove root pw under QNX
    if target_info.operating_system.name == 'Neutrino':
        print("\n=> Remove root pw")
        if(os.system(f"sshpass -p 'root' ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress} /opt/vrte/share/test/remove_pw.sh") == 0):
            print('ssh remove_pw.sh returned value: 0')
        else:
            print('ssh remove_pw.sh failed to remove pw')
            sys.exit(0)

    RESULT = 0
    RESULT_1 = 0
    RESULT_2 = 0

    # Wait until rb-dm is ready
    print("\n=> Wait until rb-dm and test apps are ready.")
    binaries_started = startup_watcher.waitForStartupOfSwBinUnderTest(netConfig)

    if binaries_started:
        print("rb_dm and Test app started. Starting tests.")

        # Execute BTs
        # increase it for developing purposes (check stability), default should be 1
        ROUNDS = 1
        for i in range(ROUNDS):
            print("\n=> Execute BTs (round %d of %d)" % (i+1, ROUNDS))
            command = "pytest " + args.pytestArgs + \
                      " --junitxml=BTReports/" + bt_dir.stem + "_BT_report.xml --html=BTReports/" + bt_dir.stem + "_BT_report.html " + \
                      args.pytestFileOrFolder
            RESULT_1 = os.system(command)
            if RESULT_1 != 0:
                break

        # Copy html logs
        RESULT_2 = os.system("mkdir -p /tmp/logfiles")
        print('\nmkdir -p /tmp/logfiles returned value:', RESULT_2)
        if RESULT_2 == 0:
            print("\n=> Get the logfiles from Docker")
            RESULT_2 = os.system("cp -r /tmp/logfiles logs")
            print('copy html logs returned value:', RESULT_2)
        else:
            RESULT = os.system("mkdir -p logs/logfiles")
            print('mkdir -p logfiles returned value:', RESULT)

    else:
        print("Failed to start all the required binaries. Copy logs and exit")

    # Shutdown rb-dm and test apps before copying the logs
    if not args.wait: # let the rb-dm and test apps running for developer analysis purposes if wait option is activated
        print("\n=> Shutdown rb-dm and test apps.")
        apps_to_kill = [ "rb-dm", "RbdiagServiceValidationTestApp", "RbdiagUdsservicesTestApp", "RbdiagEventmanagementTestApp" ]
        command = f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {netConfig.sshPort} root@{netConfig.ipAddress}"
        if target_info.operating_system.name == 'Neutrino':
            command += " slay -f "
        else:
            command += " killall "
        for app in apps_to_kill:
            os.system( command + app )
        time.sleep(3) # wait for applications to shutdown

    # Copy log files
    print("\n=> Get the logfiles from the Target")
    RESULT = os.system(
        f"scp -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P {netConfig.sshPort} -r root@{netConfig.ipAddress}:/tmp/*.log logs/")
    print('copy logfiles returned value:', RESULT)

    RESULT = os.system(
        f"scp -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P {netConfig.sshPort} -r root@{netConfig.ipAddress}:/opt/vrte/dia-diagnostic-manager/var logs/")
    print('copy var folders returned value:', RESULT)

    print("\n=> Get the logfiles from folder /opt/vrte/dia-diagnostic-manager/logs")
    RESULT = os.system(
        f"scp -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P {netConfig.sshPort} -r root@{netConfig.ipAddress}:/opt/vrte/dia-diagnostic-manager/logs/ logs/")
    print('copy logfiles returned value:', RESULT)

    if ((not binaries_started) or (RESULT != 0) or (RESULT_1 != 0) or (RESULT_2 != 0)):
        print("\nExecution failure")
        RESULT = os.system("cp execution_error.xml BTReports")
        print('cp execution_error.xml returned value:', RESULT)

    if args.wait:
        input("Press Enter to terminate QEMU ...")
