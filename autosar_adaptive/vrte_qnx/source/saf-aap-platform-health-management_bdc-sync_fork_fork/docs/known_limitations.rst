#################
Known Limitations
#################

**************************
Incomplete Functionalities
**************************

Functionalities and APIs that are partially implemented, or dependencies that
are not yet fulfilled that limit the usage of a feature.

Supervision Mode
================

Information: Supervision Mode Concept
-------------------------------------
* Configured Supervisions are activated and deactivated based on the states of a process (init, running, terminating, 
  terminated)
* Process states are reported by EXM to PHM.
* Some of below limitations result from PHM while PHM is not receiving or wrongly receiving process states from EXM.
* Further details are available here:
    - :ref:`Mode dependency concept<mode-dependency-concept>`

Self-terminating Process is not supported
-----------------------------------------
* **ID:** 53538
* **Status:** known
* **Detailed Description:** Start and stop of process monitoring according to :need:`SWS_PHM_00240`, :need:`SWS_PHM_00241` is not supported for
  self-terminating processes because process-state notification for self-terminating processes is not supported by EXM. 
* **Problem Context:** When supervised entity with self-terminating process is configured for supervision
* **Impact:** PHM daemon does not start due to error "Could not create all necessary Process States". 
* **Possible Workarounds:** None
* **Fix planned for:** not planned

Alive Supervision
=================

Configuration of Max Margin
---------------------------
* **ID:** 28094
* **Status:** known
* **Detailed Description:**
    - :need:`TPS_MANI_03576` cannot be completely verified due to impossible INF configuration (infinity for positive integer)
    - AUTOSAR specification requires correction/update for this requirement
* **Problem Context:** When a user tries to configure INF to check behavior with max margin
* **Impact:** Not supported from PHM factory
* **Possible Workarounds:** UINT32_MAX must be used instead of INF for maximum margin
* **Fix planned for:** not planned

Watchdog functionality
======================
* **ID:** 42742
* **Status:** known
* **Detailed Description:** Currently only watchdog kicker is supported, and not window or question answer watchdogs.
  refer to requirements: :need:`SWS_SAF_PHM_SUPPORT_WINDOW_WATCHDOG_00012`, :need:`SWS_SAF_PHM_SUPPORT_QUESTION_ANSWER_WATCHDOG_00013`
* **Problem Context:** The watchdog supported is timeout based and hence it will be serviced when the timeout lapses
* **Impact:** None
* **Possible Workarounds:** None
* **Fix planned for:** not planned

Recovery Action
===============
* **ID:** 62736
* **Status:** known
* **Detailed Description:** The reaction on timeout to STM according to :need:`SWS_PHM_00104` is satisfied with the following limitation:
  The actual RecoveryAction timeout tolerance is always a multiple of the phm daemon `periodicity` e.g.:
  - Phm daemon `periodicity`: 100 ms
  - RecoveryAction timeout: 220 ms
  - Resulting timeout tolerance: 300 ms (<=300ms valid, >300ms Watchdog error escalation)
* **Problem Context:** User tries to configure a RecoveryAction timeout to limit the maximum allowed time for State Management reply.
* **Impact:** Delayed Sate Management reply is not detected as long as the delay is up to one daemon cycle time.
* **Possible Workarounds:** Configure the phm daemon `periodicity` to a smaller value to achieve the desired timeout tolerance.
* **Fix planned for:** R25-01

PHM Machine Configuration
=========================

Fixed SupervisedEntity buffer size
----------------------------------
* **ID:** 46872
* **Status:** known
* **Detailed Description:**
    - The `bufferSizeSupervisedEntity` parameter of the PHM machine configuration :need:`SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032` is currently not supported.
      It can be configured in ARXML, but will not affect the buffer size of a SupervisedEntity.
    - Instead, a fixed buffer size for storing up to 512 checkpoints per SupervisedEntity is used.
    - If `bufferSizeSupervisedEntity` is configured to a value other than 512, a warning is logged by PHM Daemon during startup.
* **Problem Context:** When an application reports more than 512 checkpoints within a phm daemon cycle.
* **Impact:** Phm daemon detects the buffer overflow and moves affected supervisions to EXPIRED state.
* **Possible Workarounds:** 
    - Configure a smaller phm daemon cycle (`periodicity` parameter in the Machine Configuration) so that phm daemon
      will read out the buffer more often. Alternatively, make applications report checkpoints less frequently.
* **Fix planned for:** R25-04

PHM Configuration
=================

Single SwCluster with Multiple PhmContributions
-----------------------------------------------
* **ID:** 62789
* **Status:** known
* **Detailed Description:** The TPS manifest constraints :need:`CONSTR_3630` & **CONSTR_1787** are not tested and accordingly, 
  If a process from a SwCluster is referenced in multiple PhmContributions, currently
  DSL build may not throw any error. However this configuration generates incorrect configuration files and is not 
  verified in dynamic tests.
* **Problem Context:** Configuration of a process from a SwCluster in multiple PhmContributions
* **Impact:** Supervision may not work according to AUTOSAR requirements
* **Possible Workarounds::** A process from a SwCluster shall be configured with single PhmContribution only.
* **Fix planned for:** not planned

