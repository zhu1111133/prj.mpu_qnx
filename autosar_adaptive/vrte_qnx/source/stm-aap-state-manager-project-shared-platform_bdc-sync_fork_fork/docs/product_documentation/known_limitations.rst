*****************
Known Limitations
*****************

(Delivery r24-08 - StateManangement with AUTOSAR 23-11 StateMachine approach)

**This section provides information on known limitations describing non intuitive behavior transparent to the Users of STM.**

- limitation removed because its fixed with ID 69279 . *ResetMachine during an update session not implemented in the StateMachine approach*
- limitation removed because its fixed with ID 74029 . *DiagnosticMonitor interface is temporarily disabled*

**Known Defects**

*MachineFG::Startup is treated as a special transition*

- ID: 67241 [STM] Treat MachineFG::Startup as normal FunctionGroupState transition
- Status: new
- Intended Function: MachineFG::Startup is treated as a normal FunctionGroupState transition except for the Startup phase of the Adaptive Machine 
- Error Description: STM treats MachineFG::Startup as a special transition, but this only applies for STM startup/ Controller InitialMode and not in other Controller state transition
- Affected Versions: 12.0.0
- Impact on System: While Controller is in a State Machine State with MachineFG in state other than Startup, a RecoveryAction configured to transition to a Controller StateMachineState with MachineFG::Startup may not work due to special handling of MachineFG::Startup.
- Workarounds: Configure MachineFG::Startup only in the state configured for Controller/InitialMode
- Fix planned for: VRTE-Adaptive\2024\PI_2024-V


*rb-stm blocks shutdown procedure by ignoring received sigterm*

- ID:  67597 [STM] rb-stm blocks shutdown procedure by ignoring received sigterm
- Status: Active
- Intended Function: The STM daemon shall gracefully terminate itself, if the shutdon or restart phase is ongoing or the EXM daemon sent the SIGTERM to the STM daemon
- Error Description: STM is ignoring the SIGTERM
- Affected Versions: 12.0.0
- Impact on System: The STM daemon will not gracefully terminate, but after the shutdown timeout from the EXM daemon elapses, the STM daemon will be killed. So no real functional impact.
- Workaround: No workaround needed. After the shutdown timeout elapses, the exm daemon will kill the stm-daemon nonetheless.
- Fix planned for: VRTE-Adaptive\2024\PI_2024-IV


*TriggerOut_StateMachine service notifies listeners with StateMachineState prior to the transition*

- ID:  73179 [STM] After performing a recovery action SMM does not update the StateMachineState towards the TriggerOut_StateMachine service
- Status: New
- Intended Function: After StateMachine transitions to recovery state, StateMachine transitions successfully and TriggerOut_StateMachine should notify listeners with new StateMachineState
- Error Description: TriggerOut_StateMachine service prints the StateMachineState prior to the transition
- Affected Versions: 12.0.0
- Impact on System: Listeners of TriggerOut_StateMachine will receive a wrong notification regarding current StateMachineState
- Workaround: No workaround available
- Fix planned for: VRTE-Adaptive\2024\PI_2024-IV


*Offering of StateMachine services happens after ActionList is processed*

- ID:  75245 [STM] Offering of StateMachine services happens after ActionList is processed
- Status: New
- Intended Function:  Interfaces shall be offered before the ActionItemList of a Controller is being processed, and so the subscription from the SmControlApplication can be done after it is spawned.
- Error Description: SMM is enabling the interfaces only after the whole ActionItemList of the Controller has been processed. This can prevent requesting Controller states in a failed Startup scenario.
- Affected Versions: 13.0.0
- Impact on System: During a Startup failure scenario, Controller cannot request states since point of offering services is not reached
- Workaround: No workaround available
- Fix planned for: VRTE-Adaptive\2024\PI_2024-IV

**Incomplete Functionality**

*Linker flag -Map existing in repository*

- ID 64854 [STM] Remove unallowed -Map linker flags
- Status: known
- Detailed Description: STM contains -Map linker flag in repository
- Problem Context: If project requires only one set of linker option for whole project without -Map, STM would need to be recompiled after removing -Map flag
- Impact: Mapfile will not be generated which can be used for debugging crash scenarios
- Fix planned for: Release 25-01 on STM side


*Deprecated configuration still expected as Mandatory*

- ID 68902 [STM] Remove deprecated configuration still expected as mandatory
- Status: known
- Detailed Description: The following attributes are deprecated and no longer used, but is still mandatory to be configured by user.

  - afterRunTimer
  - fgmResponseTimeoutDuration
  - prepareshutdownToShutdownTimeoutDuration 
  - ecuresetResponseTimeoutDuration
  - startupTimeout 
  
- Problem Context: If the mentioned deprecated attributes are not configured by user, log errors will be visible.
- Impact: Impact is only on visibility of unnecessary error logs. No impact on functionality, since attributes are not used in source code.
- Possible Workarounds: Configure the attributes mentioned
- Fix planned for: Release 24-11 on STM side


*ActionList handling is done sequentially*

