.. sectnum::

************************************
Introduction and functional overview
************************************

*********************
Related documentation
*********************

[_`DOC_RSHealthMonitoring`] "Requirements on Health Monitoring"; Publisher: AUTOSAR

[_`DOC_xAAPSafetyManual`] "xAAP Safety Manual"; R22-08; Publisher: Robert Bosch GmbH

*********
Use cases
*********

**************************
Acronyms and abbreviations
**************************

   ============================== ========================================================================================================================
   **Abbreviation / Acronym:**    **Description:**
   ============================== ========================================================================================================================
   _`Alive Supervision`\          Mechanism to check the timing constraints of cyclic `Supervised Entity`_ to be within the configured min and max limits.
   _`BSP`\                        Board Support Package.
   _`Checkpoint`\                 A point in the control flow of a `Supervised Entity`_ where the activity is reported.
   _`Deadline Supervision`\       Mechanism to check that the timing constraints for execution of the transition from a *Deadline Start* `Checkpoint`_ to
                                  a corresponding *Deadline End* `Checkpoint`_ are within the configured min and max limits.
   _`EM`\                         Execution Management.
   _`FTTI`\                       Fault Tolerant Time Interval.
   _`Global Supervision Status`\  Status that summarizes the `Local Supervision Status`_ of all `Supervised Entity`_ of a software subsystem.
   _`Health Monitoring`\          Supervision of the software behaviour for correct timing and sequence.
   _`Platform Health Management`\ `Health Monitoring`_ for the Adaptive Platform
   _`Local Supervision Status`\   Status that represents the current result of `Alive Supervision`_, `Deadline Supervision`_ and `Logical Supervision`_
                                  of a single `Supervised Entity`_.
   _`Logical Supervision`\        Kind of online supervision of software that checks if the software (\ `Supervised Entity`_ or set of Supervised
                                  Entities) is executed in the sequence defined by the programmer (by the developed code).
   _`SM`\                         State Management.
   _`Supervised Entity`\          A whole or part of a :ref:`SwComponentType <Table__AR_MetaModel_SwComponentType>` which is included in the supervision.
                                  A `Supervised Entity`_ denotes a collection of `Checkpoint`_ within the corresponding
                                  :ref:`SwComponentType <Table__AR_MetaModel_SwComponentType>`.
                                  A :ref:`SwComponentType <Table__AR_MetaModel_SwComponentType>` can include
                                  zero, one or more Supervised Entities. A `Supervised Entity`_ may be instantiated multiple times, in which case each
                                  instance is independently supervised.
   ============================== ========================================================================================================================

*********************
Related documentation
*********************

.. include:: Chapter7_Constraints_and_assumptions.rst.inc

************
Requirements
************

PHM Daemon
==========

.. sw_req:: Configurable Cycle Time
   :id: SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_FACTORY-MACHINECONFIGFACTORY

   The user of PHM daemon shall be able to specify a fixed cycle time during deployment of the phm daemon.

   .. verify:: A configurable cycle time for the PHM daemon
      :id: VC_SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002

      Binary test:

      Verify that a configured, well-formed time interval in milliseconds specified by the user as part of the PHM Daemon configuration (machine configuration).

      Note: Negative test cases are handled by constraints of the tooling, which does not allow configuring an invalid cycle time.


**Rationale:**
Projects will vary in their timing requirements. In order to support a wide range and to provide users
flexibility, the cycle time shall be *post-build configurable*.
Timing of processes is an Adaptive Execution Management related configuration, the arguments for starting a process
is done in the Execution Manager configuration. Therefore this attribute was not added to the PHM configurations.

.. sw_req:: Single instance for PHM daemon
   :id: SWS_SAF_SINGLE_INSTANCE_PHM_DAEMON_00003
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_DAEMON

   Only one instance of PHM daemon shall be allowed within the same machine.

   .. verify:: Single instance of PHM daemon
      :id: VC_SWS_SAF_SINGLE_INSTANCE_PHM_DAEMON_00003

      Binary test:

      #. Start first instance of PHM daemon.
      #. Verify the log messages for successful running PHM daemon.
      #. Start second instance of PHM daemon.
      #. Verify the error messages and termination of second PHM daemon.

.. sw_req:: PHM daemon shutdown
   :id: SWS_SAF_PHM_SHUTDOWN_00026
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY,
      DD_OPTIONAL_MACHINE_CONFIGURATION,
      DD_SIGNAL_HANDLER_STARTUP

   If PHM Daemon is started with a machine configuration that has parameter `enableTerminationRequest`_ set to `true`, PHM Daemon shall shutdown when receiving SIGTERM or SIGINT signal.
   In all other cases (no machine configuration provided or `enableTerminationRequest`_ not `true`), PHM Daemon shall ignore SIGTERM and SIGINT signal.

   .. verify:: PHM daemon shutdown enabled
      :id: VC_SWS_SAF_PHM_SHUTDOWN_00026_1

      Binary test:

      #. Create PHM Daemon config with shutdown enabled
      #. When PHM Daemon is running, send a SIGTERM signal to the process
      #. Verify that PHM Daemon is shutting down
      #. Repeat the same steps for SIGINT signal

   .. verify:: PHM daemon shutdown disabled
      :id: VC_SWS_SAF_PHM_SHUTDOWN_00026_2

      Binary test:

      #. Create PHM Daemon config with shutdown disabled
      #. When PHM Daemon is running, send a SIGTERM / SIGINT signal to the process
      #. Verify that PHM Daemon is not shutting down

   .. verify:: PHM daemon shutdown default behavior
      :id: VC_SWS_SAF_PHM_SHUTDOWN_00026_3

      Binary test:

      #. Start PHM daemon without a daemon config present
      #. When PHM Daemon is running, send a SIGTERM / SIGINT signal to the process
      #. Verify that PHM Daemon is not shutting down

.. sw_req:: PHM daemon checks version compatibility of SWCL flatbuffer configuration files
   :id: SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_00033
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY

   PHM daemon shall terminate if any loaded SWCL flatbuffer file (`phm__<SWCL name>_flatcfg.bin`) is not compatible.
   A version is compatible iff the flatbuffer file major and minor version is equal to the PHM daemon supported major and minor version.

   .. verify:: PHM daemon checks version compatibility of SWCL flatbuffer configuration files
      :id: VC_SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_POSITIVE_00033_1

      Binary test:

      #. Start PHM Daemon with a compatible SWCL flatbuffer file
      #. Verify that PHM Daemon startup is successful

   .. verify:: PHM daemon checks version compatibility of SWCL flatbuffer configuration files
      :id: VC_SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_NEGATIVE_00033_2

      Binary test:

      #. Start PHM Daemon with a SWCL flatbuffer file where the major version is not compatible
      #. Verify that PHM Daemon startup is not successful
      #. Repeat the test with a SWCL flatbuffer file where the major version is compatible but not the minor version

.. sw_req:: PHM daemon checks version compatibility of Machine Configuration flatbuffer file
   :id: SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_MACHINE_CONFIG_00035
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY

   PHM daemon shall terminate if the loaded machine configuration flatbuffer file (`phmcore__<SWCL name>_flatcfg.bin`) is not compatible.
   A flatbuffer file is compatible iff the flatbuffer file major and minor version is equal to the PHM daemon supported major and minor version.

   .. verify:: PHM daemon checks version compatibility of Machine Configuration flatbuffer file
      :id: VC_SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_MACHINE_CONFIG_POSITIVE_00035_1

      Binary test:

      #. Start PHM Daemon with a compatible machine config flatbuffer file
      #. Verify that PHM Daemon startup is successful

   .. verify::PHM daemon checks version compatibility of Machine Configuration flatbuffer file
      :id: VC_SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_MACHINE_CONFIG_NEGATIVE_00035_2

      Binary test:

      #. Start PHM Daemon with a machine config flatbuffer file where the major version is not compatible
      #. Verify that PHM Daemon startup is not successful
      #. Repeat the test with a machine config flatbuffer file where the major version is compatible but not the minor version

