.. sectnum::

************************************
Introduction and functional overview
************************************

*********************
Related documentation
*********************

[_`DOC_RSHealthMonitoring`] "Requirements on Health Monitoring"; Publisher: AUTOSAR

[_`DOC_xAAPSafetyManual`] "xAAP Safety Manual"; R22-08; Publisher: Robert Bosch GmbH

********************
Requirements Tracing
********************

The following tables reference the requirements specified in [`DOC_RSHealthMonitoring`_] and [`DOC_xAAPSafetyManual`_]
and links to the fulfillment of these.

   ================ ================================================================ ========================================================
   **Requirement**  **Description**                                                  **Satisfied by**
   ================ ================================================================ ========================================================
   [_`RS_HM_09244`] Health Monitoring shall support timeout watchdogs.               SWS_SAF_PHM_SUPPORT_TIMEOUT_WATCHDOG_00011
   [_`RS_HM_09245`] Health Monitoring shall support window watchdogs.                SWS_SAF_PHM_SUPPORT_WINDOW_WATCHDOG_00012
   [_`RS_HM_09246`] Health Monitoring shall support question-answer watchdogs.       SWS_SAF_PHM_SUPPORT_QUESTION_ANSWER_WATCHDOG_00013
   [_`RS_HM_09247`] Health Monitoring shall support modes of the hardware watchdogs. | SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014
                                                                                     | SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015
   [_`RS_HM_09248`] Health Monitoring shall support different watchdog realizations. SWS_SAF_WATCHDOG_DEVICE_ACCESS_BY_SEPARATED_DRIVER_00007
   [_`RS_HM_09028`] Health Monitoring shall support multiple watchdogs.              SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016
   [_`AOU_PHM_001`] Hardware watchdog monitoring of Platform Health Management.      SWS_SAF_PHM_MONITORED_BY_WATCHDOG_00017
   ================ ================================================================ ========================================================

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

***************************
Constraints and assumptions
***************************

.. need:: Definition of maximum range of Alive Indications
   :id: CONSTR_SAF_ALIVE_SUPERVISION_EXPECTED_INDICIATION_RANGE_00019
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The addition of AliveSupervision.maxMargin and AliveSupervision.expectedAliveIndications range shall be less than or 
   equal to UINT32 limit.

   .. verify:: Alive maxMargin within uint32 limit
      :id: VC_CONSTR_SAF_ALIVE_SUPERVISION_EXPECTED_INDICIATION_RANGE_00019

      #. Try to configure Alive supervision where maxMargin + expectedAliveIndications value are greater than uint32_max value.
      #. Verify that, this configuration can't be successfully generated as flatcfg.bin file

.. need:: Reference of LogicalSupervision.initialCheckpoint and LogicalSupervision.finalCheckpoint
   :id: CONSTR_SAF_LOGICAL_SUPERVISION_CHECKPOINT_ID_00020
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   At the time of deployment of a LogicalSupervision, reference to the LogicalSupervision.initialCheckpoint and 
   LogicalSupervision.finalCheckpoint shall use a different checkpointId.

   .. verify:: Logical supervision different initial and final checkpoints
      :id: VC_CONSTR_SAF_LOGICAL_SUPERVISION_CHECKPOINT_ID_00020

      #. Try to configure logical supervision with both initial and final checkpoints references same checkpoint.
      #. Verify that, this configuration can't be successfully generated as flatcfg.bin file

.. need:: Relation of Watchdog timeout and daemon periodicity
   :id: CONSTR_SAF_WATCHDOG_TIMEOUT_DAEMON_PERIODICITY_00021
   :status: verified
   :safety_level: QM
   :securityrelevant: False

   The maximum timeout of any configured watchdog shall not be less than the daemon periodicity.

   .. verify:: Invalid watchdog timeout and daemon periodicity combination
      :id: VC_CONSTR_SAF_WATCHDOG_TIMEOUT_DAEMON_PERIODICITY_00021

      #. Configure a watchdog device with maximum timeout less than the configured daemon periodicity
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Change the maximum timeout to be larger than or equal to the periodicity
      #. Verify that configuration is now successfully generated

