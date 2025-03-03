#!/usr/bin/python3
# ==============================================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------------------------
#  (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as well as the communication of
#  its contents to others without express authorization is prohibited. Offenders will be held
#  liable for the payment of damages. All rights reserved in the event of the grant of a patent,
#  utility model or design.
# ==============================================================================================

import testImageCreationUtilities as cu
import e2eTestImageDefines as tid
import os
from pytatoo import Process, ProcessState, ConnectionDetailsFactory, ProcessConfiguration, QemuCtrl
from pathlib import Path
from time import sleep
import sys
import traceback
from process_configuration_utility import ProcessConfigurationUtility
from process_utility import ProcessUtility

# Utility functions for connection details
def create_connection_details(port: int):
    """Create and return connection details."""
    return ConnectionDetailsFactory() \
        .with_name('qemu') \
        .with_hostname_port('127.0.0.1', port) \
        .with_username('root') \
        .with_password('root') \
        .build()

# Connection details for provider and consumer
provider_connection_details = create_connection_details(2210)
consumer_connection_details = create_connection_details(2211)
################ machine configurations end ######################

known_tests = ["test_synchronization_status_is_never_synchronized", "test_synchronization_status_is_synchronized", "test_synchronization_status_is_timeout"]


class TestResultHints:
    def __init__(self, testName, hasSpecialHandling =  False, expectNeverSynchronized = False) -> None:
        self.testName = testName
        self.hasSpecialHandling = hasSpecialHandling
        self.expectNeverSynchronized = expectNeverSynchronized


test_result_hints_per_conf = { tid.known_configurations[0] : [TestResultHints(known_tests[0]), 
                                                              TestResultHints(known_tests[1]), 
                                                              TestResultHints(known_tests[2])], 
                                tid.known_configurations[1] : [TestResultHints(known_tests[0]),
                                                                TestResultHints(known_tests[1]),
                                                                TestResultHints(known_tests[2])], 
                                tid.known_configurations[2] : [TestResultHints(known_tests[0], True, True),
                                                                TestResultHints(known_tests[1], True, True),
                                                                TestResultHints(known_tests[2], True, True)], 
                                tid.known_configurations[3] : [TestResultHints(known_tests[0], True, True),
                                                                TestResultHints(known_tests[1], True, True),
                                                                TestResultHints(known_tests[2], True, True)] }