.. sw_req:: PHM daemon startup fails if ExM connection fails
   :id: SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_FACTORY-FLATCFGFACTORY,
      UT_DAEMON-PHMDAEMON

   PHM daemon shall terminate if initialization of ExM interfaces ProcessStateClient or ProcessDataBaseClient fails.

   .. verify:: PHM daemon startup fails if ExM ProcessStateClient initialization failed
      :id: VC_SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036_1

      Binary test:

      #. Start ExM mock without setting up ProcessStateClient IPC connection
      #. Start PHM Daemon
      #. Verify that PHM Daemon terminates during startup, due to failing ProcessStateClient initialization

   .. verify:: PHM daemon startup fails if ExM ProcessDataBaseClient initialization failed
      :id: VC_SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036_2

      Binary test:

      #. Start ExM mock without setting up ProcessDataBaseClient IPC connection
      #. Start PHM Daemon
      #. Verify that PHM Daemon terminates during startup, due to failing ProcessDataBaseClient initialization

.. sw_req:: PHM daemon fires watchdog in case of error in reading process states
   :id: SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_DAEMON-PHMDAEMON

   PHM daemon shall fire the watchdog if reading process states via ProcessStateClient fails.

   .. verify::  PHM daemon fires watchdog in case of error in reading process states
      :id: VC_SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037_1

      Binary test:

      #. Start ExM mock
      #. Start PHM Daemon
      #. Make ExM mock return an error when reading process states
      #. Verify that PHM Daemon fires the watchdog

   .. verify::  PHM daemon fires watchdog in case of a data loss
      :id: VC_SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037_2

      Binary test:

      #. Start ExM mock
      #. Start PHM Daemon
      #. Make ExM mock report a data loss
      #. Verify that PHM Daemon fires the watchdog

.. sw_req:: PHM daemon startup fails if AUTOSAR path lookup fails
   :id: SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_IFEXM,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_FACTORY-FLATCFGFACTORY,
      UT_DAEMON-PHMDAEMON

   PHM daemon shall terminate if the lookup of any AUTOSAR path using ProcessDataBaseClient fails.

   .. verify::  PHM daemon startup fails if FunctionGroup state AUTOSAR path lookup fails
      :id: VC_SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038_1

      Binary test:

      #. Start ExM mock
      #. Start PHM Daemon
      #. Make ExM mock return an error for the lookup of a FunctionGroupState id
      #. Verify that PHM Daemon startup fails

   .. verify::  PHM daemon startup fails if Process AUTOSAR path lookup fails
      :id: VC_SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038_2

      Binary test:

      #. Start ExM mock
      #. Start PHM Daemon
      #. Make ExM mock return an error for the lookup of a Process id
      #. Verify that PHM Daemon startup fails

Supervision - Generic
=====================

.. sw_req:: Supervise non-self-terminating process
   :id: SWS_SAF_PHM_SUPERVISION_OF_NON_SELF_TERMINATING_PROCESS_00039
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   PHM shall support configured supervisions of non-self-terminating process which reports to EXM. 

   .. verify:: Alive/deadline/logical supervision of non-self-terminating process
      :id: VC_SWS_SAF_PHM_SUPERVISION_OF_NON_SELF_TERMINATING_PROCESS_00039

      Binary test:

      #. Configure alive/deadline/logical supervision for non-self-terminating process
      #. Simulate minimum error or invalid transition for alive/deadlne/logical supervision
      #. Verify that alive/deadlne/logical supervision is switched to failed/expired from ok.
      #. Simulate normal termination
      #. Verify that alive/deadlne/logical supervision is switched to deactivated from failed/expired.

.. sw_req:: Supervise self-terminating process
   :id: SWS_SAF_PHM_SUPERVISION_OF_SELF_TERMINATING_PROCESS_00040
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   PHM shall support configured supervisions of self-terminating process which reports to EXM. 

   .. verify:: Alive supervision of self-terminating process
      :id: VC_SWS_SAF_PHM_SUPERVISION_OF_SELF_TERMINATING_PROCESS_00040_1

      Binary test:

      #. Configure alive supervision for self-terminating process
      #. Simulate minimum error for alive supervision
      #. Verify that alive supervision is switched to expired from ok.
      #. Simulate normal termination after sending termination checkpoint
      #. Verify that alive supervision is switched to deactivated from expired.

   .. verify:: Deadline supervision of self-terminating process
      :id: VC_SWS_SAF_PHM_SUPERVISION_OF_SELF_TERMINATING_PROCESS_00040_2

      Binary test:

      #. Configure deadline supervision for self-terminating process
      #. Report source checkpoint for deadline supervision. Report target checkpoint within configured deadline time 
         thresholds.
      #. Verify that deadline supervision is in ok state.
      #. Simulate normal termination
      #. Verify that deadline supervision continues to supervise the process and remains in ok state.
      #. Restart the process
      #. Verify that deadline supervision switches to deactivated followed by ok state.
      #. Report source checkpoint for deadline supervision
      #. Simulate normal termination
      #. Verify that deadline supervision continues to supervise the process and switches to expired after 
         maximum deadline is reached.

   .. verify:: Logical supervision of self-terminating process
      :id: VC_SWS_SAF_PHM_SUPERVISION_OF_SELF_TERMINATING_PROCESS_00040_3

      Binary test:

      #. Configure logical supervision for self-terminating process
      #. Report initial checkpoint and middle checkpoint.
      #. Verify that logical supervision is in ok state.
      #. Simulate normal termination
      #. Verify that logical supervision continues to supervise the process and remains in ok state.
      #. Restart the process
      #. Verify that logical supervision switches to deactivated followed by ok state.
      #. Report initial checkpoint and final checkpoint (invalid transition) for logical supervision
      #. Verify that logical supervision switches to expired.
      #. Simulate normal termination
      #. Verify that logical supervision continues to supervise the process and the associated global supervision
         switches to stopped after expiration time is exceeded.

.. sw_req:: Continue supervision after reporting process crashes
   :id: SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION

   PHM shall continue to supervise configured process after the configured process crashes. 

   .. verify:: Alive supervision of self-terminating process
      :id: VC_SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041_1

      Binary test:

      #. Configure alive supervision for self-terminating process
      #. Report correct alive indications for alive supervision
      #. Verify that alive supervision switches to ok state
      #. Simulate crashed termination
      #. Verify that alive supervision continues the supervision and switches to failed/expired state.

   .. verify:: Deadline supervision of non-self-terminating process
      :id: VC_SWS_SAF_PHM_SUPERVISION_CONTINUES_AFTER_PROCESS_CRASHES_00041_2

      Binary test:

      #. Configure deadline supervision for non-self-terminating process
      #. Simulate minimum deadline error for deadline supervision
      #. Verify that deadline supervision switches to expired state.
      #. Simulate crashed termination
      #. Verify that deadline supervision continues the supervision and remains in same error state or switches to 
         higher error state.

Alive Supervision
=================

.. sw_req:: Configurable buffer size for Alive Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_SUPERVISION-ALIVE,
      UT_FACTORY-MACHINECONFIGFACTORY

   If PHM daemon is configured with a user-defined buffer size for alive supervision via the `bufferSizeAliveSupervision`_ parameter,
   the PHM Daemon shall buffer up to the configured number of events (checkpoints, process activation/deactivation events, sync events) 
   to be handled in the next daemon cycle for every alive supervision.

   .. verify:: Configurable buffer size for Alive Supervision
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027

      Binary test:

      #. Create PHM Daemon config with alive supervision buffer size configured
      #. Start PHM Daemon with a configured alive supervision
      #. Report as many checkpoints for the alive supervision as the configured buffer size within the same phm daemon cycle
      #. Verify that PHM Daemon handles the checkpoints without buffer overflow
      #. Repeat the test with reporting a higher number of checkpoints than the configured buffer size
      #. Verify that PHM Daemon experiences a buffer overflow for alive supervision