.. need:: Single PHM daemon config per machine
   :id: CONSTR_SAF_SINGLE_PHM_DAEMON_CONFIG_PER_MACHINE_00022
   :status: verified
   :safety_level: QM
   :securityrelevant: False

   There shall be at most one `PhmConfig` element per `Machine`.

   .. verify:: Invalid number of `PhmConfigs` per `Machine`
      :id: VC_CONSTR_SAF_SINGLE_PHM_DAEMON_CONFIG_PER_MACHINE_00022

      #. Configure more than one `PhmConfig` for the same `Machine`
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure only a single `PhmConfig` for the same `Machine`
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. need:: Watchdog device file needs to be an absolute path
   :id: CONSTR_SAF_WATCHDOG_DEVICE_FILE_PATH_PATTERN_00023
   :status: verified
   :safety_level: QM
   :securityrelevant: False

   The device file path of a configured watchdog device shall start with a slash ("/").

   .. verify:: Watchdog device file needs to be an absolute path
      :id: VC_CONSTR_SAF_WATCHDOG_DEVICE_FILE_PATH_PATTERN_000023

      #. Configure a watchdog device with an invalid device file path that does not start with a "/"
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure the watchdog device with a valid device file path
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. need:: Deactivation of Watchdog when daemon shutdown is disabled
   :id: CONSTR_SAF_WATCHDOG_DEACTIVATION_DAEMON_SHUTDOWN_DISABLED_00024
   :status: verified
   :safety_level: QM
   :securityrelevant: False

   A warning shall be displayed when configuring PHM daemon to deactivate a watchdog device on shutdown while also disabling the PHM daemon shutdown. 

   .. verify:: Deactivation of Watchdog when daemon shutdown is disabled
      :id: VC_CONSTR_SAF_WATCHDOG_DEACTIVATION_DAEMON_SHUTDOWN_DISABLED_00024

      #. Configure a phm machine config with a watchdog device that should be deactivated on shutdown
      #. For the same machine, configure phm daemon with disabled shutdown
      #. Verify that a warning is displayed when generating the flatcfg.bin file
      #. Change the phm daemon configuration to enable shutdown
      #. Verify that no warning is displayed when generating the flatcfg.bin file

.. need:: Watchdog device with magic close and disabled deactivation
   :id: CONSTR_SAF_WATCHDOG_MAGIC_CLOSE_DISABLED_DEACTIVATION_00025
   :status: verified
   :safety_level: QM
   :securityrelevant: False

   A warning shall be displayed when configuring PHM daemon not to deactivate a watchdog device, yet the watchdog device is configured with a magic close operation.

   .. verify:: Watchdog device with magic close and disabled deactivation
      :id: VC_CONSTR_SAF_WATCHDOG_MAGIC_CLOSE_DISABLED_DEACTIVATION_00025

      #. Configure a phm machine config with a watchdog device that should not be deactivated on shutdown but that does require a magic close operation
      #. Verify that for a warning is displayed when generating the flatcfg.bin file
      #. Change the watchdog device configuration to deactivate the watchdog device on shutdown
      #. Verify that no warning is displayed when generating the flatcfg.bin file

************
Requirements
************

.. sw_req:: Configurable Cycle Time
   :id: SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_DAEMON

   The user of PHM daemon shall be able to specify a fixed cycle time during deployment of the phm daemon.

   .. verify:: A configurable cycle time for the PHM daemon
      :id: VC_SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002

      Binary test:

      #. Verify that a configured, well-formed time interval in milliseconds specified by the user as part of the PHM Daemon configuration (machine configuration).

      Note: Negative test cases are handled by constraints of the tooling, which does not allow configuring an invalid cycle time.


**Rationale:**
Projects will vary in their timing requirements. In order to support a wide range and to provide users
flexibility, the cycle time shall be *post-build configurable*.
Timing of processes is an Adaptive Execution Management related configuration, the arguments for starting a process
is done in the Execution Manager configuration. Therefore this attribute was not added to the PHM configurations.


.. sw_req:: Transition of global supervision status from EXPIRED to OK
   :id: SWS_SAF_GLOBAL_SUPERVISION_TRANSITION_00001
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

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


.. sw_req:: Single instance for PHM daemon
   :id: SWS_SAF_SINGLE_INSTANCE_PHM_DAEMON_00003
   :status: verified
   :safety_level: QM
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


.. sw_req:: Watchdog reaction for unavailable recovery handler
   :id: SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_DAEMON

   If recovery handler is not available while recovery notification is in progress,
   `Platform Health Management`_ shall stop calling
   WatchdogInterface::AliveNotification and call WatchdogInterface::FireWatchdogReaction.

   .. verify:: Verify watchdog reaction for unavailable recovery handler
      :id: VC_SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004

      Binary test:

      #. Ensure that the SM process has stopped offering the service of the RecoveryHandler method,
         using the call to StopOffer() method.
      #. Verify that the trigger of RecoveryHandler method by PHM daemon fails as the service was not offered.
      #. Verify that the watchdog reaction is triggered due to the occurred watchdog timeout.

