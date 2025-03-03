# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
"""
Checkpoint flow generator
"""
import logging
from collections import namedtuple
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error

CheckpointPartFlow = namedtuple('CheckpointPartFlow', 'Process Thread InstanceSpecifier CheckpointId DelayInMs')
"""
    Tuple for defining Checkpoint part flows

    .. note:: Process, Thread and InstanceSpecifier field is not yet supported.
"""

class FlowGenerator:
    """
    Flow Generator takes a defined Checkpoint partFlow and triggers the required communication with the comPhmPlugin.
    Construction will already initiate communication with comPhmPlugin to setup the defined partFlow.

    .. uml::

        box "Host machine user"
            participant UserScript
            participant FlowGenerator
            participant TedComPhmPlugin
        end box

        box "Target e.g. Qemu" #LightBlue
            participant PhmTestPlugin
            participant PhmLib
        end box

        UserScript --> UserScript : 1. preliminary steps for TedComPhmPlugin
        activate UserScript

        UserScript -> TedComPhmPlugin : 2. comPhmPlugin = TedComPhmPlugin(...)
        activate TedComPhmPlugin

        UserScript --> UserScript : 3. setup a Checkpoint partFlow
        UserScript -> FlowGenerator : 4. flow = FlowGenerator(comPhmPlugin, partFlow)
        activate FlowGenerator
        FlowGenerator --> TedComPhmPlugin : Setup Checkpoint Flow
            activate TedComPhmPlugin
                TedComPhmPlugin <--> PhmTestPlugin : Setup Checkpoint Flow
            return
        UserScript <-- FlowGenerator

        UserScript -> FlowGenerator : 5. flow.startFlow()
        activate FlowGenerator
            FlowGenerator --> TedComPhmPlugin : Initiate start reporting of Checkpoint Flow.
            activate TedComPhmPlugin
                TedComPhmPlugin <--> PhmTestPlugin : Initiate start reporting of Checkpoint Flow.
            return
        return

        loop For defined flow
            PhmTestPlugin -> PhmLib : ReportCheckpoint(...)
        end loop

        deactivate UserScript
        deactivate TedComPhmPlugin
        deactivate FlowGenerator

    :Example:

        >>> com_phm_plugin = TedComPhmPlugin(...) #Please check TedComPhmPlugin description.
        >>>
        >>> part_flow = []
        >>> part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/bla", CheckpointId=0, DelayInMs=10))
        >>> part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/bla", CheckpointId=1, DelayInMs=10))
        >>> part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/bla", CheckpointId=0, DelayInMs=10))
        >>> part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/bla", CheckpointId=1, DelayInMs=0))
        >>>
        >>> flowGen = FlowGenerator(com_phm_plugin)
        >>> flowGen.setup_flow(part_flow)
        >>> flowGen.start_flow()

    :param comPhmPlugin: Reference to a TedComPhmPlugin object, used for communication with phm test plugin.
    :type comPhmPlugin: TedComPhmPlugin
    """
    def __init__(self, com_phm_plugin: TedComPhmPlugin):
        self.logger = logging.getLogger(__name__)
        self.com_phm_plugin = com_phm_plugin
        self.thread_info = {} # Dictionary of thread information (key: thread name, value: list of a unique index
                              # (in the range [0, 3]), index of used Instance Specifier (in the range [0, 3])
                              # and the thread ID of OS)
        self.logger.info("Ignoring configured Process! Using Default process for PhmPlugin FlowId 0")

    def setup_flow(self, part_flow: CheckpointPartFlow):
        """
        Setup checkpoint part flow

        :param partFlow: Reference to Checkpoint Flow, which shall be reported by the phm test plugin.
        :type partFlow: CheckpointPartFlow
        """
        for checkpoint in part_flow:
            # NOTE: There is a 1:1:1:1 relationship between thread, flow, part flow and Instance Specifier!
            #       As there are currently only 4 different Instance Specifier supported by PhmPlugin we are limited
            #       to 4 threads and so forth.
            if checkpoint.Thread not in self.thread_info:
                if len(self.thread_info) < 4:
                    # Insert new element in dictionary
                    self.thread_info[checkpoint.Thread] = [len(self.thread_info), None, None]
                else:
                    self.logger.error("Only 4 threads possible due to limitation in PhmPlugin")
                    return
            part_flow_id = self.thread_info[checkpoint.Thread][0]
            self.com_phm_plugin.add_checkpoint_to_flow(part_flow_id, checkpoint.CheckpointId)
            self.com_phm_plugin.add_delay_to_flow(part_flow_id, checkpoint.DelayInMs, "F")
            if checkpoint.InstanceSpecifier >= "0" and checkpoint.InstanceSpecifier <= "3":
                instance_spec = int(checkpoint.InstanceSpecifier)
            else:
                # Default Instance Specifier is 0
                instance_spec = 0
            if None == self.thread_info[checkpoint.Thread][1]:
                # Instance Specifier not yet set for thread  -> assign it
                self.thread_info[checkpoint.Thread][1] = instance_spec
            elif self.thread_info[checkpoint.Thread][1] != instance_spec:
                # 1:1:1:1 relationship not fulfilled
                self.logger.error("More than 1 Instance Specifier assigned to thread")
                return

    def start_flow(self):
        """
        Start the defined partFlow, which leads to call of SupervisedEntity::ReportCheckpoint() calls
        via the comPhmPlugin.
        """
        self.com_phm_plugin.connect() #d Deprecated will be removed from Plugin
        for key in self.thread_info:
            part_flow_id = self.thread_info[key][0]
            flow_id = part_flow_id
            # Create a new thread and store thread ID assigned by OS
            self.thread_info[key][2] = self.com_phm_plugin.create_thread()
            # There is a dedicated flow for each partial flow
            self.com_phm_plugin.flow_activate(flow_id, part_flow_id)
            # TODO: Check when the different threads are started. At beginning of the list given to setup_flow()
            #       or when the thread appears first in that list.
            #       Currently we start all threads at the same time.
            self.com_phm_plugin.start_flow(self.thread_info[key][2], flow_id, self.thread_info[key][1])