Deadline Supervision
====================

.. sw_req:: Configurable buffer size for Deadline Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_SUPERVISION-DEADLINE,
      UT_FACTORY-MACHINECONFIGFACTORY

   If PHM daemon is configured with a user-defined buffer size for deadline supervision via the `bufferSizeDeadlineSupervision`_ parameter,
   the PHM Daemon shall buffer up to the configured number of events (checkpoints, process activation/deactivation events, sync events) 
   to be handled in the next daemon cycle for every deadline supervision.

   .. verify:: Configurable buffer size for Deadline Supervision
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028

      Binary test:

      #. Create PHM Daemon config with deadline supervision buffer size configured
      #. Start PHM Daemon with a configured deadline supervision
      #. Report as many checkpoints for the deadline supervision as the configured buffer size within the same phm daemon cycle
      #. Verify that PHM Daemon handles the checkpoints without buffer overflow
      #. Repeat the test with reporting a higher number of checkpoints than the configured buffer size
      #. Verify that PHM Daemon experiences a buffer overflow for deadline supervision

Logical Supervision
===================

.. sw_req:: Configurable buffer size for Logical Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_SUPERVISION-LOGICAL,
      UT_FACTORY-MACHINECONFIGFACTORY

   If PHM daemon is configured with a user-defined buffer size for logical supervision via the `bufferSizeLogicalSupervision`_ parameter,
   the PHM Daemon shall buffer up to the configured number of events (checkpoints, process activation/deactivation events) 
   to be handled in the next daemon cycle for every logical supervision.

   .. verify:: Configurable buffer size for Logical Supervision
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029

      Binary test:

      #. Create PHM Daemon config with logical supervision buffer size configured
      #. Start PHM Daemon with a configured logical supervision
      #. Report as many checkpoints for the logical supervision as the configured buffer size within the same phm daemon cycle
      #. Verify that PHM Daemon handles the checkpoints without buffer overflow
      #. Repeat the test with reporting a higher number of checkpoints than the configured buffer size
      #. Verify that PHM Daemon experiences a buffer overflow for logical supervision

Local Supervision
=================

.. note:: In future Adaptive Autosar versions this chapter will refer to Elementary Supervisions.

.. sw_req:: Switch Elementary Supervision Status from DEACTIVATED to OK for EXM supervisions
   :id: SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_IFEXM

   If the Elementary Supervision Status is DEACTIVATED AND the Elementary Supervision Status correspond to Execution Management
   THEN Platform Health Management shall change the Elementary Supervision Status to OK within the same daemon cycle which is
   reporting kRunning to Execution Management.

   .. verify:: Switch Elementary Supervision Status from DEACTIVATED to OK for EXM supervisions - Alive
      :id: VC_SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042_ALIVE

      Binary test:

      #. Create PHM Daemon config with Alive Supervision for EXM process
      #. Start PHM Daemon
      #. Verify that PHM Daemon switches the Alive Supervision to OK within the first daemon cycle in which kRunning is reported
         (e.g. log for ExecutionState kRunning and Supervision state OK are less than 1 PHM daemon cycle apart).

   .. verify:: Switch Elementary Supervision Status from DEACTIVATED to OK for EXM supervisions - Deadline
      :id: VC_SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042_DEADLINE

      Binary test:

      #. Create PHM Daemon config with Deadline Supervision for EXM process
      #. Start PHM Daemon
      #. Verify that PHM Daemon switches the Deadline Supervision to OK within the first daemon cycle in which kRunning is reported
         (e.g. log for ExecutionState kRunning and Supervision state OK are less than 1 PHM daemon cycle apart).

   .. verify:: Switch Elementary Supervision Status from DEACTIVATED to OK for EXM supervisions - Logical
      :id: VC_SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042_LOGICAL

      Binary test:

      #. Create PHM Daemon config with Logical Supervision for EXM process
      #. Start PHM Daemon
      #. Verify that PHM Daemon switches the Logical Supervision to OK within the first daemon cycle in which kRunning is reported
         (e.g. log for ExecutionState kRunning and Supervision state OK are less than 1 PHM daemon cycle apart).

**Rationale:**
The EXM process has no kRunning state similar to all other PHM supervised processes and it is started before the PHM Daemon,
therefore a special handling is required.
The EXM process is also not expected to be terminated during runtime, therefore the Elementary Supervision of the EXM Process will
never reach DEACTIVATED state (as this is a negative requirement, it is not formulated as such).

.. note:: 
   The requirement :need:`SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042` is in sync with the current implementation, but
   in conflict with the upcoming Adaptive Autosar specification SWS_PHM_01354. The requirement shall be changed once transition to
   R22-11 or R23-11 is done (Deadline and Logical shall switch to OK with the reporting of the first checkpoint).

.. sw_req:: Configurable buffer size for Local Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_SUPERVISION-LOCAL,
      UT_FACTORY-MACHINECONFIGFACTORY

   If PHM daemon is configured with a user-defined buffer size for local supervision via the `bufferSizeLocalSupervision`_ parameter,
   the PHM Daemon shall buffer up to the configured number of elementary supervision state changes to be handled in the next daemon cycle for every local supervision.

   .. verify:: Configurable buffer size for Local Supervision
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030

      Binary test:

      #. Create PHM Daemon config with local supervision buffer size configured
      #. Start PHM Daemon with any configured supervision
      #. Report checkpoints / process changes to cause as many elementary supervision state changes as the configured buffer size within the same daemon cycle
      #. Verify that PHM Daemon handles elementary supervision state transitions without buffer overflow
      #. Repeat the test with causing a higher number of elementary supervision state transitions than the configured buffer size
      #. Verify that PHM Daemon experiences a buffer overflow for local supervision

Global Supervision
==================

.. sw_req:: Transition of global supervision status from EXPIRED to OK
   :id: SWS_SAF_GLOBAL_SUPERVISION_TRANSITION_00001
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_EXPIRED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_OK and no `Supervised Entity`_ Instance is in
   `Local Supervision Status`_ LOCAL_STATUS_FAILED or LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_
   shall change the `Global Supervision Status`_ to GLOBAL_STATUS_OK and stop measuring Expired Supervision Time.

   (replacement for :ref:`RS_PHM_00111 <RS_PHM_00111>`)

   .. verify:: Global Supervision State Machine - transition (18) from EXPIRED to OK
      :id: VC_SWS_SAF_GLOBAL_SUPERVISION_TRANSITION_00001

      Unit test:

      Use at least 2 supervised entities local supervision to verify that the state transitions happens only
      if at least one local supervision is OK and there is no FAILED or EXPIRED local supervision.

