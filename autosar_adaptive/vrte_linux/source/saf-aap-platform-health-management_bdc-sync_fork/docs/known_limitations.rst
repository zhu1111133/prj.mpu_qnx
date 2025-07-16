#################
Known Limitations
#################

*************
Known Defects
*************

- None

**************************
Incomplete Functionalities
**************************

Functionalities and APIs that are partially implemented, or dependencies that
are not yet fulfilled that limit the usage of a feature.

Supervision Mode
================

* **Detailed Description:**
    - Supervision based on Supervision Modes is not yet supported
    - Supervision Mode is mandatory in the configuration
    - Supervisions will be active INDEPENDENT of Function Group State (Supervision Mode)
* **Problem Context:** When a user tries to configure PHM supervision based on a Supervision Mode
* **Impact:** All configured PHM supervisions will be active independent on the current Function Group State (Supervision Mode)
* **Possible Workarounds::** User needs to configure a common supervision independent of the Mode

Deadline supervision
====================

* **Detailed Description:** Deadline supervision results in a failed supervision status if the source checkpoint was 
  reported and the process was terminated before reporting the target checkpoint even if due to a normal mode change.   
* **Problem Context:** Termination of the supervised process due to mode change
* **Impact:** Mode change may cause incorrect failed supervision reaction
* **Possible Workarounds::** None

Alive Supervision
=================

Configuration of Max Margin
---------------------------
* **Detailed Description:**
    - TPS_MANI_03576 cannot be completely verified due to impossible INF configuration (infinity for positive integer)
    - AUTOSAR specification requires correction/update for this requirement
* **Problem Context:** When a user tries to configure INF to check behavior with max margin
* **Impact:** Not supported from PHM factory
* **Possible Workarounds::** UINT32_MAX must be used instead of INF for maximum margin

Start of Alive Supervision
---------------------------
* **Detailed Description:**
    - PHM requirements (SWS_PHM_00241, _00242, _00243) are not precise enough when to start Alive Supervision reference cycle.
    - AUTOSAR specification requires update for these requirements
    - Execution Management Interface for distribution process state information to PHM is not yet available.
    - Alive Supervision reference cycle is starting with the first reporting of the related checkpoint in the current PHM implementation.
* **Problem Context:** When an application never reports the checkpoint monitored by an Alive Supervision
* **Impact:** Erroneous behavior of Supervised Entity cannot be detected
* **Possible Workarounds::** None - Will be fixed once Mode Dependency gets fully introduced in PHM (Alive Supervision will start with
  related process reporting kRunning)

Stop of Alive Supervision
-------------------------
* **Detailed Description:** 
    - Alive supervision monitoring cannot be stopped.
    - Interface between Exeuction Management and PHM is not yet established.
* **Problem Context:** When an alive supervised application is terminated via Execution Management, the configured Alive Supervision will continue.
* **Impact:** Alive Supervision will fail, after terminating the supervised application.
* **Possible Workarounds::** None

Global Supervision
==================

Global Supervision State
------------------------
* **Detailed Description:** The Global Supervision status "kStopped" is not changed after it is activated once per PHM daemon execution
* **Problem Context:** When there is a state change for the global supervision post setting to kStopped
* **Impact:** The Global Supervision status will not reflect any state other than kStopped once activated by PHM daemon
* **Possible Workarounds::** None

Configuration of Expired Supervision Tolerance
----------------------------------------------
* **Detailed Description:**
    - Supervision based on Supervision Modes is not yet supported
    - Supervision Mode is mandatory to select the Expired Supervision Tolerance
    - One Expired Supervision Tolerance will be chosen independent of the current Function Group State
* **Problem Context:** When a user tries to configure Expired Supervision Tolerance dependent on the Supervision Mode
* **Impact:** Global Supervisions are likely to choose the wrong Expired Supervision Tolerance which is not intended for the active Function Group State
* **Possible Workarounds::** Configure the same Expired Supervision Tolerance in all SupervisionModes within one Global Supervision

Watchdog functionality
======================

* **Detailed Description:** Currently only watchdog kicker is supported, and not window watchdog
* **Problem Context:** The watchdog supported is timoeout based and hence it will be serviced when the timeout lapses
* **Impact:** None
* **Possible Workarounds::** None

Recovery Action
===============

* **Detailed Description:** The ara::phm::RecoveryAction::RecoveryHandler API is demanding a processExecutionError.
  This value is currently defaulted to 0 and does not contain the value configured in the startupConfiguration. 
* **Problem Context:** Consideration of executionError for the RecoveryHandler API
* **Impact:** RecoveryHandler can only identify the failed FunctionGroup but not the failed process
* **Possible Workarounds::** None

PHM Machine Configuration
=========================

