*******************************
Delivery Notes State Management
*******************************

====================================================
Release 24-08 (based on AR21-11, extended for 23-11)
====================================================
--------------
Summary of changes from user perspective
--------------
- Implementation of UpdateRequest::ResetMachine with implicit IPC

--------------
New feature(s)
--------------
- Implementation of UpdateRequest::ResetMachine with implicit IPC

----------------
End User Impact
----------------
- New feature UpdateRequest::ResetMachine

----------------
Defect fix
----------------
- ID 69877 Fix handling UCM plugins as DIA plugins

--------------------
Documentation Status
--------------------
- Documented ResetMachine `SMM during an Update Session <https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/state_machine_update_session.html>`

----------------
Minor
----------------
- Agent StateMachine startup independent to startup of Controller StateMachine
- Heap allocations fixed or justified


====================================================
Release 24-06 (based on AR21-11, extended for 23-11)
====================================================
--------------
Summary of changes from user perspective
--------------
- Migration of RecoveryAction, StateMachineService, TriggerOut_StateMachine, and UpdateAllowedService interfaces to Explicit IPC
- Removed unused elements in the SDG schema

--------------
New feature(s)
--------------
- Migration to Explicit IPC for Application interfaces and RecoveryAction interface
- Replacement of flatc tool to xAAP central vrte-fs solution 

----------------
End User Impact
----------------
- Configuration of Explicit IPC for each application interface

----------------
Defect fix
----------------
- ID 66739 [STM] FG setState in SMM concept should be able to do a parallel call
- ID 67666 [STM] Wrong FunctionGroup in ExecutionErrorEvent does not report error to PHM
- ID 67443 [STM] Fix Software Components issues
- ID 67442 [STM] Fix Public Interfaces traceability and testing errors
- ID 67331 [STM] Fix testing issues
- ID 67246 [STM] Resolve Incomplete Software Binary(s) errors 
- ID 67136 [STM] Release Docu findings

--------------------
Documentation Status
--------------------
- Documented Explicit IPC configuration from `Adaptive Studio Tool <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-studio/temp_in/ud-edtr-ipc.html>`

----------------
Minor
----------------
- Classified SCA violations


=====================================================
Release 24-04 (based on AR21-11, extended for 23-11)
=====================================================
--------------
Summary of changes from user perspective
--------------

- Introduced new State Machine approach from AUTOSAR 23-11 

--------------
New feature(s)
--------------

- State Machine concept
- TriggerOut SMS notification interface added
- legacy TriggerInOut interfaces removed
- special handling of a recovery action during update session added
- ActionList Timeout handling introduced

----------------
End User Impact
----------------

- Hard-coding of Function Group plugins no longer needed
- Configurable Function Groups via State Machine concept

---------------------
Documentation Status
---------------------

- Documented State Machine concept (all new features under sub-chapters) (:ref:`State Machine concept<state_machine_general_concept>`)

-------------
Minor changes
-------------

- SCA violations fixed 
- heap allocations removed or replaced with safe memory allocations
- SMM documentation updated acc. to latest implementation


================================
Release 24-01 (based on AR21-11)
================================
--------------
New feature(s)
--------------

**FMEA findings - fixed**

- special temporary solution for StateClient::SetState interface result implemented -> kFailed is handled as kAlreadyInState
- improved logging for NetworkState Interface
- improved BT result analysis -> unexpected Errors are detected and raise alarms


--------------
Defect fix(es)
--------------
- potential bug with NetworkState-IF plugin fixed

-------------
Minor changes
-------------

- container based dynamic heap allocations replaced by safe memory allocator 
- safe memory allocator pool size is now configurable

================================
Release 23-10 (based on AR21-11)
================================
--------------
New feature(s)
--------------

**FMEA findings - fixed**

- RapidShutdown flag cleared after Reset
- SIGNAL handler adopted to react on SIGTERM only from ExM
- create multiple event queue threads for parallel FG handling 
- UpdateRequestIF interface timeout is now configurable

--------------
Defect fix(es)
--------------
- [STM] cannot load two SWCL from configuration - fixed

-------------
Minor changes
-------------

- migration to latest Pytatoo 3.2.
- Afterrun can be aborted now

================================
Release 23-08 (based on AR21-11)
================================
--------------
New feature(s)
--------------

**FMEA findings - fixed**

- asynchrounous RecoveryAction Result notification introduced
- unblock recovery action FG state change request during update
- Componentmanager completely deactivated from STM due to ASIL reasons - no Statemanagement support on Component level 
- imrpoved NetworkManager error logs
- enabled handling of multiple NetworkHandles in parallel

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- NetworkState interface definition moved to NM repository
- test setup cleaned up
- UT mocks improved and UT coverage increased
- Simplified STM log level configuration


================================
Release 23-06 (based on AR21-11)
================================
--------------
New feature(s)
--------------

**FMEA findings - fixed**

- FGM is now able to process multiple FG's state change requests in parallel (one eventloops per function group)
- RecoveryAction result is now considered at STM response to PHM 
- STM-daemon does not reach "kRunning" when configuration is not read completely
- FunctionGroup state change request caused by NetworkManagement or external Triggers are rejected when the MachineFG is in unrecoverable state
- Update procedure will not be interrupted by NM caused FG state changes anymore
- PrepareUpdate session will be rejected when PlatformFG is in the "Update list"
- Update session is prevented when Persistency can not be initialized
- Alive Supervision adaptation regarding expectedAliveIndications per ReferenceCycle

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- alternative logging/tracing into files in parallel to DLT to overcome DLT instabilities
- changed ara::com interface threading attribute from "concurrenting" to "single thread" in order to reduce number of created threads by STM
- Make file improvements

================================
Release 23-04 (based on AR21-11)
================================
--------------
New feature(s)
--------------

- STM Alive Supervision checkpoint reporting including supervision of STM subcomponents
- stm-project-if package is now created from an extra repository "stm-project-shared-platform-if"

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- some SCA warnings fixed, but still many warnings left
- OSM plugin refactored 
- transfer hardcoded timeout values into configuration


================================
Release 23-01 (based on AR21-11)
================================
--------------
New feature(s)
--------------

- Error-reactions based on ExM ErrorResult when changing Function Group state (error reactions at any point in time is not possible due to missing parts in ExM)
- PHM RecoveryActionHandling finalized
- Interaction with Network Management -> NetworkState Interface + changing FG states with respect to Networkstates and vice versa

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- introduction of a new pytatoo test base class
- first implementation of specific test configuration (timeout value)
- component tests for configuration subcomponent, StartupManager and ComponentManager added
- several QT's updated
- support for dynamic consideration of FG's in Diagnostic Monitor added
  
================================
Release 22-11 (based on AR21-11)
================================
--------------
New feature(s)
--------------

- Business Implementation of ECUResetRequest functionality

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- Semantic Versioning introduced
- improvement of testframework usability for qualification Tests
- component tests for FGM and persistency added
- AR20-11 specific code removed

================================
Release 22-08 (based on AR21-11)
================================
--------------
New feature(s)
--------------

- Business Implementation of PHM Recovery Handling
- Migration to new testframework

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- Refactoring of FGM- CM- and OSM plugins
- Consistency of used thread model (std:thread vs. exm:thread) established
- Adaptation to COM:PIPC framework
- Concept elaboration for STM Alive Supervision

