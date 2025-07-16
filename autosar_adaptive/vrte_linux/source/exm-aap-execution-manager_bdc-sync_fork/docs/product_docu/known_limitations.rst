#################
Known Limitations
#################

*************
Known Defects
*************

Failure after posix_spawn() may lead to frozen children
=======================================================
* **ID**: 3137
* **Status:** New
* **Intended Function:** A Process is started in "paused" mode. During "pause" attributes are set and only then a SIGCOND is sent and the process is actually started.
* **Error Description:** If an error occurs while a process is "paused", then the error is reported but the Process is still existing. Leading to an orphaned child process.
* **Affected Configurations:** Business Logic Execution Management.
* **Impact on System:** System resources are wasted, system is not recoverable without ExM restart.
* **Workaround:** No workaround. This issue needs to be analyzed, and a proper refactoring of the code needs to be done.
* **Fix planned for:** PI-3-2023.

.. _`known_restrictions`:

********************
Known restrictions
********************

Schedule policy SCHED_OTHER incompatible with priority 0 in QNX targets
=======================================================================
* **ID**: :ref:`EXT_EM_RULE_00009<EXT_EM_RULE_00009>`
* **Status:** Approved
* **Detailed Description:** The QNX implementation treats the SCHED_OTHER policy with SCHED_RR and therefore the priority cannot be 0.
* **Problem Context:** If the configuration in ARXML has SCHED_OTHER with 0 priority and the target is QNX, the process will never start and the state transition will fail.
* **Impact:** The state transitions where the process is mapped will never succeed
* **Possible Workarounds:** The ARXML configuration has to be properly done.
* **Fix planned for:** #1463 PI-4-2023. Note: The xAAP tooling will also add in the future a warning message.

Maximum number of processes handled by Execution Management is 40
=======================================================================
* **ID**: 45591
* **Status:** Active
* **Detailed Description:** The expected maximum amount of supported processes by Execution Management is 80.
* **Problem Context:** After the first performance tests were run, instability issues when spawning more than 40 processes are seen.
* **Impact:** Trying to spawn more than 40 process makes, that the last processes are not (properly) started. Going above this limit causes a number of errors to be generated: RegisterFdToBeClosed() - failed to add close action.
* **Possible Workarounds:** Configure as for now a maximum of 40 Modelled Processes in the ARXML configuration.
* **Fix planned for:** PI-3-2023


*********************************
Deviations from AUTOSAR Standard
*********************************

Configuration of Execution dependencies between Processes
==========================================================
* **ID**: 26636
* **Status:** Approved
* **Intended Function:** Execution dependencies for processes (running and terminating) are defined by the AUTOSAR model, and are done at FunctionGroupState level.
* **Error Description:** The EXM considers execution dependencies only if they are modelled via AdminData. Moreover this dependencies are at Process level and not at FunctionGroupState level.
* **Affected Configurations:** Execution dependencies are fixed between processes, so that the dependency is valid for all FunctionGroupStates, where those dependent processes are mapped.
* **Impact on System:** Less configuration flexibility as depicted in AUTOSAR 21-11 can be offered by the current execution management configuration.
* **Workaround:** Continue using the AdminData approach until migration to 21-11 for Execution dependencies is done.
* **Fix planned for:** PI-1-2024.

+------------------+--------------------------------------------+-------------------------------------------------------+
|                  | current implementation                     | AUTOSAR 21-11                                         |
+==================+============================================+=======================================================+
| ARXML elements   | Admin-Data                                 | specific elements defined in TPS Manifest 21-11       |
+------------------+--------------------------------------------+-------------------------------------------------------+
| Dependency level | Process level:                             | FunctionGroupState level:                             |
+------------------+--------------------------------------------+-------------------------------------------------------+
|                  | this means, that dependencies between      | this means, that the execution dependencies           |
+------------------+--------------------------------------------+-------------------------------------------------------+
|                  | processes are valid independently          | between processes can vary among FunctionGroupStates. |
+------------------+--------------------------------------------+-------------------------------------------------------+
|                  | of the FunctionGroupState, and therefore   | Process_A my be dependent on Process_B in FGState 1,  |
+------------------+--------------------------------------------+-------------------------------------------------------+
|                  | each FunctionGroupState needing at least   | but Process_A may have no execution dependencies in   |
+------------------+--------------------------------------------+-------------------------------------------------------+
|                  | one process, has to also map the dependent | FGState 2.                                            |
+------------------+--------------------------------------------+-------------------------------------------------------+
|                  | processes as well.                         |                                                       |
+------------------+--------------------------------------------+-------------------------------------------------------+