See transition (18) in figure :ref:`Global Supervision Status <fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Configurable buffer size for global Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_SUPERVISION-GLOBAL,
      UT_FACTORY-MACHINECONFIGFACTORY

   If PHM daemon is configured with a user-defined buffer size for local supervision via the `bufferSizeGlobalSupervision`_ parameter,
   the PHM Daemon shall buffer up to the configured number of events (local supervision state changes, process activation/deactivation events) 
   to be handled in the next daemon cycle for every global supervision.

   .. verify:: Configurable buffer size for global Supervision
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031

      Binary test:

      #. Create PHM Daemon config with global supervision buffer size configured
      #. Start PHM Daemon with any configured supervision
      #. Report checkpoints / process changes to cause as many local supervision state changes as the configured buffer size within the same daemon cycle
      #. Verify that PHM Daemon handles local supervision state transitions without buffer overflow
      #. Repeat the test with causing a higher number of local supervision state transitions than the configured buffer size
      #. Verify that PHM Daemon experiences a buffer overflow for global supervision

Recovery Actions
================

.. sw_req:: Watchdog reaction for unavailable recovery handler
   :id: SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_DAEMON
   :tags:
      UT_RECOVERY-NOTIFICATION,
      UT_DAEMON-PHMDAEMON

   If recovery handler is not available while recovery notification is in progress,
   `Platform Health Management`_ shall stop calling
   WatchdogInterface::AliveNotification and call WatchdogInterface::FireWatchdogReaction.

   .. verify:: Verify watchdog reaction for unavailable recovery handler
      :id: VC_SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004

      Binary test:

      #. Ensure that the SM process has stopped offering the service of the RecoveryHandler method,
         using the call to StopOffer() method (the service may have been available before).
      #. Verify that the trigger of RecoveryHandler method by PHM daemon fails as the service was not offered.
      #. Verify that the watchdog reaction is triggered due to the occurred watchdog timeout.

Watchdog
========

.. sw_req:: Enable watchdog
   :id: SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_DAEMON-PHMDAEMON,
      UT_WATCHDOG-WATCHDOGIMPL

   If one or more watchdog devices are configured for PHM, when PHM daemon starts up, PHM daemon shall enable all configured watchdog devices by:

   * :ref:`Opening<wdg_open>` the watchdog device file specified by `deviceFilePath`_
   * Perform the I/O control :ref:`WDIOS_ENABLECARD<wdg_enablecard>` operation on the device file

   The watchdog device is successfully enabled, if all above operations are successful.

   .. verify:: Enabling a watchdog device
      :id: VC_SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018

      Binary test:

      #. Start PHM daemon configured with one watchdog
      #. Verify that PHM enables the watchdog by :ref:`opening<wdg_open>` the `deviceFilePath`_ and performing :ref:`WDIOS_ENABLECARD<wdg_enablecard>` operation
      #. Start PHM daemon configured with multiple watchdogs
      #. Verify that PHM enables each configured watchdog by :ref:`opening<wdg_open>` the `deviceFilePath`_ and performing :ref:`WDIOS_ENABLECARD<wdg_enablecard>` operation

.. sw_req:: Max. watchdog timeout supported
   :id: SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL

   Watchdog devices with a max. timeout in the range \[100 ms; 30 s\] shall be supported.

   .. verify:: Verify max. watchdog timeout
      :id: VC_SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005

      Binary test:

      #. Ensure that one watchdog is configured for use by the PHM with the lower limit of max. timeout range.
      #. Ensure PHM is running without any supervision failures.
      #. Send kill signal to the PHM daemon.
      #. Verify that a watchdog reaction is triggered after configured watchdog timeout is elapsed.
      #. Ensure that one watchdog is configured for use by the PHM with the upper limit of max. timeout range.
      #. Ensure PHM is running without any supervision failures.
      #. Send kill signal to the PHM daemon.
      #. Verify that a watchdog reaction is triggered after configured watchdog timeout is elapsed.

**Rationale:**
The specified timeout range matches to the FTTI specified in xAAP for safety use cases (100 ms)
and is a useful timeout value for reliability in none-safety use cases.


.. sw_req:: PHM daemon doesn't call disable interface when killed
   :id: SWS_SAF_PHM_DAEMON_DOES_NOT_CALL_WATCHDOG_DISABLE_WHEN_KILLED_00006
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON
   :tags:
      UT_DAEMON-PHMDAEMON

   The watchdog device shall be disabled only if PHM daemon is terminated gracefully.
   E.g. a PHM daemon exit due to a kill signal (SIGKILL) is not a graceful termination.

   .. verify:: PHM daemon doesn't call disable interface when killed
      :id: VC_SWS_SAF_PHM_DAEMON_DOES_NOT_CALL_WATCHDOG_DISABLE_WHEN_KILLED_00006

      Binary test:

      #. Ensure that one watchdog is configured for use by the PHM.
      #. Ensure PHM is running without any supervision failures.
      #. Send kill signal to the PHM daemon.
      #. Verify that a watchdog reaction is triggered after configured watchdog timeout is elapsed.

**Rationale:**
Only when the safe state is ensured during shutdown the watchdog device shall be disabled.


.. sw_req:: Watchdog device is accessed by separated HW device driver
   :id: SWS_SAF_WATCHDOG_DEVICE_ACCESS_BY_SEPARATED_DRIVER_00007
   :status: obsolete
   :safety_level: ASIL-B
   :securityrelevant: False
   :reject_reason: Requirement made obsolete by more fine grained requirements SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018, SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043, SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044, 
      SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045, SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015


   The watchdog device shall be accessed via POSIX read/write/ioctl operations to a provided device file e.g. named
   /dev/watchdog.

   (`RS_HM_09248`)

   .. verify:: PHM daemon uses device file to interact with watchdog
      :id: VC_SWS_SAF_WATCHDOG_DEVICE_ACCESS_BY_SEPARATED_DRIVER_00007

      Binary test:

      #. Ensure that one watchdog is configured for use by the PHM.
      #. Ensure that the watchdog is served by a Resource Manager / kernel device driver which is only providing
         a device file for access.
      #. Run PHM without any supervision failures and verify that the Resource Manager / kernel device driver
         starts receiving read/write/ioctl calls related for watchdog initialization and watchdog servicing.
      #. Trigger supervision fault and verify that the Resource Manager / kernel device driver
         starts receiving read/write/ioctl calls related to trigger watchdog reaction.

**Background:**
The actual HW device access is done by the OS e.g. Resource Manager in case of QNX or
kernel device driver (kernel module) in case of linux. Both provide device file(s), which are accessed by POSIX
calls.

**Rationale:**
The architecture of Watchdog component can be the same on QNX OS and Linux based OS. Furthermore
on Linux based OS already available kernel device drivers can be used out of the box.

.. sw_req:: Reconfigure timeout of a Linux watchdog device
   :id: SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL,
      UT_FACTORY-MACHINECONFIGFACTORY

   During startup, the Phm Daemon shall reconfigure the watchdog device timeout to the maximum timeout configured as `maxTimeout`_ by:

   * Perform the ioctl :ref:`WDIOS_SETTIMEOUT<wdg_settimeout>` operation, passing the timeout in seconds.

   .. verify:: Reconfigure timeout of a Linux watchdog device
      :id: VC_SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043

      Binary test:

      #. Configure PHM with a watchdog
      #. Ensure that the initial timeout of the watchdog is different from `maxTimeout`_
      #. Start PHM daemon
      #. Verify that configured test device file receives the `maxTimeout`_ with :ref:`WDIOS_SETTIMEOUT<wdg_settimeout>` operation

.. sw_req:: Reconfigure timeout of a QNX watchdog device
   :id: SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL,
      UT_FACTORY-MACHINECONFIGFACTORY

   The Phm Daemon shall reconfigure the watchdog device timeout to the maximum timeout configured as `maxTimeout`_ by:

   * Perform the ioctl :ref:`WDIOC_SETTIMEOUT<wdg_settimeout>` operation, passing the timeout in milliseconds.

   .. verify:: Reconfigure timeout of a QNX watchdog device
      :id: VC_SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044

      Binary test:

      #. Configure PHM with a watchdog
      #. Ensure that the initial timeout of the watchdog is different from `maxTimeout`_
      #. Start PHM daemon
      #. Verify that configured test device file receives the `maxTimeout`_ with :ref:`WDIOS_SETTIMEOUT<wdg_settimeout>` operation

.. sw_req:: Disabling a watchdog device
   :id: SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL,
      UT_FACTORY-MACHINECONFIGFACTORY

   Only if the configuration parameter `deactivateOnShutdown`_ for a watchdog device is set to enabled, 
   Phm Daemon shall disable this watchdog device during Phm graceful shutdown (e.g. SIGTERM Signal) by:

   * Perform the ioctl WDIOC_SETOPTIONS with option :ref:`WDIOS_DISABLECARD<wdg_disablecard>` on the device file
   * :ref:`Closing<wdg_close>` the open file descriptor of the watchdog device file

   The watchdog device is successfully closed, if all above operations are successful.

   .. verify:: Disabling a watchdog device
      :id: VC_SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045

      Binary test:

      #. Configure PHM with multiple watchdogs that only one has `deactivateOnShutdown`_ enabled.
      #. Gracefully terminate PHM process by sending SIGTERM signal
      #. Verify that PHM only deactivates the configured watchdog device with :ref:`WDIOS_DISABLECARD<wdg_disablecard>` operation then `closing<wdg_close>` of the file descriptor

.. sw_req:: Watchdog device drivers compatible to Linux Watchdog API
   :id: SWS_SAF_WATCHDOG_FOLLOW_LINUX_WATCHDOG_API_00008
   :status: obsolete
   :safety_level: ASIL-B
   :securityrelevant: False
   :reject_reason: Has been moved to a design decision DD_WATCHDOG_LINUX_API_COMPATIBILITY and watchdog api refined in further requirements 
      SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018, SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_LINUX_00043, SWS_SAF_WATCHDOG_RECONFIGURE_TIMEOUT_QNX_00044, 
      SWS_SAF_WATCHDOG_DISABLE_DEVICE_00045, SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015

   The xAAP shall comply but not be restricted to the Linux Watchdog API's to interact with the watchdog device drivers.

   .. verify:: PHM daemon calls read/write/ioctl specified by Linux Watchdog API
      :id: VC_SWS_SAF_WATCHDOG_FOLLOW_LINUX_WATCHDOG_API_00008

      Binary test:

      #. Ensure that one timeout watchdog is configured for use by the PHM.
      #. Ensure PHM is running without any supervision failures and verify that the Resource Manager /
         kernel device driver receiving read/write/ioctl calls compliant to Linux Watchdog API.
      #. Trigger supervision fault and verify that the Resource Manager / kernel device driver
         receiving read/write/ioctl calls compliant to Linux Watchdog API.

**Background:**
Some watchdog device functionalities like a minimum service timeout used by window watchdogs are not considered
by the Linux API's and needs an API extension.
For details of the Linux Watchdog API refer to https://www.kernel.org/doc/html/latest/watchdog/watchdog-api.html.

**Rationale:**
The architecture of Watchdog component can be the same on QNX OS and Linux based OS. Furthermore
on Linux based OS already available kernel device drivers can be used out of the box.


.. sw_req:: PHM configuration specifies which watchdog devices are in scope
   :id: SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL,
      UT_FACTORY-MACHINECONFIGFACTORY

   The PHM shall only access watchdog device file(s) configured to the PHM.

   .. verify:: PHM configuration specifies which watchdog devices are in use
      :id: VC_SWS_SAF_PHM_CONFIGURATION_SPECIFY_USED_WATCHDOGS_00009

      Binary test:

      #. Ensure that at least two watchdogs are available and watchdog device drivers are up and running.
      #. Run PHM daemon and ensure only one watchdog is configured for use by the PHM.
      #. Verify that only the configured watchdog device driver is accessed by the PHM.

**Rationale:**
Neither all watchdogs which are available/accessible for the OS instance has to be configured nor used by
the Watchdog Interface. This increases the flexibility.


.. sw_req:: Support systems without watchdog devices
   :id: SWS_SAF_SUPPORT_NO_WATCHDOG_00010
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY
   :tags:
      UT_FACTORY-MACHINECONFIGFACTORY,
      UT_WATCHDOG-WATCHDOGIMPL

   The PHM shall support systems without watchdog configured for watchdog reaction.

   .. verify:: PHM is able to run without any watchdog
      :id: VC_SWS_SAF_SUPPORT_NO_WATCHDOG_00010

      Binary test:

      #. Run PHM daemon and ensure no watchdog is configured for use by the PHM.
      #. Ensure SM is stopped or RecoveryHandler method StopOffer() is called.
      #. Trigger supervision fault and verify that no watchdog reaction is triggered.

**Rationale:**
The Watchdog Interface run on OS instances without any watchdogs.
That also means we do not have to provide a virtual watchdog to run the PHM.


.. sw_req:: Support device drivers for timeout watchdogs.
   :id: SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL

   The PHM shall support device drivers for simple timeout watchdogs, i.e. watchdogs that require that specific
   value(s) are written within a defined timeout.

   (`RS_HM_09244`)

   .. verify:: PHM supports timeout watchdogs
      :id: VC_SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011

      Binary test:

      #. Ensure that one timeout watchdog is available and watchdog device driver is up and running.
      #. Run PHM daemon and ensure the watchdog is configured for use by the PHM.
      #. Verify that the PHM daemon services the watchdog device periodically as configured.
      #. Send kill signal to the PHM daemon.
      #. Verify that a watchdog reaction is done after the watchdog timeout is expired.


.. sw_req:: Support device drivers for window watchdogs.
   :id: SWS_SAF_PHM_SUPPORT_WINDOW_WATCHDOG_00012
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The PHM shall support device drivers for window watchdogs, i.e. where the watchdog requires a correct value to be
    written within a defined min./max. time window.

   (`RS_HM_09245`)

   .. verify:: PHM supports timeout watchdogs
      :id: VC_SWS_SAF_PHM_SUPPORT_WINDOW_WATCHDOG_00012

      Binary test:

      #. Ensure that one window watchdog is available and watchdog device driver is up and running.
      #. Run PHM daemon and ensure the watchdog is configured for use by the PHM.
      #. Verify that the PHM daemon services the watchdog device periodically while the time window is "open".


.. sw_req:: Support device drivers for question-answer watchdogs.
   :id: SWS_SAF_PHM_SUPPORT_QUESTION_ANSWER_WATCHDOG_00013
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The PHM shall support device drivers for question-answer watchdogs, i.e. where the response provided to the
   watchdog depends on question from the watchdog.

   (`RS_HM_09246`)

   .. verify:: PHM supports device drivers for question-answer watchdogs
      :id: VC_SWS_SAF_PHM_SUPPORT_QUESTION_ANSWER_WATCHDOG_00013

      Binary test:

      #. Ensure that one question-answer watchdog is available and watchdog device driver is up and running.
      #. Run PHM daemon and ensure the watchdog is configured for use by the PHM.
      #. Verify that the PHM daemon services the watchdog device periodically with the correct answer to the
         retrieved watchdog question.


.. sw_req:: Support watchdog device drivers that provide no-way-out capability.
   :id: SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL

   The PHM shall support watchdog device drivers which provide no-way-out (once watchdog enabled no possibility to disable it again)
   capability.

   (`RS_HM_09247`)

   .. verify:: PHM supports watchdog with no-way-out capability
      :id: VC_SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014

      Binary test:

      #. Ensure that one watchdog with active no-way-out mode is configured for use by the PHM (`deactivateOnShutdown`_ is configured to false).
      #. Ensure PHM is running without any supervision failures.
      #. Send termination signal to the PHM daemon.
      #. Verify that a watchdog reaction is triggered after configured watchdog timeout is elapsed.


.. sw_req:: Support watchdog device drivers that provide magic close capability.
   :id: SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL

   If `requireMagicClose`_ is enabled, when disabling the watchdog device, Phm Daemon shall write the
   :ref:`magic close<wdg_magic_close>` character to the watchdog device file.

   (`RS_HM_09247`)

   .. verify:: PHM supports watchdog with magic close capability
      :id: VC_SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015

      Binary test:

      #. Ensure that one watchdog with active magic close feature is configured for use by the PHM.
      #. Ensure PHM is running without any supervision failures.
      #. Send termination signal to the PHM daemon.
      #. Verify that the watchdog device file has received the magic close characters and is disabled.


.. sw_req:: Support multiple watchdogs.
   :id: SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_DAEMON
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL,
      UT_FACTORY-MACHINECONFIGFACTORY

   The PHM shall support the use of multiple watchdogs, of the same or different type, with the same or different
   configuration.

   (`RS_HM_09028`)

   .. verify:: PHM supports multiple watchdogs
      :id: VC_SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016

      Binary test:

      #. Ensure that at least two watchdogs are available and watchdog device drivers are up and running.
      #. Run PHM daemon and ensure that at least two of the watchdogs are configured for use by the PHM.
      #. Verify that the PHM daemon services the watchdog devices periodically as configured.


.. sw_req:: PHM daemon monitored by watchdog.
   :id: SWS_SAF_PHM_MONITORED_BY_WATCHDOG_00017
   :status: obsolete
   :safety_level: ASIL-B
   :securityrelevant: False
   :reject_reason: The behavior is already specified in more detail in SWS_PHM_00106.

   If there is at least one watchdog configured for the use by PHM the PHM daemon shall service the watchdog
   only if daemon's health status is ok respectively the daemon is working properly.

   (`AOU_PHM_001`)

   .. verify:: PHM daemon monitored by watchdog
      :id: VC_SWS_SAF_PHM_MONITORED_BY_WATCHDOG_00017

      Binary test:

      #. Ensure that one watchdog is configured for use by the PHM.
      #. Ensure PHM is running without any supervision failures.
      #. Falsify the monitored operation of the PHM daemon.
      #. Verify that a watchdog reaction is done after the watchdog timeout is expired.

.. sw_req:: PHM logs the remaining time of a Qnx watchdog device.
   :id: SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_QNX_00021
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL

   The PHM shall log the remaining time of the watchdog in milliseconds before the PHM reconfigures the watchdog timeout by performing 
   the :ref:`WDIOC_GETTIMELEFT<wdg_gettimeleft>` ioctl operation on the watchdog device file.

   .. verify:: PHM logs the remaining time of watchdog device
      :id: VC_SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_QNX_00021

      Binary test:

      #. Ensure that at least one watchdog is available and watchdog device drivers are up and running.
      #. Ensure the watchdog device is enabled.
      #. Ensure PHM is running without any supervision failures.
      #. Verify if PHM logs the remaining time of the watchdog.
      #. Validate the watchdog remaining time from the configured timeout.


.. sw_req:: PHM logs the remaining time of a Linux watchdog device.
   :id: SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_LINUX_00021
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_WATCHDOG-WATCHDOGIMPL

   The PHM shall log the remaining time of the watchdog in seconds before the PHM reconfigures the watchdog timeout by performing 
   the `WDIOC_GETTIMELEFT<wdg_gettimeleft>` ioctl operation on the watchdog device file.

   .. verify:: PHM logs the remaining time of a Linux watchdog device.
      :id: VC_SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_LINUX_00021

      Binary test:

      #. Ensure that at least one watchdog is available and watchdog device drivers are up and running.
      #. Ensure the watchdog device is enabled.
      #. Ensure PHM is running without any supervision failures.
      #. Verify if PHM logs the remaining time of the watchdog.
      #. Validate the watchdog remaining time from the configured timeout.


Interface - Supervised Entity
=============================

.. sw_req:: SupervisedEntity - configurable buffer size
   :id: SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY

   If PHM daemon is configured with a user-defined buffer size for local supervision via the `bufferSizeSupervisedEntity`_ parameter,
   the PHM Daemon shall buffer up to the configured number of checkpoints to be handled in the next daemon cycle for every SupervisedEntity.

   Note: Supervised Entity Buffer Size is currently not configurable.

   .. verify:: SupervisedEntity - configurable buffer size
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032

      Binary test:

      #. Create PHM Daemon config with supervised entity buffer size configured
      #. Start PHM Daemon with any configured supervision
      #. Report as many checkpoints as the configured buffer size within the same daemon cycle
      #. Verify that PHM Daemon handles the checkpoints without buffer overflow
      #. Repeat the test with a higher number of checkpoints than the configured buffer size
      #. Verify that PHM Daemon experiences a buffer overflow for the supervised entity

.. sw_req:: SupervisedEntity - instantiation fails if process configuration file is incompatible
   :id: SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_LIB
   :tags:
      UT_PHMLIB-SUPERVISEDENTITYIMPL

   If the process-specific flatbuffer configuration file (`phm_<process name>__<SWCL name>_flatcfg.bin`) is not compatible to the phm-lib supported flatbuffer version, 
   the instantiation of SupervisedEntity shall fail with std::runtime_error exception.
   A version is compatible iff the flatbuffer file major and minor version is equal to the phm-lib supported major and minor version.

   .. verify:: SupervisedEntity - instantiation fails if process configuration file is incompatible
      :id: VC_SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034_POSITIVE

      Component test:

      #. Create ARXML configuration with a configured SupervisedEntity instance for checkpoint reporting
      #. Instantiate a SupervisedEntity with a compatible process-specific flatbuffer configuration file
      #. Verify that the SupervisedEntity is successfully instantiated

   .. verify:: SupervisedEntity - instantiation fails if process configuration file is incompatible
      :id: VC_SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034_NEGATIVE

      Component test:

      #. Create ARXML configuration with a configured SupervisedEntity instance for checkpoint reporting
      #. Instantiate a SupervisedEntity with a process-specific flatbuffer configuration file where the major version is incompatible
      #. Verify that the instantiation of SupervisedEntity fails
      #. Repeat the test with a flatbuffer file where the major version is compatible but not the minor version

.. sw_req:: SupervisedEntity - restrict read/write access to permitted processes
   :id: SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_ACCESS_00046
   :status: accepted
   :safety_level: QM
   :securityrelevant: True

   When uid (0-65533) is configured for processes, PHM shall allow read/write access for the SupervisedEntity instance only to the configured 
   uid of the reporting process and the PHM daemon itself.

   .. verify:: SupervisedEntity - restrict read/write access to permitted processes - no restrictions
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_ACCESS_NO_RESTRICT_00046

      Binary test:

      #. Configure SupervisionCheckpoints for a Process without uid configuration
      #. Start PHM Daemon with configured SupervisionCheckpoints
      #. Try to report checkpoints from the configured process
      #. Verify that PHM Daemon is able to receive the checkpoints

   .. verify:: SupervisedEntity - restrict read/write access to permitted processes - access allowed
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_ACCESS_PERMITTED_00046

      Binary test:

      #. Configure SupervisionCheckpoints for a Process with valid uid (0-65533)
      #. Start PHM Daemon with configured SupervisionCheckpoints
      #. Try to report checkpoints from the configured process with the permitted uid
      #. Verify that PHM Daemon is able to receive the checkpoints

   .. verify:: SupervisedEntity - restrict read/write access to permitted processes - access denied
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_ACCESS_DENIED_00046

      Binary test:

      #. Configure SupervisionCheckpoints for a Process with valid uid (0-65533)
      #. Start PHM Daemon with configured SupervisionCheckpoints
      #. Try to report checkpoints from the configured process with a uid different to the permitted uid
      #. Verify that connection is denied
      #. Verify that PHM Daemon is not receiving checkpoints from the denied process

.. sw_req:: SupervisedEntity - transfer of reported checkpoints to phm daemon
   :id: SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: false
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_IPC,
      SC_BOSCH_VRTE_SAF_TIMERS,
      SC_ARA_PHM_LIB

   When the `ReportCheckpoint()` function of a SupervisedEntity instance is invoked, 
   the phm-lib shall take the current timestamp and report the timestamp + checkpoint id to phm daemon 
   through a SupervisedEntity-Instance-specific communication channel.
   
   The SupervisedEntity instance is uniquely defined by the pair of InstanceSpecifier and Process.

   .. verify:: PHM shall track local supervision states of the supervised entity instances
      :id: VC_SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047_1

      Binary test:

      1. Configure different supervised entity instances, instantiated within a single process
      2. Configure different supervised entity instances, instantiated in two processes
      3. Verify that the various supervised entity instances do not interfere each others

   .. verify:: PHM shall receive checkpoints with the same timestamp as reported by the SupervisedEntity 
      :id: VC_SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047_2

      Component test:
      
      1. Activate request Supervised Entity interface
      2. Report checkpoints
      3. Verify that the received checkpoints have the same timestamp as reported by the SupervisedEntity

Interface - Recovery Action
===========================

.. sw_req:: Allow user to set memory resource size during construction, which is used for promise resp. future
   :id: SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION
   :tags:
      UT_RECOVERYNOTIFICATION-RECOVERYACTION

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | constructor                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | ara::phm::RecoveryAction::RecoveryAction                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::phm                                                                                                                |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters (in):** | instance                                                          | Instance specifier to the PPortPrototype of a                 |
   |                      |                                                                   | Phm RecoveryActionInterface.                                  |
   |                      +-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | memory_resource_size                                              | Size of the memory resource buffer which is used for          |
   |                      |                                                                   | the allocation of the promise resp. returned future object    |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/recovery_action.h"                                                                                              |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Creation of an RecoveryAction.                                                                                                    |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Verify user can set memory resource size
      :id: SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042_1

      Binary test:

      #. Trigger recovery action n times, where (n*memory per promise resp. future) <= memory_resource_size
      #. Verify that the correct recovery action response has been received n times (i.e. the memory of the memory resource is not exhausted)

   .. verify:: Verify user can set memory resource size
      :id: SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042_2

      Binary test:

      #. Trigger recovery action m times, where (m * memory per promise resp. future) > memory_resource_size
      #. Verify that recovery action timeout is triggered at least for once (i.e. the memory of the memory resource is exhausted)

.. sw_req:: Allow asynchronous execution of Recovery Handler
   :id: SWS_SAF_PHM_RECOVERY_ACTION_00036
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION
   :tags:
      UT_RECOVERYNOTIFICATION-RECOVERYACTIONIMPL,
      UT_RECOVERYNOTIFICATION-RECOVERYACTION

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | method                                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | ara::phm::RecoveryAction::RecoveryHandlerAsync                                                                                    |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::phm                                                                                                                |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters (in):** | executionError                                                    | Information on detected error, shall give further             |
   |                      |                                                                   | information for error recovery.                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | supervision                                                       | The type of supervision which failed.                         |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | ara::core::Future<bool>                                           | Future containing the result of the execution of              |
   |                      |                                                                   | the RecoveryHandler                                           |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/recovery_action.h"                                                                                              |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Allows execution of RecoveryHandler in an asynchronous manner                                                                     |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Verify asynchronous execution of Recovery Handler
      :id: VC_SWS_SAF_PHM_RECOVERY_ACTION_00036

      Binary test:

      #. Ensure that the State Management process (via StmSimulator) has executed the RecoveryAction in asynchronous manner
      #. Verify that the future is true if the State Management process set the promise to true
      #. Repeat the test and verify that the future is false if the State Management process set the promise to false

.. sw_req:: RecoveryAction - restrict possibility to offer RecoveryAction instance
   :id: SWS_SAF_PHM_CONFIGURABLE_RECOVERY_ACTION_ACCESS_00047
   :status: in clarification
   :safety_level: QM
   :securityrelevant: True

   When grant offer ability is configured for STM process, RecoveryAction shall restrict possibility to offer a RecoveryAction instance to the configured 
   STM process.

   .. verify:: RecoveryAction - restrict possibility to offer RecoveryAction instance - no restrictions
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_RECOVERY_ACTION_ACCESS_NO_RESTRICT_00047

      Binary test:

      #. Configure RecoveryAction mapped to a STM Process without grant offer ability
      #. Start PHM Daemon with configured RecoveryAction
      #. Start STM and try to offer RecoveryAction instance
      #. Verify that offer is successful
      #. Try to invoke RecoveryHandler (of the offered RecoveryAction) from PHM daemon
      #. Verify that PHM Daemon is able to invoke the RecoveryHandler

   .. verify:: RecoveryAction - restrict possibility to offer RecoveryAction instance - allowed
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_RECOVERY_ACTION_ACCESS_PERMITTED_00047

      Binary test:

      #. Configure RecoveryAction mapped to a STM Process with grant offer ability
      #. Start PHM Daemon with configured RecoveryAction
      #. Start STM with grant offer ability and try to offer RecoveryAction instance
      #. Verify that offer is successful
      #. Try to invoke RecoveryHandler (of the offered RecoveryAction) from PHM daemon
      #. Verify that PHM Daemon is able to invoke the RecoveryHandler

   .. verify:: RecoveryAction - restrict possibility to offer RecoveryAction instance - denied
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_RECOVERY_ACTION_ACCESS_DENIED_00047

      Binary test:

      #. Configure RecoveryAction mapped to a STM Process with grant offer ability
      #. Start PHM Daemon with configured RecoveryAction
      #. Start invalid STM without grant offer ability (e.g. wrong uid) and try to offer RecoveryAction instance
      #. Verify that offer is failing
      #. Start valid STM with grant offer ability and try to offer RecoveryAction instance
      #. Verify that offer is successful
      #. Try to invoke RecoveryHandler (of the offered RecoveryAction) from PHM daemon
      #. Verify that PHM Daemon is invoking RecoveryHandler of the valid STM process

.. _additional_config_parameters:

***********************************
Additional configuration parameters
***********************************

PHM Daemon configuration
========================

Definition of SDG values for Phm Daemon configuration:

+---------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------+
| **Root SDG GID**                      | _`xAAP/PhmConfig`                                                                                                                           |
+=======================================+=============================================================================================================================================+
| **ARXML Parent**                      | GenericModuleInstantiation                                                                                                                  |
+---------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------+
| **Note**                              | This SDG class allows to configure behavior and resource consumption of PHM Daemon.                                                         |
|                                       | All attributes are optional.                                                                                                                |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| **Attribute**                         | **Type**         | **Min**   | **Max**  | **Note**                                                                                          |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`periodicity`                        | PositiveInteger  | 10        | 60000    | Periodicity of PHM daemon in milliseconds                                                         |
|                                       |                  |           |          | (influences cycle time in which supervisions are evaluated).                                      |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`enableTerminationRequest`           | Boolean          |           |          | Enable support for PHM daemon termination request. Note: Without enabling this option,            |
|                                       |                  |           |          | PHM daemon will ignore SIGTERM, SIGINT and other termination signals.                             |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`bufferSizeSupervisedEntity`         | PositiveInteger  | 100       | 65535    | The maximum number of checkpoints that can be received by PHM daemon per SupervisedEntity         |
|                                       |                  |           |          | within a PHM daemon periodicity cycle.                                                            |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`bufferSizeAliveSupervision`         | PositiveInteger  | 10        | 65535    | The maximum number of checkpoints that can be handled by PHM daemon per Alive Supervision         |
|                                       |                  |           |          | within a PHM daemon periodicity cycle.                                                            |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`bufferSizeDeadlineSupervision`      | PositiveInteger  | 10        | 65535    | The maximum number of checkpoints that can be handled by PHM daemon per Deadline Supervision      |
|                                       |                  |           |          | within a PHM daemon periodicity cycle.                                                            |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`bufferSizeLogicalSupervision`       | PositiveInteger  | 10        | 65535    | The maximum number of checkpoints that can be handled by PHM daemon per Logical Supervision       |
|                                       |                  |           |          | within a PHM daemon periodicity cycle.                                                            |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`bufferSizeLocalSupervision`         | PositiveInteger  | 10        | 65535    | The maximum number of Elementary Supervision events that can be handled by PHM daemon             |
|                                       |                  |           |          | per Local Supervision within a PHM daemon periodicity cycle.                                      |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`bufferSizeGlobalSupervision`        | PositiveInteger  | 10        | 65535    | The maximum number of Local Supervision events that can be handled by PHM daemon per              |
|                                       |                  |           |          | Supervision within a PHM daemon periodicity cycle.                                                |
+---------------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+

Definition of SDG values for Watchdog configuration:

+---------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------+
| **Root SDG GID**                | _`xAAP/Watchdogs/Watchdog`                                                                                                                  |
+=================================+=============================================================================================================================================+
| **ARXML Parent**                | Machine                                                                                                                                     |
+---------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------+
| **Note**                        | This SDG class allows to configure PHM daemon to service one or multiple watchdogs.                                                         |
|                                 |                                                                                                                                             |
|                                 | One or more watchdogs are configured by extending the `Machine` with children `xAAP/Watchdogs` and adding one or multiple `Watchdog`        |
|                                 | elements. All attributes within the `Watchdog` structure are optional.                                                                      |
+---------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| **Attribute**                   | **Type**         | **Min**   | **Max**  | **Note**                                                                                          |
+---------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`deviceFilePath`               | String           |           |          | Path to watchdog device driver file e.g. "/dev/watchdog".                                         |
|                                 |                  |           |          | Pattern: /.*                                                                                      |
+---------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`maxTimeout`                   | PositiveInteger  |    100    |  30000   | Maximum timeout for watchdog in milliseconds.                                                     |
+---------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`deactivateOnShutdown`         | Boolean          |           |          | Deactivate watchdog when PHM daemon is terminating.                                               |
+---------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
| _`requireMagicClose`            | Boolean          |           |          | Determines if the PHM will write the magic close character 'V' to the watchdog device file        |
|                                 |                  |           |          | during shutdown. Note: This requires the `deactivateOnShutdown` setting to be enabled             |
+---------------------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+


************
Assumed APIs
************

Watchdog API
============

The PHM accesses the watchdog device file through the following APIs, which are assumed to be implemented by a watchdog driver / watchdog resource manager.

.. _wdg_open:

**Opening the Watchdog Device file**

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **System call:**     | open                                                                                                                              |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters:**      | const char* pathname                                              | Path to the watchdog device file (e.g. "/dev/watchdog")       |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | int flags                                                         | O_WRONLY                                                      |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | int fileDescriptor                                                | | fileDescriptor >= 0 if successful                           |
   |                      |                                                                   | | fileDescriptor = -1 if unsuccessful                         |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | sys/ioctl.h                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Open the watchdog device file                                                                                                     |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

.. _wdg_enablecard:

**Enabling the watchdog device**

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **System call:**     | ioctl                                                                                                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters:**      | int fileDescriptor                                                | File descriptor of the opened watchdog device file            |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | | **Linux:** unsigned long int request                            | WDIOC_SETOPTIONS                                              |
   |                      | | **QNX:**   int request                                          |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | int* payload                                                      | WDIOS_ENABLECARD                                              |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | int result                                                        | | result >= 0 if successful                                   |
   |                      |                                                                   | | result < 0 when unsuccessful                                |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | sys/ioctl.h                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Enable a watchdog device (For compatibility with Linux Watchdog API)                                                              |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

.. _wdg_gettimeout:

**Getting the currently configured watchdog timeout**

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **System call:**     | ioctl                                                                                                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters:**      | int fileDescriptor                                                | File descriptor of the opened watchdog device file            |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | | **Linux:** unsigned long int request                            | WDIOC_GETTIMEOUT                                              |
   |                      | | **QNX:**   int request                                          |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | int* payload                                                      | | Output parameter for the configured timeout                 |
   |                      |                                                                   | | **Linux:** Timeout provided in seconds                      |
   |                      |                                                                   | | **QNX:** Timeout provided in milliseconds                   |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | int result                                                        | | result >= 0 if successful                                   |
   |                      |                                                                   | | result < 0 when unsuccessful                                |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | sys/ioctl.h                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Get the configured timeout for a watchdog device                                                                                  |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

.. _wdg_settimeout:

**Setting a new watchdog timeout**

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **System call:**     | ioctl                                                                                                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters:**      | int fileDescriptor                                                | File descriptor of the opened watchdog device file            |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | | **Linux:** unsigned long int request                            | WDIOC_SETTIMEOUT                                              |
   |                      | | **QNX:**   int request                                          |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | int* payload                                                      | | The target timeout. Returns applied timeout in the          |
   |                      |                                                                   | | same variable.                                              |
   |                      |                                                                   | | **Linux:** Timeout configured/returned in seconds           |
   |                      |                                                                   | | **QNX:** Timeout configured/returned in milliseconds        |
   |                      |                                                                   | | When payload==0 is passed as target timeout,                |
   |                      |                                                                   | | the watchdog shall expire immediately                       |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | int result                                                        | | result >= 0 if successful                                   |
   |                      |                                                                   | | result < 0 when unsuccessful                                |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | sys/ioctl.h                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Set the timeout for a watchdog device                                                                                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

.. _wdg_gettimeleft:

**Getting the time until watchdog expires**

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **System call:**     | ioctl                                                                                                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters:**      | int fileDescriptor                                                | File descriptor of the opened watchdog device file            |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | unsigned long int request                                         | WDIOC_GETTIMELEFT                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | int* payload                                                      | | Output parameter set to the remaining time                  |
   |                      |                                                                   | | until the watchdog device expires.                          |
   |                      |                                                                   | | **Linux:** Time returned in seconds                         |
   |                      |                                                                   | | **QNX:** Time returned in milliseconds                      |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | int result                                                        | | result >= 0 if successful                                   |
   |                      |                                                                   | | result < 0 when unsuccessful                                |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | sys/ioctl.h                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Get the remaining time until expiration of a watchdog device                                                                      |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

.. _wdg_magic_close:

**Writing magic close character to the watchdog device**

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **System call:**     | write                                                                                                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters:**      | int fileDescriptor                                                | File descriptor of the opened watchdog device file            |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | const void* buffer                                                | "V"                                                           |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | size_t size                                                       | 2                                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | int result                                                        | | result >= 0 if successful                                   |
   |                      |                                                                   | | result < 0 when unsuccessful                                |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | unistd.h                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Writing magic close char to a watchdog device                                                                                     |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

.. _wdg_disablecard:

**Disabling the watchdog device**

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **System call:**     | ioctl                                                                                                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters:**      | int fileDescriptor                                                | File descriptor of the opened watchdog device file            |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | | Linux: unsigned long int request                                | WDIOC_SETOPTIONS                                              |
   |                      | | Qnx:   int request                                              |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | int* payload                                                      | WDIOS_DISABLECARD                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | int result                                                        | | result >= 0 if successful                                   |
   |                      |                                                                   | | result < 0 when unsuccessful                                |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | sys/ioctl.h                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Disable a watchdog device (For compatibility with Linux Watchdog API)                                                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+

.. _wdg_close:

**Closing the watchdog device**

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **System call:**     | close                                                                                                                             |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters:**      | int fileDescriptor                                                | File descriptor of the opened watchdog device file            |
   |                      |                                                                   |                                                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Returns:**         | int result                                                        | | result = 0 if successful                                    |
   |                      |                                                                   | | result != 0 when unsuccessful                               |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | sys/ioctl.h                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Closing the watchdog device file descriptor                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
