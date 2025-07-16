#################
Known Limitations
#################

*********************
Permanent limitations
*********************

	There are no permanent limitations in the ExM code in terms of the Process Work Instructions.

----------------------------------
Data structure (bit fields / size)
----------------------------------

	At a first code scan these have not been identified.

-------------------------
Value range of ADMIN DATA
-------------------------

	Only value that can be considered as limit via admin data is MAX_POLLING_TIME_second.

   .. code:: xml

	<SHORT-NAME>exm</SHORT-NAME>
	<ADMIN-DATA>
	<SDGS>
	  <SDG GID="VRTE">
		<SD GID="path">/opt/vrte/exm-aap-execution-manager/bin/rb-exmd</SD>
	  </SDG>
	  <SDG GID="xAAP">
		<SD GID="MAX_POLLING_TIME_second">0.5</SD>
	  </SDG>
	</SDGS>
	</ADMIN-DATA>




*************
Known Defects
*************

[EXM][External assessment] Internal representation of local "execManager" escapes, but is destroyed when it exits scope
=======================================================================================================================
* **ID**: 74315
* **Status:** New
* **Intended Function:** "execManager" is a unique_ptr in the main() call, but after is constructed, using exm::log::ILog::SetLogger() we are storing inside the static variable "attributes" a reference of the "mfeObject" which is a class member of "execManager". 
* **Error Description:** Because "execManager" is in the scope of the main function and moreover we are destroying this object before  deinitializing the DaemonMemoryPool, the reference of the "mfeObject" inside the static variable "attributes" will become invalid because "execManager" is destroyed before static variable "attributes".
* **Affected Versions:** R24-01-R24-06
* **Impact on System:** Calling exm::log::Log() after the member mfeObject of execManager is destroyed results in a segmentation fault.
* **Workaround:** PR: Pull request 48663: WI 73785 Reduce risk of accessing the mfeObject after execManager is destroyed - Repos (azure.com) clears the stored references stored inside the static variable "attributes" before destroying the execManager and is adding two new checks in the functions of the Log class in order to prevent segfaults, but it doesn't solve the WRAPPER_ESCAPE rule violations.
* **Fix planned for:** PI-4-2024.

PRP Class1 qemu-qnx image with only one cpu core doesn't run
============================================================
* **ID**: 73707
* **Status:** Active
* **Intended Function:** The qemu-qnx image with only one CPU core configured should run as usual.
* **Error Description:** When starting qemu with only one emulated CPU core, a crash occurs.
This bug occurs with the PRP Class1 qemu-qnx image, but does not occur with the Linux qemu image.
There is no crash if more than 1 CPU core is configured.
* **Affected Versions:** R24-01-R24-06
* **Impact on System:** No impact on the system.
* **Workaround:** No workaround.
* **Fix planned for:** PI-4-2024.

Terminated Dependency Type is generating non functional error messages from rb-exmd
===================================================================================
* **ID**: 72979
* **Status:** New
* **Intended Function:** Using Terminated Dependency Type between processes, the following error messages do not appear: 
"[FGM::FuncGroup::HandleAppInstStatusChange() - Could not fulfill expected action]
[FGM::FuncGroup::AppInstStatusChanged() - HandleAppInstStatusChange failed]
[a critical error is reported with error type INVALID_STATE]"
* **Error Description:** Using Terminated Dependency Type between processes, the following error messages are logged 
"[FGM::FuncGroup::HandleAppInstStatusChange() - Could not fulfill expected action]
[FGM::FuncGroup::AppInstStatusChanged() - HandleAppInstStatusChange failed]
[a critical error is reported with error type INVALID_STATE]"
The problem has been found in a example project using three simple self-terminated processes: AppA, AppB and AppC. App B has TERMINATED type dependency on AppA, and AppC has TERMINATED type dependency on AppB.
* **Affected Versions:** Business Logic Execution Management.
* **Impact on System:** No impact on the system. These messages seem not to have any functional impact on the starting and ending of processes.
* **Workaround:** No workaround.
* **Fix planned for:** PI-4-2024.