**************************
Incomplete Functionalities
**************************

Not tested extended requirements and their functionalities
=============================================================
* **ID**: 46322
* **Status:** New
* **Detailed Description:** The following features are implemented but not tested: "ThreadClient", "QNX Security Policy", "UID and GUID", "Scheduling from EXM daemon", "reloading of configuration".
* **Problem Context:** Functionality not tested neither with binary tests nor qualification tests. Documentation about how to use or configure them also not yet finalized.
* **Impact:** Unwanted behaviour from the execution management could occur if the features are wrongly used or wrongly configured.
* **Possible Workarounds:** Not use the above features until the requirements are verified and the documentation updated.
* **Fix planned for:** PI-3-2023

SWS_EM_EXT_184466 and SWS_EM_EXT_184467: not tested behaviour for passing schedule policy and priority from exm daemon to child process
========================================================================================================================================
* **ID**: 28895
* **Status:** Approved
* **Detailed Description:** If not defined Startup configuration for schedule policy and priority to a process in ARXML, those values should be set by exm daemon.
* **Problem Context:** This behaviour is not yet tested.
* **Impact:** In case that the ExecutionManifest does not define values for the schedule policy and priority, it is not guaranteed that the exm-daemon will inherit their own configuration.
* **Possible Workarounds:** Always specify the desired schedule policy and priority to each process.
* **Fix planned for:** PI-3-2023

Shutdown order during transitions in MachineFG not treated as normal FunctionGroup
========================================================================================
* **ID**: 38963
* **Status:** New
* **Detailed Description:** EXM damon shall follow the configured execution dependencies during starting and terminating processes.
* **Problem Context:** The execution dependencies are working properly (verified also via QTs), but for the states MachineFG::Shutdown, it seems like they are not taken into consideration.
* **Impact:** The adaptive platform daemons are terminated all at once, making that some daemons get stuck, if dependent daemons are shutdown before.
* **Possible Workarounds:** For does daemons, which should wait until other daemons are terminated, adding sleep times could help. Real solution will be provided when solving this PWI.
* **Fix planned for:** PI-3-2023

Default Exit and Enter Timeout handling wrong
==============================================
* **ID**: 44073
* **Status:** New
* **Detailed Description:** If the enter and exit timeout values are not set in the ARXML configuration, the EXM daemon should assign default hard coded values. Otherwise the exm daemon would undefined wait that a process reports kRunning or terminates.
* **Problem Context:** If no enter and exit timeout values are set, the default value is not working and the timeout elapses immediately.
* **Impact:** The FunctionGroup state transition will failed, since there is no time to the process to report kRunning or to terminate.
* **Possible Workarounds:** It has to be ensured, that the ARXML configuration contains enter and exit timeout values for each Process. See :ref:`EXT_EM_RULE_00007<EXT_EM_RULE_00007>` and :ref:`EXT_EM_RULE_00008<EXT_EM_RULE_00008>`
* **Fix planned for:** PI-3-2023

SWS_EM_01060 SWS_EM_02251 : State transition to "Undefined Function Group State" does not cause all running processes to stop
==============================================================================================================================
* **ID**: 42678
* **Status:** Active
* **Detailed Description:** A transition from an Undefined Function Group State to any functionGroupState from the same FunctionGroup should follow the same SWSs.
* **Problem Context:** If in an Undefined Function Group State there are running processes, during the next FunctionGroupState transition those running processes, will not be stopped, even if they are not needed.
* **Impact:** Additional non-wanted running processes will continue running in the wrong FunctionGroupState. This can affect the logic and stability of the requested FunctionGroupState
* **Possible Workarounds:** No workaround. The problem has to fixed.
* **Fix planned for:** PI-2-2023

SWS_EM_02297 : StateClient is blocked instead of returning kCommunicationError
==============================================================================
* **ID**: 41390
* **Status:** Active
* **Detailed Description:** The usage of SetState and GetExecutionError from a non STM process shall return kCommunicationError
* **Problem Context:** The GetExecutionError returns other error. The SetState call seems to block the process calling this function
* **Impact:** EXM is not properly rejecting usage of the StateClient API in a clean way and may block other processes instead.
* **Possible Workarounds:** No workaround. The problem has to fixed.
* **Fix planned for:** PI-2-2023