- ID 69368 [STM] Make SMM ActionList handling fully parallel - Preparation of solution
- Status: known
- Detailed Description: Under certain situations, like usage of SYNC, current implementation of STM sequentially handles ActionItems in ActionLists for StateMachines.
- Problem Context: If multiple ActionLists are in the queue waiting to be processed, incoming recovery actions would be executed in a later time, after all queued ActionLists are done.
- Impact: Recovery Actions will not be processed until all ActionLists in queue are done.
- Possible Workarounds: No workaround possible on platform side
- Fix planned for: Release 24-10 on STM side

*Machine and GenericModuleInstantiation ShortNames are hard-coded*

- ID 62156 [STM] Remove hard-coded ShortNames from ARXML elements
- Status: known
- Detailed Description: current implementation of STM expects the ShortName "FlexibleSafety" and "StmModuleInstantiation_PrpClass1" for the Machine and GenericModuleInstantiation elements. (TPS_MANI_03096) 
- Problem Context: If the user gives different ShortNames in the ARXML configuration, the STM hard-coded source code will be incompatible.
- Impact: STM daemon will not work properly, since configurations like StateMachines and PHMContribution may not be found (parsed)
- Possible Workarounds: use in any xAAP project the ShortNames "FlexibleSafety" and "StmModuleInstantiation_PrpClass1" for Machine and GenericModuleInstantiation respectively.
- Fix planned for: Release-25-01 on STM side

*Diagnostic interaction with StateManagement is temporally disabled*

- ID 51133 [STM][PIN] Update documentation based on AUTOSAR 23-11 - Diag reset interaction + concept
- Status: known
- Detailed Description: current implementation of STM does not support diagnostic reset interaction with DiagnosticManagement.  (SWS_SM_00101)
- Problem Context: Neither in xAAP nor in AUTOSAR 23-11 exist a concept how to integrate the Diagnostic support with the StateMachine approach.
- Impact: users of STM cannot expect any interaction with Diagnostic Management.
- Possible Workarounds: no workaround possible.
- Fix planned for: Release-25-01 on STM side by defining a new concept and implementing it.


*EcuResetRequest RapidShutdown will not be called from Diag side*

- ID 18275 [STM][DiagInteraction] Enabling/Disabling of Rapid Shutdown
- Status: known
- Detailed Description: STM will support again the EcuResetRequest RapidShutdown functionality - but this functionality is not supported from Diag side yet. (SWS_SM_00106)
- Problem Context: missing implementation on Diag side
- Impact: users of STM cannot expect RapidShutdown functionality to be called by Diag ECUResetRequest Interface.
- Possible Workarounds: no workaround possible
- Fix planned for: end of 2025 on Diag side

**Permanent Limitations**

*ComponentManager support deactivated*

- Status: known
- Detailed Description: due to ASIL certification it was decided to deactivate the whole ComponentManager functionality in STM
- Problem Context: ComponentManagement is an VRTE specific extension and not part of ARA. With this deactivation STM still fully supports AR21-11
- Impact: no serious impact expected because it is assumed that up to now customer projects did not use CM functionality
- Possible Workarounds: no workaround necessary
- Fix planned for: no


*only one instance of EcuResetRequest Interface for one SoftwareCluster can be instantiated at the moment*

- ID 18986 [STM][DiagInteraction] Provide EcuResetRequest functionality
- Status: known
- Detailed Description: current implementation of STM supports only one EcuResetRequest Interface instance.
- Problem Context: as per agreement with Diag-Team current EcuResetRequest Interface implementation considers only one instance.
- Impact: no serious impact expected because only one Software Cluster is defined in current system. SoftwareCluster information is exchanged via ECURequestReset Meta Information.
- Possible Workarounds: no workaround necessary
- Fix planned for: no


*Communication groups not supported*

- ID 1611 [STM][ApplicationInteraction] Implement usage of Communication Groups supporting PowerModes and DiagReset
- Status: known
- Detailed Description: current implementation of STM does not support Communication Groups and as a consequence applications cannot be informed about an ongoing DiagReset
- Impact: with current implementation a DiagnosticReset cannot consider application level. Only on Function Group level.
- Possible Workarounds: no workaround possible as long as it is not known in STM which application belongs to which SWCL/FG.
- Fix planned for: waiting for definition of Com-groups in ARA


Configuration
--------------

- InitialMode_name + InitialMode_value for function groups are not configured, therefore hardcoded to "Startup" for MachineFG and "Off" for all other FG's

Timing and Performance considerations
-------------------------------------

- As the result of ExM setState API is awaited synchronously, it is not possible to change the state of a FunctionGroup during another change to the same FunctionGroup is ongoing
- The synchronous wait will lead in worst case to the fact that the state of a FunctionGroup can never changed during a power-cycle
- The supervision-cycle time has to be increased when the number of sub-components is increased

Physical Size considerations
----------------------------
- The number of elements in the event queue of the SupervisionHandler is hardcoded (40; see main.cpp, stm::sh::CSupervisionHandlerProject). When the number of sub-components in StateManagement is increased, the event queue length has to be increased as well
- The number of elements in the event queue of the sub-components is hardcoded(30; see eventloop.hpp, f_maxQueueElements = 30U). When the number of managed FunctionGroups and/or StateMachines is increased, the number of elements in the event queue has to be increased as well


Interface considerations
------------------------

- Number of observable FunctionGroups via DiagnosticMonitor has to be less or equal number of configured instances of DiagnosticMonitor