The `bufferSizeSupervisedEntity` parameter of the PHM machine configuration is not supported.
It can be configured in ARXML, but will not affect the buffer size of a SupervisedEntity.
A warning is logged by PHM Daemon during startup in case `bufferSizeSupervisedEntity` was configured.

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
* **Possible Workarounds::** User needs to account for checkpoint timestamp accuracy within his configuration
    - Alive Supervision
        - Refer to configuration of Reference Cycle (below)
    - Deadline Supervision
        -  Min Deadline: MinDeadline +- clock accuracy [ms] (e.g. configured 10 ms equals to: 10 ms +- 1 ms)
        -  Max Deadline: MaxDeadline +- clock accuracy [ms] (e.g. configured 100 ms equals to: 100 ms +- 1 ms)
    - Global Supervision
        - Refer to Configuration of Expired Supervision Tolerance (below)

Alive Supervision
=================

History buffer size
-------------------
* **Detailed Description:**
    - The history buffer size used for Alive Supervisions is limited to 100 checkpoint entries per
      Supervised Entity.
* **Problem Context:** Application which reports larger number of Alive Supervision checkpoints in a single PHM
  daemon cycle
* **Impact:** The Alive Supervision of the Supervised Entity switches to expired status
* **Possible Workarounds::**
    - Report less checkpoints per PHM daemon cycle time OR
    - Decrease PHM daemon cycle time

Deadline Supervision
====================

History buffer size
-------------------
* **Detailed Description:**
    - The history buffer size used for Deadline Supervisions is limited to 100 checkpoint entries per
      Supervised Entity.
* **Problem Context:** Application which reports larger number of Deadline Supervision checkpoints in a single PHM
  daemon cycle
* **Impact:** The Deadline Supervision of the Supervised Entity switches to expired status
* **Possible Workarounds::**
    - Report less checkpoints per PHM daemon cycle time OR
    - Decrease PHM daemon cycle time

Logical Supervision
===================

History buffer size
-------------------
* **Detailed Description:**
    - The history buffer size used for Logical Supervisions is limited to 100 checkpoint entries per
      Supervised Entity.
* **Problem Context:** Application which reports larger number of Logical Supervision checkpoints in a single PHM
  daemon cycle
* **Impact:** The Logical Supervision of the Supervised Entity switches to expired status
* **Possible Workarounds::**
    - Report less checkpoints per PHM daemon cycle time OR
    - Decrease PHM daemon cycle time

Local Supervision
=================

History buffer size
-------------------
* **Detailed Description:**
    - The history buffer size used for Local Supervisions is limited to 100 checkpoint entries per
      Supervised Entity.
* **Problem Context:** Application which reports larger number of Alive/Deadline/Logical Supervision checkpoints in 
    a single PHM daemon cycle
* **Impact:** The Local Supervision of the Supervised Entity switches to expired status
* **Possible Workarounds::**
    - Report less checkpoints per PHM daemon cycle time OR
    - Decrease PHM daemon cycle time

Global Supervision
==================

History buffer size
-------------------
* **Detailed Description:**
    - The history buffer size used for Global Supervisions is limited to 100 checkpoint entries per
      Supervised Entity.
* **Problem Context:** Application which reports larger number of Alive/Deadline/Logical Supervision checkpoints in 
    a single PHM daemon cycle
* **Impact:** The Global Supervision of the Supervised Entity switches to expired status
* **Possible Workarounds::**
    - Report less checkpoints per PHM daemon cycle time OR
    - Decrease PHM daemon cycle time

Configuration of Expired Supervision Tolerance
----------------------------------------------
* **Detailed Description:**
    - PHM daemon is analyzing the supervisions after 1 PHM daemon cycle
    - PHM daemon cycle history reconstruction is only done for checkpoint based supervisions (Alive, Deadline, Logical)
    - PHM daemon cycle history reconstruction across Supervised Entities is limited to clock accuracy (typically 1ms)
    - Events for Local and Global Supervision are not history reconstructed, instead accumulated from the checkpoint based supervisions
        - Worst case (state) is always detected, e.g. Deadline incorrect -> Local expired -> Global expired (Stopped in case of Expired Supervision Tolerance = 0)
* **Problem Context:** When a user tries to configure a Expired Supervision Tolerance between: 0 ms < expired < 2 * PHM daemon cycle time [ms] (e.g. default cycle time 10 ms: 0 ms < expired < 20 ms)
* **Impact:** Debouncing from Global Supervision Status Expired to Stopped will not be correct according to configured Expired Supervision Tolerance
* **Possible Workarounds::** User needs to account for Expired Supervision Tolerance accuracy
    - Min Expired Supervision Tolerance: 2 * PHM daemon cycle time [ms] (e.g. default cycle time 10 ms => 20 ms)
    - Accuracy of Expired Supervision Tolerance: 1 PHM daemon cycle time [ms] (e.g. Default cycle time 10 ms)
    - Resulting Expired Supervision Tolerance for above examples: 20 ms +-10 ms