Heap Memory Allocation after kRunning
=====================================

* **ID:** 70248
* **Status:** known
* **Detailed Description:** If the RecoveryAction API is used by any application, during initialization PHM will register 
  a service handler to be called as soon as the the RecoveryAction service is offered (the service is offered internally in the RecoveryAction API implementation, when RecoveryAction::Offer() is invoked).
  If the service is offered after PHM reports kRunning, the service handler within PHM daemon will allocate heap after kRunning for proxy initialization.

  The RecoveryAction API is used by STM and STM can only start after PHM reports kRunning. Therefore, PHM will allocate heap after kRunning for communication with STM.
* **Problem Context:** Initialization of RecoveryAction proxy within PHM daemon.
* **Impact:**  PHM daemon will allocate heap memory after kRunning for every application using the RecoveryAction API:

  * If RecoveryAction is used only by STM then heap memory is still allocated within the system initialization phase. 
  * If RecoveryAction is used by other applications, then depending on the startup of these applications, heap allocation in PHM daemon may be after system initialization phase.

* **Possible Workarounds::** None.
* **Fix planned for:** Release 24-10

*********************
Permanent Limitations
*********************

Supervisions
============

Clock Accuracy
--------------
* **Detailed Description:**
    - Timestamps for checkpoints is limited to clock accuracy, which is typically 1 ms
* **Problem Context:** When a user tries to configure supervisions beyond the clock accuracy limit
* **Impact:** Incorrect supervisions according to configuration
* **Possible Workarounds:** User needs to account for checkpoint timestamp accuracy within his configuration
    - Alive Supervision
        - Refer to configuration of Reference Cycle (below)
    - Deadline Supervision
        -  Min Deadline: MinDeadline +- clock accuracy [ms] (e.g. configured 10 ms equals to: 10 ms +- 1 ms)
        -  Max Deadline: MaxDeadline +- clock accuracy [ms] (e.g. configured 100 ms equals to: 100 ms +- 1 ms)
    - Global Supervision
        - Refer to Configuration of Expired Supervision Tolerance (below)

Global Supervision
==================

Configuration of Expired Supervision Tolerance
----------------------------------------------

* **Detailed Description:**
    - According to AR 21-11 user can configure different "Expired Supervision Tolerance" value for different supervision modes. 
      Nevertheless, the standard did not specify a detailed condition for switching the value used in Global Supervision's. 
      Therefore it might be implemented differently.

      - Implemented:

        - Expired Supervision Tolerance is switched to the value configured for the target supervision mode
          when the first PHM supervised process is started/restarted when transitioning to the target Function Group State.

      - Other possible implementations (not supported):

        - Expired Supervision Tolerance is switched to the value configured for the target supervision mode
          when the Function Group State is requested by STM.
        - Expired Supervision Tolerance is switched to the value configured for the target supervision mode when
          the Function Group State is reached.

    - Rationale: Elementary Supervisions are Function Group State based on a process granularity (e.g. ProcessA started
      for Function Group State A) and the Global Supervision is calculating a "worst-of" all referenced Elementary
      Supervisions (in AR 21-11 indirectly referenced via the Local Supervisions).

* **Problem Context:** 
    - When a user configures "Supervision Mode" dependent "Expired Supervision Tolerance" and the switch between these
      Modes does **NOT** require the start or restart of any PHM supervised process state.
* **Impact:** 
    - At "Supervision Mode" switch, Debouncing of Global Supervision will only consider the "Expired Supervision Tolerance"
      value configured for the current mode and does **NOT SWITCH** to the value configured for the target mode.
* **Possible Workarounds:** 
    - Configure the Supervision Mode dependent Expired Supervision Tolerance within the following constraint:

        - Supervision Modes require state dependent startup configuration differences for at least one PHM supervised
          process (e.g. start/restart) monitored within a Global Supervision.

Recovery Action
===============

RecoveryAction::GetGlobalSupervisionStatus() API is not supported
-----------------------------------------------------------------

* **Detailed Description:**
    - RecoveryAction::GetGlobalSupervisionStatus() API is supposed to return the status of the GlobalSupervision that is associated 
      with the given RecoveryAction instance.
    - However, multiple different GlobalSupervisions can be mapped to the same RecoveryAction instance by defining a RecoveryNotification for each
      GlobalSupervision and mapping each RecoveryNotification to the same PPortPrototype (RecoveryAction) using RecoveryNotificationToPPortPrototypeMapping elements. 
    - When multiple GlobalSupervisions are mapped to the same RecoveryAction instance, it is not clear which GlobalSupervision status
      shall be returned by the API. The API only allows to return a single GlobalSupervision status.

* **Problem Context:** 
    - Invoking API method RecoveryAction::GetGlobalSupervisionStatus()

* **Impact:** 
    - RecoveryAction::GetGlobalSupervisionStatus() API has been disabled and will always return error code ara::phm::PhmErrc::kServiceNotAvailable.

* **Possible Workarounds:** 
    - By overriding RecoveryHandler() or RecoveryHandlerAsync(), the user will get to know that a GlobalSupervision mapped to the 
      RecoveryAction instance has moved to STOPPED state.
