#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# Copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

"""
Uniform interface to define a flow of events that might span over multiple TED plugins
"""
from enum import Enum
import logging
from tools.tester_daemon_com.ted_com import TedCom
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error
from tools.tester_daemon_com.ted_exm_plugin import PosixProcess, TedExmPlugin # pylint: disable=import-error

PHMTEST0_PROTOTYPE0_SPECIFIER = "librb_phmtest_executable_0/rootswcomp/prototype_0"
PHMTEST0_PROTOTYPE1_SPECIFIER = "librb_phmtest_executable_0/rootswcomp/prototype_1"
PHMTEST0_PROTOTYPE2_SPECIFIER = "librb_phmtest_executable_0/rootswcomp/prototype_2"
PHMTEST1_PROTOTYPE0_SPECIFIER = "librb_phmtest_executable_1/rootswcomp/prototype_0"
STM_PROTOTYPE0_SPECIFIER = "stm_fake_executable/stm_fake_rootSwCompProto/prototype_0"
EXM_PROTOTYPE0_SPECIFIER = "exm_fake_executable/exm_fake_rootSwCompProto/prototype_0"

class CheckpointReport():
    """
    Type for creating a checkpoint reporting event.
    The checkpoint is reported in phmtest test plugin using a SupervisedEntity that has been creating with the given InstanceSpecifier.

    :param CheckpointId: The id of the checkpoint to report
    :param instanceSpecifier: The specifier to use for creating the SupervisedEntity
    """
    def __init__(self, CheckpointId : int, instanceSpecifier : str = PHMTEST0_PROTOTYPE0_SPECIFIER):
        self.checkpointId = CheckpointId
        self.instanceSpecifier = instanceSpecifier

class CheckpointReportInLoop():
    """
    Type for creating a checkpoint reporting event in a loop.
    The checkpoint is reported in phmtest test plugin using a SupervisedEntity that has been creating with the given InstanceSpecifier.

    :param CheckpointId: The id of the checkpoint to report
    :param checkpoints: List of checkpoints to report
    :param times: The number of iterations for the checkpoint to be reported
    :param delayInMs: delay time after reporting checkpoints
    :param busyWaitInMs: busy wait time after reporting checkpoints
    :param instanceSpecifier: The specifier to use for creating the SupervisedEntity
    """
    def __init__(self, CheckpointId : int = None, checkpoints : list = None, times : int = 1, delayInMs : int = 0, busyWaitInMs : int = 0, instanceSpecifier : str = PHMTEST0_PROTOTYPE0_SPECIFIER):
        self.checkpointId = CheckpointId
        self.checkpoints = checkpoints
        self.times = times
        self.delayInMs = delayInMs
        self.busyWaitInMs = busyWaitInMs
        self.instanceSpecifier = instanceSpecifier
        # Can provide either single checkpoint or list of checkpoints, but not both
        assert not (self.checkpointId != None and self.checkpoints != None)
        # Can use either delay or busy waiting but not both
        assert not (self.delayInMs > 0 and self.busyWaitInMs > 0)

    def getCheckpoints(self):
        """
        Get the list of checkpoints ids that shall be reported
        """
        if self.checkpointId != None:
            return [self.checkpointId]
        else:
            return self.checkpoints
class Delay():
    """
    Type for creating delay in saf-tester-daemon execution.
    saf-tester-daemon internal command queue execution will halt for a specified amount of time.

    :param delayInMs: The delay in ms to wait
    """
    def __init__(self, delayInMs : int):
        self.delayInMs = delayInMs

class BusyWait():
    """
    Waiting for some amount of time without giving up the CPU (busy loop)
    :param busyWaitInMs: The delay to wait in ms
    """
    def __init__(self, busyWaitInMs : int):
        self.busyWaitInMs = busyWaitInMs

class ProcessEvents():
    """
    Type for creating a posix process events

    :param asrPath: The name of the process (AUTOSAR Path)
    :param fgStatePath: The name of the function group state (AUTOSAR Path)
    """
    def __init__(self, asrPath : str, events : list, fgStatePath : str):
        self.processEvents = []
        for event in events:
            self.processEvents.append(PosixProcess(asrPath, event, fgStatePath))

    def __str__(self):
        return str(self.processEvents)

class ProcessErrorCode(Enum):
    """
    Different errors that may be returned when PHM is invoking ProcessStateClient or ProcessDataBaseClient API.
    Note: The integer values need to be in sync with the error codes of the Exm API (exm::psc::ProcessStateClientErrc).
    """
    GENERAL_ERROR = 1
    COMMUNICATION_ERROR = 2
    POSIX_OVERFLOW_ERROR = 4
    NO_OS_INTERACTION_ERROR = 5
    NO_STATE_MANAGEMENT_ERROR = 6
    NO_EXM_CONFIGURATION_ERROR = 7

class ProcessErrorSource(Enum):
    """
    Definition for which API to inject the error
    """
    PROCESS_STATE_CLIENT_INIT = 0
    PROCESS_STATE_CLIENT_GET_POSIX_PROCESS = 1
    PROCESS_DATABASE_CLIENT_INIT = 2
    PROCESS_DATABASE_CLIENT_FG_LOOKUP_INVALID_ID = 3
    PROCESS_DATABASE_CLIENT_FG_LOOKUP_UNRECOVERABLE_ERROR = 4
    PROCESS_DATABASE_CLIENT_PROCESS_LOOKUP_INVALID_ID = 5
    PROCESS_DATABASE_CLIENT_PROCESS_LOOKUP_UNRECOVERABLE_ERROR = 6

