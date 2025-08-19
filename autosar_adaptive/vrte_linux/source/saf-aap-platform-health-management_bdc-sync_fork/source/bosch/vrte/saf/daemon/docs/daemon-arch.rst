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

   - :cpp:class:`bosch::vrte::saf::daemon::PhmDaemon`
   - :cpp:class:`bosch::vrte::saf::daemon::SwClusterHandler`
   - :file: `rb-phmd.cpp`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::daemon::PhmDaemon`
   - :cpp:class:`bosch::vrte::saf::daemon::PhmDaemonConfig`
   - :cpp:class:`bosch::vrte::saf::daemon::PhmDaemonCmdLineParser`
   - :file: `rb-phmd.cpp`
   - :cpp:class:`bosch::vrte::saf::daemon::SwClusterHandler`
   - :c:func: `VersionInfo_RbPhmd()`
   - :cpp:class:`bosch::vrte::saf::daemon::PhmSignalHandler`

***************************
Design Decisions
***************************

.. des_dec:: Maximum Cycle Time
   :id: DD_DAEMON_MAX_CYCLE_TIME
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   A maximum cycle time shall be specified, which shall not be exceeded.
   If the user's given cycle time is larger than the maximum cycle time, a warning shall be printed out.

   Rationale: Cycle times for periodical real-time and safety-related monitorings running on POSIX operating systems are
   typically in the one-digit to three-digit milliseconds range.
   The cycle time can be derived from the required fault detection interval (FDI).
   Thus, a maximum cycle time shall be compiled into the binary.

.. des_dec:: Successful Timer Initialization
   :id: DD_DAEMON_TIMER_INIT
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   The cyclic loop of the PHM daemon shall only be entered, if the initialization of the timer was successful.

.. des_dec:: Absolute Timer
   :id: DD_DAEMON_ABS_TIMER
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   An absolute timer shall be used to prevent timer drift as described in [2]_ and [3]_.

.. des_dec:: Monotonic Clock
   :id: DD_DAEMON_MONOTONIC
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   A monotonic clock shall be used for preciser periodicity.
   The monotonic clock helps:

      - to increase at a constant rate
      - to prevent from unintended adjustments by the user of the POSIX OS (see [1]_)

.. des_dec:: DaemonAsPhmSwComposition
   :id: DD_DAEMON_SWC_COMPOSITION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   The software component 'daemon' consists only of top level generic classes which define
   how PHM daemon is composed. It is the software composition of rb-phmd which uses other
   software components to achieve the defined and desired functionalities of PHM daemon.

   Therefore, the software component 'daemon' uses the necessary software components to
   fulfil the defined functional requirements of PHM daemon.

   .. verify:: DaemonAsPhmSwComposition VC
      :id: VC_DD_DAEMON_SWC_COMPOSITION
      :status: accepted

      Verify by review: Except the below mentioned features, the functionalities of PHM daemon (rb-phmd binary)
      specified by Autosar HealthMonitoring and PlatformHealthManagement specifications shall be fulfilled by
      PhmDaemon class.

         - Reacting on Signals (e.g. SIGTERM)

.. des_dec:: PhmDaemonBehaviourWhenConfigIsInvalid
   :id: DD_DAEMON_INVALID_CONF
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON

   *To be implemented*: During loading of the configuration,
   if it (or a part of the configuration) is found to be invalid (could not be loaded),
   PHM daemon shall trigger the system to transit to a safe state.
   *Current behavior*: Successfully constructed objects (vector/array of objects) will be kept
   and cyclically triggered.

   .. verify:: PhmDaemonBehaviourWhenConfigIsInvalid VC
      :id: VC_DD_DAEMON_INVALID_CONF
      :status: accepted

      Perform a fault injection within the worker construction steps.
      Expectation: Successfully constructed objects are kept. Error message is logged.

.. des_dec:: SeparateSWComponents
   :id: DD_DAEMON_SW_SEPARATION
   :status: draft
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON
   :tags: non-functional

   Utility functions for the cyclic execution of the PHM daemon shall be separated from the main
   function to enhance testability and reuse of certain SW components.

.. des_dec:: InterruptSleepForTermination
   :id: DD_DAEMON_SLEEP_INTERRUPT_TERMINATION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON
   :tags: functional

   When a termination signal is received by the PHM daemon, the cycle time sleep should be interrupted
   for process termination (instead of delaying termination until the sleep is over).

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


***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_DAEMON" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_DAEMON" in tests
   :style: table
   :columns: id;status

***************************
References
***************************

.. [1] https://wiki.linuxfoundation.org/realtime/documentation/howto/applications/cyclic
.. [2] https://man7.org/linux/man-pages/man2/clock_nanosleep.2.html
.. [3] https://stackoverflow.com/questions/54241080/how-to-schedule-a-real-time-task-with-absolute-start-time