SWS_EM_02314 : The terminated dependency for self-terminated processes not working
===================================================================================
* **ID**: 38835
* **Status:** Active
* **Detailed Description:** Whenever a state transition starts but detects that a process has a terminated dependency to a self-terminated process, the transition fails.
* **Problem Context:** Startup dependencies to self-terminated processes are rejected by the XAAP EXM, but should be possible based on AUTOSAR 21-11.
* **Impact:** Configuration based on AUTOSAR specifications using terminated dependencies to self-terminated processes is not supported by EXM and will block the state transition.
* **Possible Workarounds:** No workaround unless trying to avoid terminated dependencies to self-terminated processes. Correct implementation has to be done.
* **Fix planned for:** PI-2-2023

SWS_EM_02254: ExM does not start correctly when process has more than one function groups assigned
==================================================================================================
* **ID**: 37409
* **Status:** Active
* **Detailed Description:** If a process is mapped to more than 1 FunctionGroup, the EXM daemon stops the Startup.
* **Problem Context:** According to AUTOSAR the only impacted FunctionGroup should be the one where the "duplicated" Process is intended to be started, but the rest of the processes shall run without problems in theis FunctionGroups.
* **Impact:** If miss-configuration is done, the EXM will not start the adaptive platform.
* **Possible Workarounds:** No workaround. Implementation has to be done.
* **Fix planned for:** PI-2-2023

SWS_EM_02323: FunctionGroup::Create constructor returns error values kMetaModelError and kGeneralError
======================================================================================================
* **ID**: 36372
* **Status:** Active
* **Detailed Description:** If an error occurs during the creation of a FunctionGroup, if errors occur, EXM will not report them to STM.
* **Problem Context:** The implementation of the SWS_EM_02323 has to be done for error handling. As for now, the object is created and STM can use it (only if no errors occur).
* **Impact:** In case an error occurs, STM will still get an object, which will lead to errors when trying to request state transitions towards EXM.
* **Possible Workarounds:** No workaround. Implementation has to be done.
* **Fix planned for:** PI-2-2023

SWS_EM_02326: FunctionGroupState::Create constructor returns error values kMetaModelError and kGeneralError
===========================================================================================================
* **ID**: 36372
* **Status:** Active
* **Detailed Description:** If an error occurs during the creation of a FunctionGroupState, if errors occur, EXM will not report them to STM.
* **Problem Context:** The implementation of the SWS_EM_02326 has to be done for error handling. As for now, the object is created and STM can use it (only if no errors occur).
* **Impact:** In case an error occurs, STM will still get an object, which will lead to errors when trying to request state transitions towards EXM.
* **Possible Workarounds:** No workaround. Implementation has to be done.
* **Fix planned for:** PI-2-2023

SWS_EM_01309: API StateClient usage of callback after a successful state transition
====================================================================================
* **ID**: 23681
* **Status:** In progress
* **Detailed Description:** If an error occurs during an already working Function Group State. The Execution Management shall report that error to the State Management via the StateClient API.
* **Problem Context:** The implementation of the SWS_EM_01309 requires a refactoring of the current StateClient implementation in the Execution Management code.
* **Impact:** In case that a Process encounters a problem after successful running, the Execution Management cannot yet inform State Management about that problem. So that State Management cannot perform any counteraction.
* **Possible Workarounds:** A new refactoring of the API implementation needs to be done at software architecture level, followed by the real implementation.
* **Fix planned for:** PI-2-2023

SWS_EM_01030: Restriction of process creation right for processes
=================================================================
* **ID**: 19056
* **Status:** Approved
* **Detailed Description:** Only Execution Management daemon shall be able to create child processes.
* **Problem Context:** The implementation for Linux does not restrict the creation of child processes. The implementation in QNX restricts the creation of child processes only if the security policy contains such additional configuration.
* **Impact:** On Linux targets, any process can create more child processes. On QNX, if no additional configuration, also processes can create child processes.
* **Possible Workarounds:** The restriction has to be implementation directly on the Execution Management code and not as optional configuration.
* **Fix planned for:** PI-5-2023

SWS_EM_02102: Memory control
============================
* **ID**: 28900
* **Status:** Ready
* **Detailed Description:** Execution Management shall use ResourceGroup.memUsage to configure the maximum amount of RAM available for all processes in the ResourceGroup before loading any process from the ResourceGroup.
* **Problem Context:** The implementation assigns the defined amount of RAM in the Resource Group to each process mapped to the Resource Group.
* **Impact:** If defining ResourceGroups, then more RAM is assigned to the process as it should be.
* **Possible Workarounds:** Implementation has to be fixed. Verification of current implementation done via :need:`SWS_EM_EXT_181290`.
* **Fix planned for:** PI-5-2023