.. sw_req:: Enable watchdog
   :id: SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG

   If one ore more watchdog devices are configured for PHM, when PHM daemon starts up, PHM daemon shall enable all configured watchdog devices.

   .. verify:: Watchdog is not enabled
      :id: VC_SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018

      Binary test:

      #. Run PHM daemon, providing a machine configuration without any watchdog configured
      #. Ensure SM is stopped or RecoveryHandler method StopOffer() is called.
      #. Trigger supervision fault and verify that no watchdog reaction is triggered.
      #. Run PHM daemon, providing a machine configuration with a watchdog configured
      #. Ensure SM is stopped or RecoveryHandler method StopOffer() is called.
      #. Trigger supervision fault and verify that watchdog reaction is triggered.

.. sw_req:: Max. watchdog timeout supported
   :id: SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG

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
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON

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
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The watchdog device shall be accessed via POSIX read/write/ioctl operations to a provided device file e.g. named
   /dev/watchdog.

   (`RS_HM_09248`_)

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


.. sw_req:: Watchdog device drivers compatible to Linux Watchdog API
   :id: SWS_SAF_WATCHDOG_FOLLOW_LINUX_WATCHDOG_API_00008
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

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
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG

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
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_DAEMON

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
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG

   The PHM shall support device drivers for simple timeout watchdogs, i.e. watchdogs that require that specific
   value(s) are written within a defined timeout.

   (`RS_HM_09244`_)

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
   :safety_level: QM
   :securityrelevant: False

   The PHM shall support device drivers for window watchdogs, i.e. where the watchdog requires a correct value to be
    written within a defined min./max. time window.

   (`RS_HM_09245`_)

   .. verify:: PHM supports timeout watchdogs
      :id: VC_SWS_SAF_PHM_SUPPORT_WINDOW_WATCHDOG_00012

      Binary test:

      #. Ensure that one window watchdog is available and watchdog device driver is up and running.
      #. Run PHM daemon and ensure the watchdog is configured for use by the PHM.
      #. Verify that the PHM daemon services the watchdog device periodically while the time window is "open".


.. sw_req:: Support device drivers for question-answer watchdogs.
   :id: SWS_SAF_PHM_SUPPORT_QUESTION_ANSWER_WATCHDOG_00013
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The PHM shall support device drivers for question-answer watchdogs, i.e. where the response provided to the
   watchdog depends on question from the watchdog.

   (`RS_HM_09246`_)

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
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG

   The PHM shall support watchdog device drivers which provide no-way-out (once watchdog enabled no possibility to disable it again)
   capability.

   (`RS_HM_09247`_)

   .. verify:: PHM supports watchdog with no-way-out capability
      :id: VC_SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_NO_WAY_OUT_00014

      Binary test:

      #. Ensure that one watchdog with active no-way-out mode is configured for use by the PHM.
      #. Ensure PHM is running without any supervision failures.
      #. Send termination signal to the PHM daemon.
      #. Verify that a watchdog reaction is triggered after configured watchdog timeout is elapsed.


.. sw_req:: Support watchdog device drivers that provide magic close capability.
   :id: SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG

   The PHM shall support watchdog device drivers which provide magic close (disable watchdog only by additional magic close write
   operation) capability.

   (`RS_HM_09247`_)

   .. verify:: PHM supports watchdog with magic close capability
      :id: VC_SWS_SAF_PHM_SUPPORT_WATCHDOG_WITH_MAGIC_CLOSE_00015

      Binary test:

      #. Ensure that one watchdog with active magic close feature is configured for use by the PHM.
      #. Ensure PHM is running without any supervision failures.
      #. Send termination signal to the PHM daemon.
      #. Verify that the watchdog is disabled.


.. sw_req:: Support multiple watchdogs.
   :id: SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_DAEMON

   The PHM shall support the use of multiple watchdogs, of the same or different type, with the same or different
   configuration.

   (`RS_HM_09028`_)

   .. verify:: PHM supports multiple watchdogs
      :id: VC_SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016

      Binary test:

      #. Ensure that at least two watchdogs are available and watchdog device drivers are up and running.
      #. Run PHM daemon and ensure that at least two of the watchdogs are configured for use by the PHM.
      #. Verify that the PHM daemon services the watchdog devices periodically as configured.


.. sw_req:: PHM daemon monitored by watchdog.
   :id: SWS_SAF_PHM_MONITORED_BY_WATCHDOG_00017
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If there is at least one watchdog configured for the use by PHM the PHM daemon shall service the watchdog
   only if daemon's health status is ok respectively the daemon is working properly.

   (`AOU_PHM_001`_)

   .. verify:: PHM daemon monitored by watchdog
      :id: VC_SWS_SAF_PHM_MONITORED_BY_WATCHDOG_00017

      Binary test:

      #. Ensure that one watchdog is configured for use by the PHM.
      #. Ensure PHM is running without any supervision failures.
      #. Falsify the monitored operation of the PHM daemon.
      #. Verify that a watchdog reaction is done after the watchdog timeout is expired.