Only the first heapUsage and systemMemoryUsage of resourceConsumption are calculated as valid values
====================================================================================================
* **ID**: 72893
* **Status:** Active
* **Intended Function:** ResourceConsumption is configured for each process's StateDependentStartupConfig.
HeapUsag adds up the configured value ​and sets the result as the upper limit of heap usage.
Similarly, add up the configuration values ​​set for systemMemoryUsag, and set the result as the upper limit of system memory usage.
* **Error Description:** Since heapUsag only refers to the first value set, the second and subsequent settings become invalid.
Similarly, for systemMemoryUsag, only the first value is referenced, so the second and subsequent settings are invalid.
* **Affected Versions:** Business Logic Execution Management.
* **Impact on System:** No impact on the system has been identified.
* **Workaround:** It is not possible to specify multiple Usage values ​​and add them together, but this can be avoided by adding up multiple Usage values ​​in advance and setting this value as the first config value.
* **Fix planned for:** PI-4-2024.

Some BTs pass but have SIGSEGV  errors on QNX
=============================================
* **ID**: 72872
* **Status:** New
* **Intended Function:** All BTs should run without unexpected errors.
* **Error Description:** Some BTs pass, but have processes  terminate with SIGSEGV error on QNX.
The issue is mainly observed on the PHM mock process which uses the exm-processstate-client library.
Although there is one SIGSEGV also reported for rb-exmd.
The error can be seen in the latest successful build on develop-vrte branch:
https://dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_build/results?buildId=1071674&view=results
* **Affected Versions:** Business Logic Execution Management.
* **Impact on System:** SIGSEGV error can lead to system crashes.
* **Workaround:** No workaround.
* **Fix planned for:** PI-4-2024.

EXM expects FunctionGroup as name of ModeDeclarationGroup instead of name of Mod eDeclarationGroupPrototype
===========================================================================================================
* **ID**: 71302
* **Status:** Active
* **Intended Function:** EXM references ARXML with name of ModeDeclarationGroupPrototype as FunctionGroup.
* **Error Description:** For implementations that reference functionGroup, ModeDeclarationGroupPrototype should be referenced instead of ModeDeclarationGroup.
* **Affected Versions:** Business Logic Execution Management.
* **Impact on System:** Cause malfunction when duplicate SHORTNAME of PROCESS and StartupConfig.
* **Workaround:** ModeDeclarationGroup is referenced as a FunctionGroup. Note: ModeDeclarationGroup cannot be reused and commonly defined on multiple machines.
* **Fix planned for:** PI-4-2024.

Duplicate SHORTNAME formats can cause malfunction
=================================================
* **ID**: 71762
* **Status:** New
* **Intended Function:** Do not cause malfunction when duplicate SHORTNAME of PROCESS and StartupConfig.
* **Error Description:** When set different ARPATHs but duplicate SHORTNAMEs, an error occurred in ConfigLoader and ExM could not be started.
* **Affected Versions:** Business Logic Execution Management.
* **Impact on System:** Cause malfunction when duplicate SHORTNAME of PROCESS and StartupConfig.
* **Workaround:** Avoid duplicate SHORTNAME of PROCESS and StartupConfig.
* **Fix planned for:** PI-4-2024.

Impossible function group transition to FunctionGroupState not mapped to a process
==================================================================================

* **ID**: 64385
* **Status:** New
* **Intended Function:** All of the arxml-configured FunctionGroups should be present in the FunctionGroups vector 'm_FunctionGroupsPaths' and state transitions into their respective FunctionGroupStates should be possible.
* **Error Description:** Currently, if a FunctionGroup is configured in the arxml file 'FunctionGroupsConfig.arxml' but not linked to any process, then it is not stored in the FunctionGroups vector stored in FuncGroupChecker 'm_FunctionGroupsPaths'. This is not the correct behavior as all of the arxml-configured FunctionGroups should be stored and state transitions into their respective states should work as with any other FunctionGroup that has a process mapped to it. For further information regarding how to test out the issue, check the comments in the PWI.
* **Affected Versions:** Business Logic Execution Management.
* **Impact on System:** When trying to transition into a FunctionGroupState which has no process mapped to it, the app crashes unexpectedly and graceful termination is not possible anymore.
* **Workaround:** No workaround.
* **Fix planned for:** PI-4-2024.

One test case of prd_qnx_UT is  sometimes  is causing a core dump
=================================================================