class ProcessError():
    """
    Type for injecting an errors to ProcessDataBaseClient and ProcessStateClient

    :param errorSource: Defines where within the interface, the error should be injected
    :param errorCode: The error code returned by an ara::core::Result
    """
    def __init__(self, errorSource: ProcessErrorSource, errorCode : ProcessErrorCode = ProcessErrorCode.GENERAL_ERROR):
        self.errorSource = errorSource
        self.errorCode = errorCode

class TedFacade:
    """
    This is a facade that allows to define a sequence of events which may be implemented
    across multiple TED plugins.
    The events are entered into a single command queue in TED, allowing their execution in exact sequence.

    :Example:

        >>> ted : TedFacade = get_ted_facade
        >>> event_flow = []
        >>> event_flow.append(ProcessError(errorSource=ProcessErrorSource.PROCESS_STATE_CLIENT_GET_POSIX_PROCESS, errorCode=ProcessErrorCode.GENERAL_ERROR))
        >>> event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING,PROC_INITIALIZING,PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
        >>> event_flow.append(Delay(5))
        >>> event_flow.append(CheckpointReport(CheckpointId=10))
        >>> event_flow.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_RUNNING], fgStatePath=FG0_MON1_MODEA_FGSTATE))
        >>> ted.setup(event_flow)
        >>> ted.start_flow()

        :param ted_core: The core interface to send plugin-independent commands to saf-tester-daemon
        :param com_phm_plugin: The com plugin interface to send com-specific commands to saf-tester-daemon
        :param exm_plugin: The exm plugin interface to send exm-specific commands to saf-tester-daemon
    """
    def __init__(self, ted_core : TedCom, com_phm_plugin: TedComPhmPlugin, exm_plugin : TedExmPlugin):
        self.__logger = logging.getLogger(__name__)
        self.__com_phm_plugin = com_phm_plugin
        self.__exm_plugin = exm_plugin 
        self.__ted_core = ted_core

    def setup(self, events : list, queueId : int = 0):
        """
        Setup events for a specific queue.
        Method may be called multiple times with different queueId parameter.
        By default all events go to a single queue.

        Note: Multiple queues not supported yet. QueueId is ignored.
        """
        self.__logger.info("Setting up event flow for TED at port " + str(self.__ted_core.port))
        for event in events:
            if isinstance(event, CheckpointReport):
                self.__ted_core.enter_plugin_mode("phm")
                self.__logger.info("Adding checkpoint " + str(event.checkpointId) + " for " + event.instanceSpecifier)
                self.__com_phm_plugin.add_checkpoint_to_cmd_queue(event.checkpointId, event.instanceSpecifier)
                self.__ted_core.exit_plugin_mode("phm")
            elif isinstance(event, CheckpointReportInLoop):
                self.__ted_core.enter_plugin_mode("phm")
                checkpointIds = event.getCheckpoints()

                # Function for adding (busy) delay to the checkpoint sequence
                addDelayFunc = lambda: None
                message = "Adding checkpoints " + str(checkpointIds) + " " + str(event.times) + " times for " + event.instanceSpecifier
                if event.delayInMs > 0:
                    addDelayFunc = lambda: self.__com_phm_plugin.add_delay_to_cmd_queue(event.delayInMs)
                    message += " with delay " + str(event.delayInMs) + "ms"
                elif event.busyWaitInMs > 0:
                    addDelayFunc = lambda: self.__com_phm_plugin.add_busy_wait_to_cmd_queue(event.busyWaitInMs)
                    message += " with busy wait time " + str(event.busyWaitInMs) + "ms"
                else:
                    message += " with no delay"

                self.__logger.info(message)
                for _ in range(event.times):
                    for cpId in checkpointIds:
                        self.__com_phm_plugin.add_checkpoint_to_cmd_queue(cpId, event.instanceSpecifier)
                        addDelayFunc()

                self.__ted_core.exit_plugin_mode("phm")
            elif isinstance(event, Delay):
                self.__ted_core.enter_plugin_mode("phm")
                self.__logger.info("Adding delay " + str(event.delayInMs) + "ms")
                self.__com_phm_plugin.add_delay_to_cmd_queue(event.delayInMs)
                self.__ted_core.exit_plugin_mode("phm")
            elif isinstance(event, ProcessEvents):
                self.__ted_core.enter_plugin_mode("exm")
                self.__logger.info("Adding process events: " + str(event))
                for processEvent in event.processEvents:
                    self.__exm_plugin.add_posix_process(processEvent)
                self.__ted_core.exit_plugin_mode("exm")
            elif isinstance(event, ProcessError):
                self.__ted_core.enter_plugin_mode("exm")
                self.__logger.info("Injecting process error, source " + str(event.errorSource.value) +  " value: " + str(event.errorCode.value))
                self.__exm_plugin.setProcessError(event)
                self.__ted_core.exit_plugin_mode("exm")
            elif isinstance(event, BusyWait):
                self.__ted_core.enter_plugin_mode("phm")
                self.__logger.info("Adding busy wait for " + str(event.busyWaitInMs) + "ms")
                self.__com_phm_plugin.add_busy_wait_to_cmd_queue(event.busyWaitInMs)
                self.__ted_core.exit_plugin_mode("phm")
            else:
                raise Exception("Unsupported event class")

    def start_flow(self, queueId : int = 0):
        """
        Start execution of a queue.
        Method may be called multiple times with different queueId to start execution of
        multiple different queues
        """
        self.__logger.info("Starting event flow for TED at port " + str(self.__ted_core.port))
        self.__ted_core.start_cmd_queue_execution(queueId)