.. sw_req:: PHM logs the remaining time of watchdog device.
   :id: SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_00021
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG

   The PHM shall log the remaining time of the watchdog before the PHM reconfigures the watchdog timeout.

   .. verify:: PHM logs the remaining time of watchdog device
      :id: VC_SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_00021

      Binary test:

      #. Ensure that at least one watchdog is available and watchdog device drivers are up and running.
      #. Ensure the watchdog device is enabled.
      #. Ensure PHM is running without any supervision failures.
      #. Verify if PHM logs the remaining time of the watchdog.
      #. Validate the watchdog remaining time from the configured timeout.

.. sw_req:: PHM daemon shutdown
   :id: SWS_SAF_PHM_SHUTDOWN_00026
   :status: verified
   :safety_level: QM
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

.. sw_req:: Configurable buffer size for Alive Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY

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

.. sw_req:: Configurable buffer size for Deadline Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY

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

.. sw_req:: Configurable buffer size for Logical Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY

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

.. sw_req:: Configurable buffer size for Local Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY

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

.. sw_req:: Configurable buffer size for global Supervision
   :id: SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY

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

.. sw_req:: Configurable buffer size for SupervisedEntity
   :id: SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032
   :status: draft
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY

   If PHM daemon is configured with a user-defined buffer size for local supervision via the `bufferSizeSupervisedEntity`_ parameter,
   the PHM Daemon shall buffer up to the configured number of checkpoints to be handled in the next daemon cycle for every SupervisedEntity.

   Note: Supervised Entity Buffer Size is not configurable until pipc migration. 

   .. verify:: Configurable buffer size for SupervisedEntity
      :id: VC_SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032

      Binary test:

      #. Create PHM Daemon config with supervised entity buffer size configured
      #. Start PHM Daemon with any configured supervision
      #. Report as many checkpoints as the configured buffer size within the same daemon cycle
      #. Verify that PHM Daemon handles the checkpoints without buffer overflow
      #. Repeat the test with a higher number of checkpoints than the configured buffer size
      #. Verify that PHM Daemon experiences a buffer overflow for the supervised entity

.. sw_req:: PHM daemon checks version compatibility of SWCL flatbuffer configuration files
   :id: SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_00033
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   PHM daemon shall terminate if any loaded SWCL flatbuffer file (`phm__<SWCL name>_flatcfg.bin`) is not compatible.
   A version is compatible iff the flatbuffer file major version is equal to 
   the PHM daemon supported major version and the flatbuffer file minor version is equal or higher the PHM daemon supported minor version.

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


.. sw_req:: SupervisedEntity instantiation fails if process configuration file is incompatible
   :id: SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If the process-specific flatbuffer configuration file (`phm_<process name>__<SWCL name>_flatcfg.bin`) is not compatible to the phm-lib supported flatbuffer version, the instantiation of SupervisedEntity shall fail with std::runtime_error exception.
   A version is compatible iff the flatbuffer file major/minor version is equal to 
   the PHM lib supported major version and the flatbuffer file minor version is equal or higher the PHM lib supported minor version.

   .. verify:: SupervisedEntity instantiation fails if process configuration file is incompatible
      :id: VC_SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_POSITIVE_00034_1

      Component test:

      #. Create ARXML configuration with a configured SupervisedEntity instance for checkpoint reporting
      #. Instantiate a SupervisedEntity with a compatible process-specific flatbuffer configuration file
      #. Verify that the SupervisedEntity is successfully instantiated

   .. verify:: SupervisedEntity instantiation fails if process configuration file is incompatible
      :id: VC_SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_NEGATIVE_00034_2

      Component test:

      #. Create ARXML configuration with a configured SupervisedEntity instance for checkpoint reporting
      #. Instantiate a SupervisedEntity with a process-specific flatbuffer configuration file where the major version is incompatible
      #. Verify that the instantiation of SupervisedEntity fails
      #. Repeat the test with a flatbuffer file where the major version is compatible but not the minor version

.. sw_req:: PHM daemon checks version compatibility of Machine Configuration flatbuffer file
   :id: SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_MACHINE_CONFIG_00035
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   PHM daemon shall terminate if the loaded machine configuration flatbuffer file (`phmcore__<SWCL name>_flatcfg.bin`) is not compatible.
   A version is compatible iff the flatbuffer file major/minor version is equal to 
   the PHM daemon supported major version and the flatbuffer file minor version is equal or higher the PHM daemon supported minor version.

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