SWS_EM_02103: CPU usage control
===============================
* **ID**: 28900
* **Status:** Ready
* **Detailed Description:** Execution Management shall use ResourceGroup.cpuUsage to configure the maximum amount of CPU time available for all processes in each ResourceGroup before loading any process from the ResourceGroup.
* **Problem Context:** The implementation assigns the defined CPU time in the Resource Group to each process mapped to the Resource Group.
* **Impact:** If defining ResourceGroups, then more CPU time is assigned to the process as it should be.
* **Possible Workarounds:** Implementation has to be fixed. Verification of current implementation done via :need:`SWS_EM_EXT_181290`.
* **Fix planned for:** PI-5-2023

SWS_EM_02104: CoreAffinity ShallNotRunOn value
==============================================
* **ID**: 20435
* **Status:** Ready
* **Detailed Description:** Execution Management shall configure the Core-Affinity of the process initial thread (restricting it to a sub-set of cores in the system) based on the configuration ProcessToMachineMapping.shallRunOn and ProcessToMachineMapping.shallNotRunOn.
* **Problem Context:** The implementation does not cover the ShallNotRunOn configuration.
* **Impact:** If ShallNotRunOn configuration is used at ARXML, the Execution Management will ignore that value, since the implementation is not yet done. Only the shallRunOn is supported.
* **Possible Workarounds:** Implementation has to be expanded.
* **Fix planned for:** PI-1-2024


*********************
Permanent Limitations
*********************

Permanent Limitations are constraints from architecture, operating systems,
deviations from Adaptive AUTOSAR standard and functionalities
that are not planned for implementation.

.. note:: based on the current analyze of the code and done workshops with the previous Execution Management developers, not known Permanent limitations so far.


*******************************************************************
Not implemented Functionalities based on AUTOSAR SWS specifications
*******************************************************************

Deterministic Execution
=======================

.. note::
      - No SWS implemented so far. This chapter is as for now rejected, since this chapter is planned to be removed from the EXM specifications.
      - Related chapters: Chapter 7.6 and Chapter 8

Chapter 7.8 Fault Tolerance
===========================

.. note::
     - Chapter introduced in R20-11. No SWS implemented so far:
        - [SWS_EM_02032]{DRAFT} On entry to the Unrecoverable State
        - [SWS_EM_02033]{DRAFT} After execution of the pre-cleanup action
        - [SWS_EM_02034]{DRAFT} After all processes managed by Execution Management terminated
     - The implementation of these SWS is already considered for future releases (new target R21-11).

Chapter 7.9 Security
====================

.. note:: No SWS implemented so far. There is no plan to start with this section before reaching ASIL B certification.

Other non yet implemented SWSs
==============================

.. note::
      - Please see detailed information in:
         - `AUTOSAR SWS 21-11 <requirements/AUTOSAR_SWS_ExecutionManagement_21_11/AUTOSAR_SWS_ExecutionManagement_21_11.html>`_
         - `SWS matrix implementation <reports/sws_target_matrix.html>`_

****************************************
General known limitations and challenges
****************************************

Due to incomplete verification of related functionalities, following limitations apply:

      - Dynamic updates might not work properly and will require a restart of the Exm to be working in the worst case.
      - The absence on interaction with the UCM can prevent any updates via the UCM mechanism altogether in the worst case.
      - The security risks imply this release is not meant for use out of a closed testing environment.
      - Malfunction of Processes not managed or mismanaged by the Exm, the PHM shall take over and manage the Processes’ malfunction.
      - The logging function could not work in Processes or report the wrong state of information level.
      - The limited resource management could lead to Processes with bad memory management or thread priority to use up all resources of the machine and hamper the performance or even crash the machine.
      - The Exm is to be used in the context of the xAAP platform only – any other usage with 3rd party Adaptive AUTOSAR components is not guaranteed to work.
      - The potential wrong error management can lead to unreported/untreated errors caused by Processes. This can lead to unexpected platform behaviour in the worst case.
      - The ExmConfig.cpp file is still required but obsolete in the use and shall therefore not be used to configure anything other than what it currently does - setting up the scheduler policy and priority for the EXM itself.
      - Functionalities and APIs that are partially implemented, or dependencies that are not yet fulfilled that limit the usage of a feature.

- Execution Management Documentation has several incomplete important chapters. A rework will be planned for coming releases.
- Integration of test-framework running component tests on Linux ongoing.
- Most of the Software Architecture diagrams for Software Components are missing. The creation of them is ongoing.
