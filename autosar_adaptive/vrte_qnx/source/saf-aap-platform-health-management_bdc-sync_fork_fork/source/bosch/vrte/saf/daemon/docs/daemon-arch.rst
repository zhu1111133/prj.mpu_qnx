#################################
Daemon
#################################

.. sw_comp:: Daemon
   :id: SC_BOSCH_VRTE_SAF_DAEMON
   :status: accepted

   The software component 'daemon' is used as abstraction layer to enable a clean implementation of a daemon executable
   which considers the following Autosar Modules:

      - Platform Health Management
      - Health Monitoring
      - TPS Manifest (Platform Health Management relevant parts)

   It makes use of the other software components within this sub project and hides the required complexity for main().

   .. uml:: daemon.puml

   **Provided Interface**:

   - :file: `rb-phmd.cpp`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::daemon::PhmDaemon`
   - :cpp:class:`bosch::vrte::saf::daemon::PhmDaemonConfig`
   - :cpp:class:`bosch::vrte::saf::daemon::PhmDaemonCmdLineParser`
   - :file: `rb-phmd.cpp`
   - :cpp:class:`bosch::vrte::saf::daemon::SwClusterHandler`
   - :c:func: `VersionInfo_RbPhmd()`

   .. _seq-daemon-init:

   **************
   Initialization
   **************

   The following diagram depicts the coarse-grained view of the PHM daemon initialization
   with first-level dependencies illustrated only.

   .. uml:: seq-phm-daemon-init-coarse-grained.puml

   References:
      - :ref:`Phm Daemon detailed initialization<seq-daemon-parse-arguments>`
      - :ref:`startCyclicExec() execution of PhmDaemon<seq-daemon-cyclic-triggers>`

   The following diagram depicts the fine-grained view of the PHM daemon initialization
   of the PhmDaemon class with first-level dependencies illustrated only.

   .. _seq-daemon-parse-arguments:

   ***************************
   Fine-grained Initialization 
   ***************************

   .. uml:: seq-phm-daemon-init-fine-grained.puml

   References:
      - :ref:`Construct Workers<seq-construct-workers>`
      - :ref:`Watchdog Initialize/Enable<seq-watchdog-servicing>`

   .. _seq-construct-workers:

   *****************
   Construct workers
   *****************

   The following diagrams show how the daemon initiates the construction of workers:

   .. uml:: seq-phm-daemon-flatcfg-construct-workers.puml

   References:
      - :ref:`Initialize Process State Reader<initialize-process-state-reader>`
      - :ref:`Initialize FlatCfg Factory<factory-init-flatcfg>`
      - :ref:`Construct ProcessStates<seq-construct-workers-process-state>`
      - :ref:`Construct IpcServer<seq-construct-workers-ipc-server>`
      - :ref:`Construct SupervisedEntityIfDaemon<seq-construct-workers-supervised-entity-if>`
      - :ref:`Construct Supervision Checkpoints<seq-construct-workers-checkpoints>`
      - :ref:`Construct Alive Supervisions<seq-construct-workers-alive>`
      - :ref:`Construct Logical Supervisions<seq-construct-workers-logical>`
      - :ref:`Construct Deadline Supervisions<seq-construct-workers-deadline>`
      - :ref:`Construct Local Supervisions<seq-construct-workers-local>`
      - :ref:`Construct Global Supervisions<seq-construct-workers-global>`
      - :ref:`Construct Recovery Notification<seq-construct-workers-recovery-notification>`
      - :ref:`Initialize Proxy<recovery-seq-asyn>`

   .. _seq-daemon-cyclic-triggers:

   ****************
   Cyclic execution
   ****************

   .. uml:: seq-phm-daemon-cyclic-triggers.puml

   References:
      - :ref:`Distribute EXM Activation<distribute-exm-activation>`.
      - :ref:`Distribute Process State Information<distribute-process-state-information>`.
      - :ref:`Read Supervised Entity Interface<seq-read-supervised-entity-interface>`
      - :ref:`Evaluate Checkpoint based Supervision<seq-icheckpointsupervision-evaluate>`
      - :ref:`Evaluate Local Supervision<seq-local-evaluate>`
      - :ref:`Evaluate Global Supervision<seq-global-evaluate>`
      - :ref:`Trigger cyclic update of recovery notification<recovery-notification-cyclic>`
      - :ref:`Watchdog Notify Aliveness / Disable Watchdog Devices<seq-watchdog-servicing>`
      - :ref:`Fire Watchdog Reaction<seq-watchdog-firing>`

****************
Design Decisions
****************

.. des_dec:: Absolute Timer
   :id: DD_DAEMON_ABS_TIMER
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   An absolute timer shall be used to prevent timer drift as described in [2]_ and [3]_.

   Potential Alternatives / Rationale:

   No alternative is explored as the POSIX reference manual already provides a recommended implementation for avoiding 
   timer drift. Refer to [absolute timer for clock_nanosleep()] [2]_.

.. des_dec:: Monotonic Clock
   :id: DD_DAEMON_MONOTONIC
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   Source of clock is to be chosen for time-synchronized supervision.

   Potential Alternatives:

      Option 1: (preferred)
      Usage of hardware-independent monotonic clock for periodicity.

      Option 2:
      Usage of hardware-dependent clock for periodicity with higher precision. 

   Rationale for selecting option 1:
      - Option 1 is selected due to following reason.
         - interoperability of PHM daemon for Linux, QNX and other POSIX OSes
         - to prevent from unintended adjustments by the user of the POSIX OS (see [1]_) (reliability)

.. des_dec:: DaemonAsPhmSwComposition
   :id: DD_DAEMON_SWC_COMPOSITION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   The software component 'daemon' consists only of top level generic classes which define
   how PHM daemon is composed. It is the software composition of rb-phmd which uses other
   software components to achieve the defined and desired functionalities of PHM daemon.

   Therefore, the software component 'daemon' uses the necessary software components to
   fulfil the defined functional requirements of PHM daemon.

.. des_dec:: PhmDaemonBehaviourWhenConfigIsInvalid
   :id: DD_DAEMON_INVALID_CONF
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   When one or more configuration elements are invalid, PHM daemon behavior shall be decided.

   Potential Alternatives:

      Option 1: (preferred)
         - If invalid configuration is found, keep PHM daemon running but do not service the watchdog. Due to invalid 
           configuration error, PHM is unable to start correctly. Therefore it shall terminate without reporting 
           kRunning.

      Option 2:
         - If invalid configuration is found, keep PHM daemon running and service the watchdog. This is not compliant 
           to safety as error reaction is missing.

   Rationale for selecting option 1:
      - Option 1 is selected due to following reason.
         - Error reaction for invalid configurtion is available to ensure safety.

   .. verify:: PhmDaemonBehaviourWhenConfigIsInvalid VC
      :id: VC_DD_DAEMON_INVALID_CONF
      :status: accepted

      - Perform a fault injection within the worker construction steps.
      - Error message is logged. 
      - PHM daemon is terminated without reporting kRunning. 
      - Initial watchdog timeout expired to reach safe state. 

.. des_dec:: InterruptSleepForTermination
   :id: DD_DAEMON_SLEEP_INTERRUPT_TERMINATION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON
   :tags: functional

   When a termination signal is received by the PHM daemon, need of cycle time sleep is to be decided.

   Potential Alternatives:

      Option 1: (preferred)
         - When a termination signal is received by the PHM daemon, the cycle time sleep should be interrupted
           for process termination.

      Option 2:
         - When a termination signal is received by the PHM daemon, the cycle time sleep should be continued. Process is 
           terminated after sleep is over.

   Retionale for selecting option 1:
      - Option 1 is selected because delay in terminating process is avoided in this option. (performance)

.. des_dec:: IgnoreTerminationSignalsUponStartup
   :id: DD_SIGNAL_HANDLER_STARTUP
   :status: verified
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON
   :tags: functional

   As the very first action when entering main(), PHM daemon shall configure its process to ignore termination signals.
   After PHM Machine configuration was loaded successfully and PHM shutdown is enabled, signal handlers for termination signals
   can be registered.

   Rationale:
   SIGTERM and SIGINT by default lead to process termination if not otherwise configured. Therefore, 
   it is safer to first assume a disabled PHM daemon shutdown and to configure PHM daemon process accordingly
   until the PHM Machine Configuration was processed.

   .. verify:: IgnoreTerminationSignalsUponStartup VC
      :id: VC_DD_SIGNAL_HANDLER_STARTUP
      :status: accepted

      Verify with UT:

      First action when entering main() method is to configure signal handler to ignore termination signals.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_DAEMON" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_DAEMON" in tests
   :style: table
   :columns: id;status

**********
References
**********

.. [1] https://wiki.linuxfoundation.org/realtime/documentation/howto/applications/cyclic
.. [2] https://man7.org/linux/man-pages/man2/clock_nanosleep.2.html
.. [3] https://stackoverflow.com/questions/54241080/how-to-schedule-a-real-time-task-with-absolute-start-time