* **ID**: 62948
* **Status:** New
* **Intended Function:** The test PostSpawnConfigAndContinueGetResourceGroupDynIndex should run and pass without the test causing any core dump.
* **Error Description:** Sometimes the test PostSpawnConfigAndContinueGetResourceGroupDynIndex is causing a core dump on the pipeline.
* **Affected Versions:** Business Logic Execution Management.
* **Impact on System:** At the end of the run, the UT stage will not pass because of the core dump.
* **Workaround:** No workaround. This issue needs to be analyzed, and a proper refactoring of the code needs to be done.
* **Fix planned for:** PI-4-2024.

Create specific Log Context for each EXM artifact
=================================================

* **ID**: 58184
* **Status:** New
* **Intended Function:** Each exm library (execclient, stateclient, processstateclient) has to define its own AraLog Context (otherwise the users of that library are not able to see any logs, since they are wrongly "matched" to the exm daemon Context)
* **Error Description:** The AraLog implemenation in the EXM code creates one single Context and is used in all the exm artifacts (exm-daemon, execclient lib, stateclient lib and processstateclient lib).
* **Affected Versions:** 6.2.0
* **Impact on System:** User of the exm libraries are unable to see any log from any exm library.
* **Workaround:** No workaround. This issue needs to be analyzed, and a proper refactoring of the code needs to be done.
* **Fix planned for:** PI-4-2024.

exm-daemon is modifying its SGID list when spawning a process
=============================================================

* **ID**: 72709
* **Status:** Active
* **Intended Function:** When exm-daemon is spawning a process, it should be able to set the SGID list of that process based on the AXML configuration.
* **Error Description:**  exm-daemon modifies the SGID list of a process for a period of time to be able to spawn it.
* **Affected Versions:** 8.0.3
* **Impact on System:** While exm-daemon has the SGID list modified it means that the daemon gains access to resources that the daemon should not have access.
* **Workaround:** No workaround.
* **Fix planned for:** PI-4-2024.

If the manifest reading at reload fails, subsequent process deletion and update cannot be accepted
==================================================================================================

* **ID**: 72435
* **Status:** Active
* **Intended Function:** If the manifest reading at reload fails, subsequent process deletion and update should be accepted.
* **Error Description:**  If the manifest reading at reload fails, subsequent process deletion and update cannot be accepted.
* **Affected Versions:** 7.6.2
* **Impact on System:** Not possible to further delete or update processes if a previous reload fails.
* **Workaround:** No workaround.
* **Fix planned for:** PI-4-2024.

Regarding the kCancelled response pattern, there is a pattern where a response is mistakenly returned to a different request
============================================================================================================================

* **ID**: 72597
* **Status:** Active
* **Intended Function:** If a state transition request to another state is received from StateClient during a state transition, FuncGroupController responds to the ongoing transition request with CANCELLED and initiates a state transition to the newly requested state.
* **Error Description:**  There are two cases where a CANCELLED response is mistakenly returned to a different request.
* **Affected Versions:** 8.0.3
* **Impact on System:** In both cases, an incorrect response is returned to the request, but the state transition itself is executed as specified.
* **Workaround:** No workaround.
* **Fix planned for:** PI-4-2024.

**************************
Incomplete Functionalities
**************************

Schedule policy SCHED_OTHER incompatible with priority 0 in QNX targets
=======================================================================

* **ID**: #1463 :ref:`EXT_EM_RULE_00009<EXT_EM_RULE_00009>`
* **Status:** Analyzing
* **Detailed Description:** If an error is detected in calling ARXML when starting EXM (check by DependencyVerifier class, etc.), EXM may fail to start. Since EXM ends without DLT running and watchdog detects an error, does the error content remain in the log? A workaround is required, such as outputting a log other than dlt when EXM fails to start.
* **Problem Context:** If the configuration in ARXML has SCHED_OTHER with 0 priority and the target is QNX, the process will never start and the state transition will fail.
* **Impact:** The EXM may fail to start
* **Possible Workarounds:** The ARXML configuration has to be properly done.
* **Fix planned for:** PI-4-2024. Note: The xAAP tooling will also add in the future a warning message.

SWS_EM_CONSTR_1744 and SWS_EM_CONSTR_0001 - Configuration of Execution dependencies between Processes
=====================================================================================================

