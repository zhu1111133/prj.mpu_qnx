"""
Uniform interface to define a flow of events that might span over multiple TED plugins
"""
import logging
from tools.tester_daemon_com.ted_com import TedCom
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error
from tools.tester_daemon_com.ted_exm_plugin import PosixProcess, TedExmPlugin # pylint: disable=import-error

class CheckpointReport():
    PHMTEST0_PROTOTYPE0_SPECIFIER = "librb_phmtest_executable_0/rootswcomp/prototype_0"
    PHMTEST0_PROTOTYPE1_SPECIFIER = "librb_phmtest_executable_0/rootswcomp/prototype_1"
    PHMTEST0_PROTOTYPE2_SPECIFIER = "librb_phmtest_executable_0/rootswcomp/prototype_2"
    PHMTEST1_PROTOTYPE0_SPECIFIER = "librb_phmtest_executable_1/rootswcomp/prototype_0"

    """
    Type for creating a checkpoint reporting event.
    The checkpoint is reported in phmtest test plugin using a SupervisedEntity that has been creating with the given InstanceSpecifier.

    Note: InstanceSpecifier parameter is currently ignored and not yet implemented in saf-tester-daemon

    :param CheckpointId: The id of the checkpoint to report
    :param instanceSpecifier: The specifier to use for creating the SupervisedEntity
    """
    def __init__(self, CheckpointId : int, instanceSpecifier : str = PHMTEST0_PROTOTYPE0_SPECIFIER):
        self.checkpointId = CheckpointId
        self.instanceSpecifier = instanceSpecifier

class Delay():
    """
    Type for creating delay in saf-tester-daemon execution.
    saf-tester-daemon internal command queue execution will halt for a specified amount of time.

    :param delayInMs: The delay in ms to wait
    """
    def __init__(self, delayInMs : int):
        self.delayInMs = delayInMs

class ProcessEvent():
    """
    Type for creating a posix process event

    :param asrPath: The name of the process (AUTOSAR Path)
    :param processStateId: The id of the process state (refer to ted_exm_plugin.py for the id definition)
    :param fgStatePath: The name of the function group state (AUTOSAR Path)
    """
    def __init__(self, asrPath : str, processStateId : int, fgStatePath : str):
        self.process = PosixProcess(asrPath, processStateId, fgStatePath)

class ProcessQueueOverflow():
    """
    Type for creating a queue overflow event
    """
    def __init__(self):
        pass

class TedFacade:
    """
    This is a facade that allows to define a sequence of events which may be implemented
    across multiple TED plugins.
    The events are entered into a single command queue in TED, allowing their execution in exact sequence.

    :Example:

        >>> ted : TedFacade = get_ted_facade
        >>> event_flow = []
        >>> event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
        >>> event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
        >>> event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
        >>> event_flow.append(Delay(5))
        >>> event_flow.append(CheckpointReport(CheckpointId=10))
        >>> event_flow.append(ProcessQueueOverflow())
        >>> event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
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
        for event in events:
            if isinstance(event, CheckpointReport):
                self.__ted_core.enter_plugin_mode("phm")
                self.__logger.debug("Adding checkpoint " + str(event.checkpointId) + " for " + event.instanceSpecifier)
                self.__com_phm_plugin.add_checkpoint_to_cmd_queue(event.checkpointId, event.instanceSpecifier)
                self.__ted_core.exit_plugin_mode("phm")
            elif isinstance(event, Delay):
                self.__ted_core.enter_plugin_mode("phm")
                self.__logger.debug("Adding delay " + str(event.delayInMs) + "ms")
                self.__com_phm_plugin.add_delay_to_cmd_queue(event.delayInMs)
                self.__ted_core.exit_plugin_mode("phm")
            elif isinstance(event, ProcessEvent):
                self.__ted_core.enter_plugin_mode("exm")
                self.__logger.debug("Adding process event")
                self.__exm_plugin.add_posix_process(event.process)
                self.__ted_core.exit_plugin_mode("exm")
            elif isinstance(event, ProcessQueueOverflow):
                self.__ted_core.enter_plugin_mode("exm")
                self.__logger.debug("Setting queue overflow status")
                self.__exm_plugin.setQueueOverflowStatus()
                self.__ted_core.exit_plugin_mode("exm")
            else:
                raise Exception("Unsupported event class")

    def start_flow(self, queueId : int = 0):
        """
        Start execution of a queue.
        Method may be called multiple times with different queueId to start execution of
        multiple different queues
        """
        self.__ted_core.start_cmd_queue_execution(queueId)