################# tsync daemon configuration ######################
tsync_daemon_cfg = ProcessConfigurationUtility(
    executable_path=Path("/opt/vrte/bin/rb-tsyncd"),
    name="rb-tsyncd",
    environment_variables={"LD_LIBRARY_PATH": "/opt/vrte/lib/", "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/etc"},
    arguments=["-d"]
)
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
        return [
            "-i", "eth1",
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


###################### ptpd consumer configuration ##########################
timebase_id = 1
ptpd_role = 'S'
ptp_daemon_consumer_args = ptp_daemon_args(timebase_id, ptpd_role)

ptp_daemon_consumer_cfg_qnx = ProcessConfigurationUtility(
    executable_path=Path('/bin/on'),
    name="ptp_daemon_consumer",
    environment_variables={'LD_LIBRARY_PATH': '/opt/vrte/lib/'},
    arguments=ptp_daemon_consumer_args,
    actual_process_name="/opt/vrte/bin/rb-aptpd2"
)

ptp_daemon_consumer_cfg_linux = ProcessConfigurationUtility(
    executable_path=Path("/opt/vrte/bin/rb-aptpd2"),
    name="ptp_daemon_consumer",
    environment_variables={"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    arguments=ptp_daemon_consumer_args
)

###################### ptpd consumer configuration end ##########################


###################### ptpd provider configuration ##########################
timebase_id = 1
ptpd_role = 'M'
ptp_daemon_provider_args = ptp_daemon_args(timebase_id, ptpd_role)

ptp_daemon_provider_cfg_qnx = ProcessConfigurationUtility(
    executable_path=Path('/bin/on'),
    name="ptp_daemon_provider",
    environment_variables={'LD_LIBRARY_PATH': '/opt/vrte/lib/'},
    arguments=ptp_daemon_provider_args,
    actual_process_name="/opt/vrte/bin/rb-aptpd2"
)

ptp_daemon_provider_cfg_linux = ProcessConfigurationUtility(
    executable_path=Path("/opt/vrte/bin/rb-aptpd2"),
    name="ptp_daemon_provider",
    environment_variables={"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    arguments=ptp_daemon_provider_args
)

###################### ptpd provider configuration end ##########################


###################### ptpd configurations end ################################


######################## test application configurations ###################################

provider_timebase_name = "sysclock_provider"
consumer_timebase_name = "sysclock_consumer"


######################### provider application configuration ################################

provider_app_cfg = ProcessConfigurationUtility(
    executable_path=Path("/opt/vrte/bin/tsync-e2e_test"),
    name="provider_app",
    environment_variables={"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    arguments=["-o", "provider", "-t", provider_timebase_name , "-i", "-d"]
)
######################### provider application configuration end ###############################


######################### consumer application configurations ################################
consumer_app_cfg = ProcessConfigurationUtility(
    executable_path=Path("/opt/vrte/bin/tsync-e2e_test"),
    name="consumer_app",
    environment_variables={"LD_LIBRARY_PATH": "/opt/vrte/lib/"},
    arguments=["-o", "consumer", "-t", consumer_timebase_name , "-i", "-d"]
)
######################### consumer application configuration end ###############################

######################## test applications configurations end ###################################

process_outputs = {
    'provider_app': [],
    'consumer_app': [],
    'ptp_daemon_provider': [],
    'ptp_daemon_consumer': [],
    'rb-tsyncd': [],
    'default_stderr':[]
}

def general_stdout_callback(process: ProcessUtility, out: str):
    """General stdout callback."""
    context = process.process_configuration.name
    if context in process_outputs:
        process_outputs[context].append(out)
    else:
        process_outputs['default_stderr'].append(out)

def createProcess(connection_details, process_config):
    process = ProcessUtility(connection=connection_details, process_configuration=process_config)
    process.append_stdout_callback(general_stdout_callback)
    return process

def clearOut():
    """Clears the stdout/stderr storage."""
    for key in process_outputs:
        process_outputs[key].clear()

def startTarget(target_name: str):
    """starts the target"""
    target: QemuCtrl = None
    try:
        qemu_config_file = str(tid.test_image_dir) + \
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
    tsync_daemon_app = createProcess(provider_connection_details, tsync_daemon_cfg)

    ptp_daemon_provider = None

    if cu.getTargetOsName() == "Neutrino":
        ptp_daemon_provider = createProcess(provider_connection_details, ptp_daemon_provider_cfg_qnx)

    if cu.getTargetOsName() == "Linux":
        ptp_daemon_provider = createProcess(provider_connection_details, ptp_daemon_provider_cfg_linux)

    provider_app = createProcess(provider_connection_details, provider_app_cfg)

    return tsync_daemon_app, ptp_daemon_provider, provider_app

def createConsumerMachine():
    tsync_daemon_app = createProcess(consumer_connection_details, tsync_daemon_cfg)

    if cu.getTargetOsName() == "Neutrino":
        ptp_daemon_consumer = createProcess(consumer_connection_details, ptp_daemon_consumer_cfg_qnx)

    if cu.getTargetOsName() == "Linux":
        ptp_daemon_consumer = createProcess(consumer_connection_details, ptp_daemon_consumer_cfg_linux)

    consumer_app = createProcess(consumer_connection_details, consumer_app_cfg)

    return tsync_daemon_app, ptp_daemon_consumer, consumer_app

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

cu.prepareTestImagesForConfigurations()


def test_synchronization_status_is_never_synchronized():
    """
    test_spec:
        tsync_daemon and consumer application are started.
        Without an instances of ptpd, startup of the tsync cluster
        is not completed and the consumer application is reporting
        "never synchronized" (kNotSynchronizedUntilStartup).

        Handling is identical for all possible configurations
    """
    # startup
    consumerTarget = startTarget("consumer")
    providerTarget = startTarget("provider")

    tsync_daemon_app_cm, _, provider_app = createProviderMachine()
    tsync_daemon_app_pm, _, consumer_app = createConsumerMachine()

    tsync_daemon_app_pm.start()
    tsync_daemon_app_cm.start()
    sleep(1)  # start up time tsync daemon
    provider_app.start()
    consumer_app.start()

    assert tsync_daemon_app_pm.state == ProcessState.RUNNING
    assert tsync_daemon_app_cm.state == ProcessState.RUNNING
    assert consumer_app.state == ProcessState.RUNNING
    assert provider_app.state == ProcessState.RUNNING

    sleep(5)  # collecting data points

    # stop application, daemon and target
    consumer_app.stop()
    provider_app.stop()
    tsync_daemon_app_cm.stop()
    tsync_daemon_app_pm.stop()

    assert tsync_daemon_app_pm.state == ProcessState.TERMINATED
    assert tsync_daemon_app_cm.state == ProcessState.TERMINATED
    assert consumer_app.state == ProcessState.TERMINATED
    assert provider_app.state == ProcessState.TERMINATED

    consumer_app_data = parsE2ETestOutput(process_outputs['consumer_app'])
    provider_app_data = parsE2ETestOutput(process_outputs['provider_app'])
    print("Consumer App Data:", consumer_app_data)
    print("Provider App Data:", provider_app_data)

    # cleanup
    stopTarget(consumerTarget)
    stopTarget(providerTarget)

    # assert
    for i in range(0, len(consumer_app_data)):
        assert consumer_app_data[i][key_sync_status] == kTestLogTimebaseSyncStatusValueNeverSynchronized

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
        reporting "synchronized" (kSynchronized) for valid configurations.

        For invalid configurations, synchronization will never happen.
    """
    # startup
    consumerTarget = startTarget("consumer")
    providerTarget = startTarget("provider")

    tsync_daemon_app_cm, ptp_daemon_provider, provider_app = createProviderMachine()
    tsync_daemon_app_pm, ptp_daemon_consumer, consumer_app = createConsumerMachine()

    assert tsync_daemon_app_cm.state == ProcessState.INITIALIZED
    assert tsync_daemon_app_pm.state == ProcessState.INITIALIZED
    assert ptp_daemon_provider.state == ProcessState.INITIALIZED
    assert ptp_daemon_consumer.state == ProcessState.INITIALIZED
    assert provider_app.state == ProcessState.INITIALIZED
    assert consumer_app.state == ProcessState.INITIALIZED

    tsync_daemon_app_pm.start()
    tsync_daemon_app_cm.start()
    sleep(1)  # start up time tsync daemon
    assert tsync_daemon_app_pm.state == ProcessState.RUNNING
    assert tsync_daemon_app_cm.state == ProcessState.RUNNING

    ptp_daemon_provider.start()
    assert ptp_daemon_provider.state == ProcessState.RUNNING

    sleep(5)  # startup time
    ptp_daemon_consumer.start()
    sleep(5)  # startup time
    assert ptp_daemon_consumer.state == ProcessState.RUNNING

    sleep(10)  # additionally start up time

    provider_app.start()
    consumer_app.start()
    assert provider_app.state == ProcessState.RUNNING
    assert consumer_app.state == ProcessState.RUNNING

    # let the test collect some data points
    sleep(1)

    # wait a little more
    sleep(1)

    # ptpd has a sync period of 1 seconds
    sleep_time_and_minimal_number_of_data_points = 5
    # collecting data points.
    sleep(sleep_time_and_minimal_number_of_data_points+1)

    consumer_app.stop()
    provider_app.stop()
    ptp_daemon_consumer.stop()
    ptp_daemon_provider.stop()
    tsync_daemon_app_cm.stop()
    tsync_daemon_app_pm.stop()

    consumer_app_data = parsE2ETestOutput(process_outputs['consumer_app'])
    provider_app_data = parsE2ETestOutput(process_outputs['provider_app'])
    print("Consumer App Data:", consumer_app_data)
    print("Provider App Data:", provider_app_data)


    # not using stack inspection to get the test function name
    my_hints = [hint for hint in test_result_hints_per_conf[tid.flatcfg_cfg_name] if hint.testName == "test_synchronization_status_is_synchronized"]

    if len(my_hints) == 0:
        assert False

    for hint in my_hints:
        if(hint.hasSpecialHandling):
            if(hint.expectNeverSynchronized):
                    # assert
                    for i in range(0, len(consumer_app_data)):
                        assert consumer_app_data[i][key_sync_status] == kTestLogTimebaseSyncStatusValueNeverSynchronized
            else:
                # should not end up here
                assert False
        else:
            # match data points
            counter_matches = 0
            for pd in provider_app_data:
                for cd in consumer_app_data:
                    if pd[key_user_data] == cd[key_user_data] and cd[key_sync_status] == kTestLogTimebaseSyncStatusValueSynchronized:
                        counter_matches += 1

            # assert
            assert counter_matches >= sleep_time_and_minimal_number_of_data_points

    # cleanup
    stopTarget(consumerTarget)
    stopTarget(providerTarget)


def test_synchronization_status_is_timeout():
    """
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

        For invalid configurations, synchronization will never happen.

    """
    # startup
    consumerTarget = startTarget("consumer")
    providerTarget = startTarget("provider")

    tsync_daemon_app_cm, ptp_daemon_provider, provider_app = createProviderMachine()
    tsync_daemon_app_pm, ptp_daemon_consumer, consumer_app = createConsumerMachine()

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

    # time to collect some data points
    sleep(10)
    ptp_daemon_provider.stop() # what causes a timeout
    assert ptp_daemon_provider.state == ProcessState.TERMINATED
    sleep(10)

    provider_app.stop()
    consumer_app.stop()
    ptp_daemon_consumer.stop()
    tsync_daemon_app_cm.stop()
    tsync_daemon_app_pm.stop()

    consumer_app_data = parsE2ETestOutput(process_outputs['consumer_app'])
    provider_app_data = parsE2ETestOutput(process_outputs['provider_app'])
    print("Consumer App Data:", consumer_app_data)
    print("Provider App Data:", provider_app_data)

    last_sync_status = consumer_app_data[-1][key_sync_status]

    # cleanup
    stopTarget(consumerTarget)
    stopTarget(providerTarget)

    hints = test_result_hints_per_conf[tid.flatcfg_cfg_name]

    # not using stack inspection to get the test function name
    my_hints = [hint for hint in test_result_hints_per_conf[tid.flatcfg_cfg_name] if hint.testName == "test_synchronization_status_is_synchronized"]

    if len(my_hints) == 0:
        assert False

    for hint in my_hints:
        if(hint.hasSpecialHandling):
            if(hint.expectNeverSynchronized):
                # assert
                for i in range(0, len(consumer_app_data)):
                    assert consumer_app_data[i][key_sync_status] == kTestLogTimebaseSyncStatusValueNeverSynchronized
            else:
                # should never end up here.
                assert False
        else:
            assert last_sync_status == kTestLogTimebaseSyncStatusValueTimeout


test_synchronization_status_is_never_synchronized()
test_synchronization_status_is_synchronized()
test_synchronization_status_is_timeout()
