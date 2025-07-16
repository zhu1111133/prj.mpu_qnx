#!/usr/bin/python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

import testImageCreationUtilities as cu
import testImageConstants as ic
from pytatoo.machine_client import MachineClient
from pytatoo.machine_config import MachineConfig
from pytatoo.qemu_ctrl import QemuCtrl
from pytatoo.app import AppConfig, AppState
from time import sleep
import sys
import traceback

################ machine configurations #########################
machine_configuration_provider_dict = {
    "name": "qemu",
    "ip": "127.0.0.1",
    "port": 2210,
    "username": "root",
    "password": "root",
}

machine_config_provider = MachineConfig(machine_configuration_provider_dict)

machine_configuration_consumer_dict = {
    "name": "qemu",
    "ip": "127.0.0.1",
    "port": 2211,
    "username": "root",
    "password": "root",
}

machine_config_consumer = MachineConfig(machine_configuration_consumer_dict)
################ machine configurations end ######################


################# tsync daemon configuration ######################
tsync_daemon_cfg_dict = {
    "name": "rb-tsyncd",
    "exePath": "/opt/vrte/bin/rb-tsyncd",
    "env": {"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    "args": ["-c", "/opt/vrte/etc/tsync_config.json", "-d"]
}

tsync_daemon_cfg = AppConfig.from_dict(tsync_daemon_cfg_dict)
################ tsync daemon configuration end #####################


###################### ptpd configurations ##########################
# ptpd cli
# -i <if_name> : Interface to use
# -d <domain_number> : domain number
# --global:foreground=Y : Run in foreground
# -S : Slave mode
# --ptpengine:transport=ethernet : Ethernet as transport layer, IEEE 802.3
# --ptpengine:delay_mechanism=DELAY_DISABLED : delay_mechanism, E2E delay-request-response method between slave and master. In case of autosar, the delay is provided statically via globaltimepropagationdelay.
# (Hints: --delay_mechanism : P2P port-based peer delay message mechanism. --delay_mechanism=DELAY_DISABLED )
# --ptpengine:disable_bmca=y : Disable Best Master Clock Algorithm for autosar
# --bosch:globaltimepropagationdelay=0.0 : Static global propagation delay
# -L : Default place where ptpd runs is /var/run. It tries to acquire lock. However, currently fcntl(fd, F_GETLK, &fl) always returns "Function isnt implemented" even though the locks are set previously using fcntl(fd, F_SETLK, &fl). As workaround this option ignores the locking
# --ptpengine:dot1as=1 :  Enable TransportSpecific field compatibility with 802.1AS, requires Ethernet transport


def ptp_daemon_args(timebase_id, ptpd_role):
    """
        param: timebase_id  # integer
        param: ptpd_role = #M or S
    """
    if cu.getTargetOsName() == "Neutrino":
        return [
            # "on -ad" required for qnx. See https://dev.azure.com/bosch-denso-common/VRTE-TimeManagement/_git/ptpd?path=/docs/delivery_notes/delivery_notes.rst&version=GBmain&_a=contents
            "-ad", "/opt/vrte/bin/rb-aptpd2",
            "-i", "vt1",
            "-d", f"{timebase_id}",
            f"-{ptpd_role}",
            "--global:foreground=Y",
            "--ptpengine:transport=ethernet",
            "--ptpengine:delay_mechanism=DELAY_DISABLED",
            "--ptpengine:disable_bmca=y",
            "--bosch:globaltimepropagationdelay=0.0",
            "-L",
            "ptpengine:dot1as=1"
        ]

    if cu.getTargetOsName() == "Linux":
        sys.exit("ptp_daemon_args", "to be done for",
                 cu.getTargetOsName())


###################### ptpd provider configuration ##########################
timebase_id = 42
ptpd_role = 'S'
ptp_daemon_consumer_args = ptp_daemon_args(timebase_id, ptpd_role)

ptp_daemon_consumer_cfg_dict = {
    "name": "ptp_daemon_consumer",
    "exePath": "/bin/on",   # required for qnx. See https://dev.azure.com/bosch-denso-common/VRTE-TimeManagement/_git/ptpd?path=/docs/delivery_notes/delivery_notes.rst&version=GBmain&_a=contents
    "env": {"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    "args": ptp_daemon_consumer_args
}

ptp_daemon_consumer_cfg = AppConfig.from_dict(
    ptp_daemon_consumer_cfg_dict)
###################### ptpd provider configuration end ##########################

###################### ptpd consumer configuration ##########################
timebase_id = 42
ptpd_role = 'M'

ptp_daemon_provider_args = ptp_daemon_args(timebase_id, ptpd_role)

ptp_daemon_provider_cfg_dict = {
    "name": "ptp_daemon_provider",
    "exePath": "/bin/on",   # required for qnx. See https://dev.azure.com/bosch-denso-common/VRTE-TimeManagement/_git/ptpd?path=/docs/delivery_notes/delivery_notes.rst&version=GBmain&_a=contents
    "env": {"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    "args": ptp_daemon_provider_args
}

ptp_daemon_provider_cfg = AppConfig.from_dict(
    ptp_daemon_provider_cfg_dict)
###################### ptpd consumer configuration en##########################
###################### ptpd configurations end ################################


######################## test application configurations ###################################

timebase_name = "sysclock"

######################### provider application configuration ################################

provider_app_cfg_dict = {
    "name": "provider_app",
    "exePath": "/opt/vrte/bin/tsync-e2e_test",
    "env": {"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    "args": ["-o", "provider", "-t", "sysclock", "-i", "-d"]
}

provider_app_cfg = AppConfig.from_dict(
    provider_app_cfg_dict)
######################### provider application configuration end ###############################


######################### consumer application configurations ################################
consumer_app_cfg_dict = {
    "name": "consumer_app",
    "exePath": "/opt/vrte/bin/tsync-e2e_test",
    "env": {"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    "args": ["-o", "consumer", "-t", "sysclock", "-i", "-d"]
}

consumer_app_cfg = AppConfig.from_dict(
    consumer_app_cfg_dict)
######################### consumer application configuration end ###############################

######################## test applications configurations end ###################################

# stdout/strerr storage
tsync_daemon_out: list = []
ptp_daemon_consumer_out: list = []
ptp_daemon_provider_out: list = []
provider_app_out: list = []
consumer_app_out: list = []


def tsync_daemon_out_cb(out: str):
    """"appends stdout/strerr to tsync_daemon_out"""
    tsync_daemon_out.append(out)


def ptp_daemon_consumer_out_cb(out: str):
    """"appends stdout/strerr to ptp_daemon_consumer_out"""
    ptp_daemon_consumer_out.append(out)


def ptp_daemon_provider_out_cb(out: str):
    """"appends stdout/strerr to ptp_daemon_provider_out"""
    ptp_daemon_provider_out.append(out)


def provider_app_out_cb(out: str):
    """"appends stdout/strerr to provider_app_out"""
    provider_app_out.append(out)


def consumer_app_out_cb(out: str):
    """"appends stdout/strerr to consumer_app_out"""
    consumer_app_out.append(out)


def clearOut():
    """called in tear down function.
       clears the stdout/strerr storage"""
    tsync_daemon_out.clear()
    ptp_daemon_consumer_out.clear()
    ptp_daemon_provider_out.clear()
    provider_app_out.clear()
    consumer_app_out.clear()


def startTarget(target_name: str):
    """starts the target"""
    target: QemuCtrl = None
    try:
        qemu_config_file = str(ic.test_image_dir) + \
            "_" + target_name+"/"+target_name+".json"

        target = QemuCtrl(qemu_config_file)
        target.start()
    except Exception:
        sys.exit(traceback.format_exc())
    return target  # return is needed or image will not start


def stopTarget(target: QemuCtrl):
    """stops the target"""
    try:
        clearOut()
        target.stop()
    except Exception:
        sys.exit(traceback.format_exc())


def createProviderMachine():
    """creates a machine client object and returns it"""
    machine_client = MachineClient(machine_config_provider)

    tsync_daemon_app = machine_client.create_daemon(
        tsync_daemon_cfg, tsync_daemon_out_cb)

    ptp_daemon_provider = machine_client.create_daemon(
        ptp_daemon_provider_cfg, ptp_daemon_provider_out_cb)

    provider_app = machine_client.create_app(
        provider_app_cfg, provider_app_out_cb)

    return machine_client, tsync_daemon_app, ptp_daemon_provider, provider_app


def createConsumerMachine():
    """creates a machine client object and returns it"""
    machine_client = MachineClient(machine_config_consumer)

    tsync_daemon_app = machine_client.create_daemon(
        tsync_daemon_cfg, tsync_daemon_out_cb)

    ptp_daemon_consumer = machine_client.create_daemon(
        ptp_daemon_consumer_cfg, ptp_daemon_consumer_out_cb)

    consumer_app = machine_client.create_app(
        consumer_app_cfg, consumer_app_out_cb)

    return machine_client, tsync_daemon_app, ptp_daemon_consumer, consumer_app


key_conter = "counter"
key_system_time = "system_time"
key_sync_status = "sync_status"
key_timestamp = "timestamp"
key_user_data = "user_data"

kTestLogTimebaseSyncStatusValueNeverSynchronized = "never synchronized"
kTestLogTimebaseSyncStatusValueSynchronized = "synchronized"
kTestLogTimebaseSyncStatusValueTimeout = "timeout"
TestLogTimebaseSyncStatusValueSyncToGateway = "Synchronized to gateway"


def parsE2ETestOutput(e2eTestOut: list) -> list:
    """parses the output of the tsync-e2e_test application"""

    post_fix = " :"

    keys: list = [key_conter+post_fix, key_system_time+post_fix,
                  key_sync_status+post_fix, key_timestamp+post_fix, key_user_data+post_fix]
    data: list = []
    data_point: dict = {}

    for msg in e2eTestOut:
        for key in keys:
            if key in msg:
                if not key == key_conter+post_fix:
                    tmp = str(msg).split(' : ')
                    data_point[tmp[0]] = tmp[1].strip('"').strip("\x00")
                else:
                    if len(data_point) != 0:
                        data.append(dict(data_point))
                        data_point.clear()
            if msg == "Tsync e2e test: Done.":
                if not len(data_point) == 0:
                    data.append(dict(data_point))
                    data_point.clear()

    return data


cu.prepareTestImage("provider")
cu.prepareTestImage("consumer")

def test_synchronization_status_is_never_synchronized():
    """
    test_spec:
        tsync_daemon and consumer application are started.
        Without an instances of ptpd, startup of the tsync cluster
        is not completed and the consumer application is reporting
        "never synchronized" (kNotSynchronizedUntilStartup).

        Note: The synchronization status is not yet passed to
              ara-timesync by ptpd.

        As a workaround, the user data is used to verify that the
        synchronization never took place.
    """
    # startup
    consumerTarget = startTarget("consumer")
    providerTarget = startTarget("provider")

    _, tsync_daemon_app_cm, _, provider_app = createProviderMachine()
    _, tsync_daemon_app_pm, _, consumer_app = createConsumerMachine()

    tsync_daemon_app_pm.start()
    tsync_daemon_app_cm.start()
    sleep(1)  # start up time tsync daemon
    provider_app.start()
    consumer_app.start()

    assert tsync_daemon_app_pm.state == AppState.RUNNING
    assert tsync_daemon_app_cm.state == AppState.RUNNING
    assert consumer_app.state == AppState.RUNNING
    assert provider_app.state == AppState.RUNNING

    sleep(5)  # collecting data points

    # stop application, daemon and target
    consumer_app.kill()
    provider_app.kill()
    tsync_daemon_app_cm.kill()
    tsync_daemon_app_pm.kill()

    assert tsync_daemon_app_pm.state == AppState.TERMINATED
    assert tsync_daemon_app_cm.state == AppState.TERMINATED
    assert consumer_app.state == AppState.TERMINATED
    assert provider_app.state == AppState.TERMINATED

    consumer_app_data = parsE2ETestOutput(consumer_app_out)
    provider_app_data = parsE2ETestOutput(provider_app_out)

    # that synchronization never took place, is proven by the consumer app never receiving the user data.
    # assert
    for i in range(0, len(consumer_app_data)):
        assert consumer_app_data[i][key_user_data] == ""

    stopTarget(consumerTarget)
    stopTarget(providerTarget)


def test_synchronization_status_is_synchronized():
    """
    test_spec:
        started are:
            tsync_daemon_app
            ptp_daemon_consumer
            ptp_daemon_provider
            provider_app
            consumer_app

        A complete tsync cluster is started. The consumer application is
        reporting "synchronized" (kSynchronized).

        Note: The synchronization status is not yet passed to
              ara-timesync by ptpd.

        As a workaround, the user data is used to verify that the
        synchronization took place.
    """
    # startup
    consumerTarget = startTarget("consumer")
    providerTarget = startTarget("provider")

    machine_client_cm, tsync_daemon_app_cm, ptp_daemon_provider, provider_app = createProviderMachine()
    machine_client_pm, tsync_daemon_app_pm, ptp_daemon_consumer, consumer_app = createConsumerMachine()

    tsync_daemon_app_pm.start()
    tsync_daemon_app_cm.start()
    sleep(1)  # start up time tsync daemon
    ptp_daemon_provider.start()
    sleep(5)  # startup time
    ptp_daemon_consumer.start()
    sleep(5)  # startup time

    sleep(10)  # additionally start up time

    provider_app.start()
    consumer_app.start()

    for app in machine_client_cm.apps:
        assert app.state == AppState.RUNNING

    for daemon in machine_client_cm.daemons:
        assert daemon.state == AppState.RUNNING

    for app in machine_client_pm.apps:
        assert app.state == AppState.RUNNING

    for daemon in machine_client_pm.daemons:
        assert daemon.state == AppState.RUNNING

    # ptpd has a sync period of 1 seconds (a hard coded value)
    sleep_time_and_minimal_number_of_data_points = 5
    # collecting data points.
    sleep(sleep_time_and_minimal_number_of_data_points+1)

    # kill all apps and daemons
    machine_client_cm.kill_all_apps()
    machine_client_cm.kill_all_daemons()
    machine_client_pm.kill_all_apps()
    machine_client_pm.kill_all_daemons()

    for app in machine_client_cm.apps:
        assert app.state == AppState.TERMINATED

    for daemon in machine_client_cm.daemons:
        assert daemon.state == AppState.TERMINATED

    for app in machine_client_pm.apps:
        assert app.state == AppState.TERMINATED

    for daemon in machine_client_pm.daemons:
        assert daemon.state == AppState.TERMINATED

    consumer_app_data = parsE2ETestOutput(consumer_app_out)
    provider_app_data = parsE2ETestOutput(provider_app_out)

    # that synchronization happened, is proven by comparing the provided user data with the received user data.

    # match data points
    counter_matches = 0
    for pd in provider_app_data:
        for cd in consumer_app_data:
            if pd[key_user_data] == cd[key_user_data] and cd[key_user_data] != "":
                counter_matches += 1

    # assert
    assert counter_matches >= sleep_time_and_minimal_number_of_data_points

    # cleanup
    stopTarget(consumerTarget)
    stopTarget(providerTarget)


def test_synchronization_status_is_timeout():
    """
    Note: The synchronization status is not yet passed to ara-timesync by ptpd.
    test_spec:
        started are:
            tsync_daemon_app
            ptp_daemon_consumer
            ptp_daemon_provider
            provider_app
            consumer_app

        A complete tsync cluster is started.
        ptp_daemon_provider is killed resulting in consumer_app reporting
        "timeout" (kTimeOut), since the time base was not synchronized
        within a certain time frame.

        Note: The synchronization status is not yet passed to
              ara-timesync by ptpd.

        As a workaround, the user data is used to verify that the
        a timeout took place.
    """
    # startup
    consumerTarget = startTarget("consumer")
    providerTarget = startTarget("provider")

    machine_client_cm, tsync_daemon_app_cm, ptp_daemon_provider, provider_app = createProviderMachine()
    machine_client_pm, tsync_daemon_app_pm, ptp_daemon_consumer, consumer_app = createConsumerMachine()

    tsync_daemon_app_pm.start()
    tsync_daemon_app_cm.start()
    sleep(1)  # start up time tsync daemon
    ptp_daemon_provider.start()
    sleep(5)  # startup time
    ptp_daemon_consumer.start()
    sleep(5)  # startup time

    sleep(10)  # additionally start up time

    provider_app.start()
    consumer_app.start()

    for app in machine_client_cm.apps:
        assert app.state == AppState.RUNNING

    for daemon in machine_client_cm.daemons:
        assert daemon.state == AppState.RUNNING

    for app in machine_client_pm.apps:
        assert app.state == AppState.RUNNING

    for daemon in machine_client_pm.daemons:
        assert daemon.state == AppState.RUNNING

    # ptpd has a sync period of 1 seconds (a hard coded value)
    sleep_time_and_minimal_number_of_data_points = 5
    # collecting data points.
    sleep(sleep_time_and_minimal_number_of_data_points+1)

    ptp_daemon_provider.kill()  # what causes a timeout
    sleep(sleep_time_and_minimal_number_of_data_points+3)

    assert ptp_daemon_provider.state == AppState.TERMINATED

    # kill all apps and daemons
    machine_client_cm.kill_all_apps()
    machine_client_cm.kill_all_daemons()
    machine_client_pm.kill_all_apps()
    machine_client_pm.kill_all_daemons()

    for app in machine_client_cm.apps:
        assert app.state == AppState.TERMINATED

    for daemon in machine_client_cm.daemons:
        assert daemon.state == AppState.TERMINATED

    for app in machine_client_pm.apps:
        assert app.state == AppState.TERMINATED

    for daemon in machine_client_pm.daemons:
        assert daemon.state == AppState.TERMINATED

    consumer_app_data = parsE2ETestOutput(consumer_app_out)

    # that a timeout took place, is proven by verifying that the consumer application received
    # no user data updates over a time time frame multiples lager then the synchronization period

    # match data points
    recurrence_counter = 0

    last_user_date = consumer_app_data[-1][key_user_data]
    del consumer_app_data[-1]

    for cd in reversed(consumer_app_data):
        if cd[key_user_data] == last_user_date:
            recurrence_counter += 1

    # assert
    assert recurrence_counter >= sleep_time_and_minimal_number_of_data_points

    # cleanup
    stopTarget(consumerTarget)
    stopTarget(providerTarget)


test_synchronization_status_is_never_synchronized()
test_synchronization_status_is_synchronized()
test_synchronization_status_is_timeout()