* **ID**: 26636
* **Status:** Analyzing
* **Intended Function:** Execution dependencies for processes (running and terminating) are defined by the AUTOSAR model, and are done at FunctionGroupState level.
* **Detailed Description:** The EXM considers execution dependencies only if they are modelled via AdminData. Moreover this dependencies are at Process level and not at FunctionGroupState level.
* **Affected Versions:** Execution dependencies are fixed between processes, so that the dependency is valid for all FunctionGroupStates, where those dependent processes are mapped.
* **Impact on System:** Less configuration flexibility as depicted in AUTOSAR 21-11 can be offered by the current execution management configuration.
* **Possible Workarounds:** Continue using the AdminData approach until migration to 21-11 for Execution dependencies is done.
* **Fix planned for:** PI-4-2024.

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


SWS_EM_01030: Restriction of process creation right for processes
=================================================================

* **ID**: 19056
* **Status:** Analyzing
* **Detailed Description:** Only Execution Management daemon shall be able to create child processes.
* **Problem Context:** The implementation for Linux does not restrict the creation of child processes. The implementation in QNX restricts the creation of child processes only if the security policy contains such additional configuration.
* **Impact:** On Linux targets, any process can create more child processes. On QNX, if no additional configuration, also processes can create child processes.
* **Possible Workarounds:** The restriction has to be implementation directly on the Execution Management code and not as optional configuration.
* **Fix planned for:** PI-5-2024

SWS_EM_02102: Memory control
============================

* **ID**: 28900
* **Status:** Analyzing
* **Detailed Description:** Execution Management shall use ResourceGroup.memUsage to configure the maximum amount of RAM available for all processes in the ResourceGroup before loading any process from the ResourceGroup.
* **Problem Context:** The implementation assigns the defined amount of RAM in the Resource Group to each process mapped to the Resource Group.
* **Impact:** If defining ResourceGroups, then more RAM is assigned to the process as it should be.
* **Possible Workarounds:** Implementation has to be fixed. Verification of current implementation done via :need:`SWS_EM_EXT_181290`.
* **Fix planned for:** PI-5-2024

SWS_EM_02103: CPU usage control
===============================

* **ID**: 28900
* **Status:** Analyzing
* **Detailed Description:** Execution Management shall use ResourceGroup.cpuUsage to configure the maximum amount of CPU time available for all processes in each ResourceGroup before loading any process from the ResourceGroup.
* **Problem Context:** The implementation assigns the defined CPU time in the Resource Group to each process mapped to the Resource Group.
* **Impact:** If defining ResourceGroups, then more CPU time is assigned to the process as it should be.
* **Possible Workarounds:** Implementation has to be fixed. Verification of current implementation done via :need:`SWS_EM_EXT_181290`.
* **Fix planned for:** PI-5-2024

SWS_EM_02104: CoreAffinity ShallNotRunOn value
==============================================

* **ID**: 20435
* **Status:** Analyzing
* **Detailed Description:** Execution Management shall configure the Core-Affinity of the process initial thread (restricting it to a sub-set of cores in the system) based on the configuration ProcessToMachineMapping.shallRunOn and ProcessToMachineMapping.shallNotRunOn.
* **Problem Context:** The implementation does not cover the ShallNotRunOn configuration.
* **Impact:** If ShallNotRunOn configuration is used at ARXML, the Execution Management will ignore that value, since the implementation is not yet done. Only the shallRunOn is supported.
* **Possible Workarounds:** Implementation has to be expanded.
* **Fix planned for:** PI-4-2024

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
      - The potential wrong error management can lead to unreported/untreated errors caused by Processes. This can lead to unexpected platform behavior in the worst case.
      - The ExmConfig.cpp file is still required but obsolete in the use and shall therefore not be used to configure anything other than what it currently does - setting up the scheduler policy and priority for the EXM itself.
      - Functionalities and APIs that are partially implemented, or dependencies that are not yet fulfilled that limit the usage of a feature.

- Execution Management Documentation has several incomplete important chapters. A rework will be planned for coming releases.
- Integration of test-framework running component tests on Linux ongoing.
- Most of the Software Architecture diagrams for Software Components are missing. The creation of them is ongoing.
- Currently the size of the memory pools used in EXM with ara::core::GlobalSafeMemoryPool was set to 2MB for each memory pool. In EXM there are 3 memory pools used for exm-daemon, exm-stateclient-lib and exm-processstate-client-lib.
