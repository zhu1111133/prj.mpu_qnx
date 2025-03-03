
##########################################
Specification of State Management backport
##########################################


To get rid of additional tools it is needed to follow the AUTOSAR specification R22-11, 23-11 and coming 24-11 which define StateMachine functionality of StateManagement.
Therefore here are the backported AUTOSAR SWS requirements from R22-11, R23-11 and coming 24-11

StateManagement StateMachine
============================

xAAP STM configuration
-----------------------

.. sw_req:: StateManagement configuration mandatory location
   :id: SWS_SM_EXT_CONSTR_00011
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED

   The configuration for the StateManagement shall be located in one single GenericModuleInstantiation per Machine 
   (analog to :need:`constr_10489`), where the mandatory parent SDG elements shall be xAAP/STM.

   .. code-block:: xml
   
      <ADMIN-DATA>
         <SDGS>
            <SDG GID="xAAP">
               <SDG GID="STM">
                  ...
                  STM configuration 
                  ...
               </SDG>
            </SDG>
         </SDGS>
      </ADMIN-DATA>

   .. 

   .. verify:: Verification of STM configuration in correct location
      :id: VC_SWS_SM_EXT_CONSTR_00011
      
      Check that there is only one GenericModuleInstantiation per Machine having the immediate child-elements xAAP/STM.


Controlling application for StateMachine States
--------------------------------------------------

.. sw_req:: ActionItems in initial StateMachine State
   :id: SWS_SM_CONSTR_00010
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED

   
   When there is no SMControlApplication at least one ActionListItem in the
   ActionList, referencing the Initial State of the StateMachine, shall reference
   a Function Group State different than "Off" or a Start StateMachine ActionListItem.

   .. verify:: Verification of content of Initial State
      :id: VC_SWS_SM_CONSTR_00010
      
      Check via Code inspection that each StateMachine has an Initial State configured

.. sw_req:: StateMachine service interface
   :id: SWS_SM_00600
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_PLUGINMANAGER,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   
   State Management shall provide an ara::com based service (StateMachineService) for each instance of the StateMachine configured
   
   .. verify:: Verification of StateMachineService instances
      :id: VC_SWS_SM_00600
      
      Verify that an instance of StateMachineService is offered per StateMachine instance

.. sw_req:: StateMachine service interface - Offer
   :id: SWS_SM_00618
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG,
                  SC_STM_PLUGINMANAGER,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE


   Each configured ara::com based service (StateMachineService) for a StateMachine shall be
   available (offered) at the time when processing of ActionListItem "StartStateMachine" is finished

   .. verify:: Verification of StateMachineService availability
      :id: VC_SWS_SM_00618
      
      Verify that configured StateMachineService becomes available as soon as a StateMachine is started

.. sw_req:: StateMachine service interface - StopOffer
   :id: SWS_SM_00619
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG,
                  SC_STM_PLUGINMANAGER,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   Each configured ara::com based service (StateMachineService) for a StateMachine shall
   be no longer available (offered) at the time when processing of ActionListItem "StopStateMachine" is finished.

   .. verify:: Verification of StateMachineService un-availability
      :id: VC_SWS_SM_00619
      
      Verify that configured StateMachineService becomes un-available as soon as a StateMachine is stopped
	  

StateMachine design considerations
-----------------------------------

.. sw_req:: StateMachine of type Controller start
   :id: SWS_SM_00648
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION

   When Modelled Process controlling StateMachine of type Controller starts 
   it shall start StateMachine of type Controller

   .. verify:: Verification of StateMachine of type Controller availability
      :id: VC_SWS_SM_00648
      
      Verify that StateMachine of Type Controller is available when StateManagement starts

.. sw_req:: ActionListItem "Function Group State" in ActionLists of StateMachine in the Controller	  
   :id: SWS_SM_CONSTR_00017
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   All ActionLists, referencing states of the Controller StateMachine shall contain ActionListItem "Function Group State" for MachineFG.

   .. verify:: Verification that MachineFG is used only in ActionLists of Controller
      :id: VC_SWS_SM_CONSTR_00017
      
      Check via Code inspection that only StateMAchine of type Controller controls MachineFG

.. sw_req:: Limitations of managed FunctionGroups
   :id: SWS_SM_CONSTR_00018
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   StateMachines in the role Agent shall only manage Function Groups from the same set of claimedFunctionGroups.

   .. verify:: Verification that only FunctionGroups from one SoftwareCluster are used
      :id: VC_SWS_SM_CONSTR_00018
      
      Check via Code inspection that in each ActionList referencing a StateMachine the only FunctionGroups from the same SoftwareCluster are used


StateMachine general conditions
---------------------------------

.. sw_req:: Existence of StateMachine State marked as InitialMode
   :id: SWS_SM_EXT_CONSTR_00007
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   Each configured StateMachine shall have corresponding StateMachine State marked as InitialMode, 
   at the time when the creation of the manifest is finished.
   
   .. verify:: Verification of State existence InitialMode
      :id: VC_SWS_SM_EXT_CONSTR_00007
      
      Check via ARXML inspection that each StateMachine has a State referenced by the InitialMode attribute.

.. sw_req:: Existence of StateMachine State marked as FinalMode
   :id: SWS_SM_EXT_CONSTR_00008
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED

   Each configured StateMachine of type Agent shall have corresponding StateMachine State marked as FinalMode, 
   at the time when the creation of the manifest is finished.

   .. warning::
      This constrain replaces :need:`SWS_SM_CONSTR_00024`.
   
   .. verify:: Verification of State existence FinalMode
      :id: VC_SWS_SM_EXT_CONSTR_00008
      
      Check via ARXML inspection that each StateMachine of type Agent has a State referenced by the FinalMode attribute.


.. sw_req:: ActionListItems allowed in the "Off" state of a StateMachine of type Agent
   :id: SWS_SM_CONSTR_00011
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   In the ActionList referencing the "Off" State of a StateMachine of type Agent, only the following ActionListItems shall be allowed:   

      - Function Group::Off
      - NmNetworkHandle::NoCom
      - SYNC
      - SLEEP
   
   .. verify:: Verification of FunctionGroup Off State in Final State
      :id: VC_SWS_SM_CONSTR_00011
      
      Check via Code inspection that all FunctionGroup states are set to Off in the Final State

.. sw_req:: Stop running StateMachines in the final state of a StateMachine
   :id: SWS_SM_CONSTR_00012
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint is removed in 24-11, since it does not bring any aggregated value to the consistency of the model.
   
   .. warning:: Added in AUTOSAR 22-11 and removed in AUTOSAR 24-11!

   When any StateMachine was started by Start StateMachine ActionListItem, and not stopped before, 
   the Final State shall contain ActionListItems to stop all running StateMachines

   .. verify:: Verification of Stopping StateMachines in Final State
      :id: VC_SWS_SM_CONSTR_00012
      
      Check via Code inspection that all StateMachines are stopped in the Final State

.. sw_req:: Existence of StateMachine Off state
   :id: SWS_SM_CONSTR_00024
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :reject_reason: This constraint is not valid for the xAAP STM solution. Instead :need:`SWS_SM_EXT_CONSTR_00008` applies.
   
   Each configured StateMachine of type Agent shall have corresponding "Off" StateMachine State configured, at the time when the creation of the manifest is finished.


.. sw_req:: Function Group shall only be controlled by single StateMachine
   :id: SWS_SM_CONSTR_00013
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   A Function Group shall only be referenced by ActionListItems of exactly one StateMachine

   .. verify:: Verification of not crossing SWCL boundaries
      :id: VC_SWS_SM_CONSTR_00013
      
      Check via Code inspection that a FunctionGroup are only set in ActionLists referencing a single StateMachine


StateMachine state changes
---------------------------

.. sw_req:: Handling of non-mapped ExecutionError
   :id: SWS_SM_CONSTR_00014
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   Each ErrorRecoveryTable shall have exactly one entry configured with value ANY as the ExecutionError
   
   .. verify:: Verification of ANY ErrorRecoveryTableEntry
      :id: VC_SWS_SM_CONSTR_00014
      
      Check via Code inspection that ErrorRecoveryTable has an ANY entry
   
.. sw_req:: StateMachine error notification reaction
   :id: SWS_SM_00601
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_FGM,
                  PUB_ARA_STM_RECOVERYHANDLER
   
   When ExecutionError::EventexecutionError is reported via ara::phm::RecoveryAction::RecoveryHandler (modelled as StateManagemen-
   PhmErrorInterface from Platform Health Management or via undefinedStateCallback or SetState from ara::exec::StateClient 
   (modelled as StateManagementEmErrorInterface)from Execution Management, StateMachine shall

      - set internal flag ErrorRecoveryOngoing
      - evaluate the next StateMachine State configured for executionError from ErrorRecoveryTable
      - stop processing ActionListItems from the ActionList referencing the currentStateMachine State
      - switch to the next StateMachine State immediately and start processing ActionListItems from the ActionList referencing this StateMachine State

   .. verify:: Verification of error recovery
      :id: VC_SWS_SM_00601
      
      Verify that the configured state is entered immediately when an error is reported from PHM of ExM
	  
.. sw_req:: StateMachine ErrorRecoveryOngoing flag reset
   :id: SWS_SM_00602
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   The internal ErrorRecoveryOngoing flag shall be reset, when all ActionListItems of an ActionList 
   referencing a StateMachine State, which is requested due to error reaction, are successfully processed.
   
   .. verify:: Verification of ErrorRecovery flag reset
      :id: VC_SWS_SM_00602
      
      Verify that the ErrorRecovery flag is reset when the last ActionListItem of the State which was entered due to an error reaction is executed successfully
	  
.. sw_req:: StateMachine service interface RequestState - not allowed transition
   :id: SWS_SM_00603
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   The RequestState method shall return kTransitionNotAllowed if the current state of the StateMachine is not configured for the TransitionRequest
   value in TransitionRequestTable and shall cease any further processing of the request.
   
   .. verify:: Verification of returning error code - kTransitionNotAllowed
      :id: VC_SWS_SM_00603
      
      Verify that kTransitionNotAllowed is returned on RequestState call when value is not configured for current state
	  
.. sw_req:: StateMachine service interface RequestState - invalid transition
   :id: SWS_SM_00604
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   The RequestState method shall return kInvalidValue if TransitionRequest value is not configured in TransitionRequestTable and shall
   cease any further processing of the request.

   .. verify:: Verification of returning error code - kInvalidValue
      :id: VC_SWS_SM_00604
      
      Verify that kInvalidValue is returned on RequestState call when value is not configured at all 
	  
.. sw_req:: StateMachine service interface RequestState - recovery ongoing
   :id: SWS_SM_00605
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   The RequestState method shall return kRecoveryTransitionOngoing if internal flag ErrorRecoveryOngoing is set and shall cease any further
   processing of the request

   .. verify:: Verification of returning error code - kRecoveryTransitionOngoing
      :id: VC_SWS_SM_00605
      
      Verify that kRecoveryTransitionOngoing is returned on RequestState call ErrorRecovery flag is set 
	  
.. sw_req:: Canceling ongoing state transition of StateMachine
   :id: SWS_SM_00606
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   If transition request was accepted, RequestState method shall return kCanceled to previous RequestState requests if any is still pending for the StateMachine

   .. verify:: Verification of returning error code - kCanceled
      :id: VC_SWS_SM_00606
      
      Verify that kCanceled is returned on previous RequestState call when a new call is issued during processing was not finished
	  
.. sw_req:: StateMachine transition execution
   :id: SWS_SM_00607
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG,
                  SC_STM_FGM,
                  SC_PLUGIN_INTERFACE_NETWORK_STATE

   When StateMachine receives a valid state change request it shall
   - evaluate the next StateMachine State configured for TransitionRequest value and current state from TransitionRequestTable
   - stop processing ActionListItems from the ActionList referencing the current StateMachine State
   - switch to the next StateMachine State immediately and start processing ActionListItems from the ActionList referencing this StateMachine State.

   .. verify:: Verify StateMachine transition
      :id: VC_SWS_SM_00607
      
      Verify that the StateMachine transits to the new State, depending on configuration and starts processing ActionListItems referencing new State

.. sw_req:: StateMachine service interface RequestState - transition failed
   :id: SWS_SM_00650
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE

   The RequestState method shall return kTransitionFailed, if an error occurred during processing of ActionListItems (see [:needs:`SWS_SM_00607`)

   .. verify:: Verification of kTransitionFailed during StateMachine state transition
      :id: VC_SWS_SM_00650
      
      Verify that a wrong StateMachine state transition triggers the return value kTransitionFailed to the requester

.. sw_req:: StateMachine transition - NetworkHandle goes to FullCom
   :id: SWS_SM_00620
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_NETWORK_STATE

   When StateMachine receives a change of a NetworkHandle to FullCom it shall:
   
   - evaluate the next StateMachine State configured for TransitionRequest value and current state from TransitionRequestTable
   - stop processing ActionListItems from the ActionList referencing the current StateMachine State
   - switch to the next StateMachine State immediately and start processing ActionListItems from the ActionList referencing this StateMachine State.

   .. verify:: Verification of NetworkHandle switching to FullCom
      :id: VC_SWS_SM_00620
      
      Verify that the StateMachine switches its state to the configured one, stops processing remaining ActionListItems from current State, and starts processing ActionListItems of the next State immediately
	  
.. sw_req:: StateMachine transition - NetworkHandle goes to NoCom
   :id: SWS_SM_00621
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_NETWORK_STATE
   
   When StateMachine receives a change of a NetworkHandle to NoCom it shall:
   
   - evaluate the next StateMachine State configured for TransitionRequest value and current state from TransitionRequestTable
   - stop processing ActionListItems from the ActionList referencing the current StateMachine State
   - switch to the next StateMachine State immediately and start processing ActionListItems from the ActionList referencing this StateMachine State.

   .. verify:: Verification of NetworkHandle switching to NoCom
      :id: VC_SWS_SM_00621
      
      Verify that the StateMachine switches its state to the configured one, stops processing remaining ActionListItems from current machine state, and starts processing ActionListItems of the next State immediately


StateMachine ActionListItems
-----------------------------

.. sw_req:: ActionListItem - Function Group State
   :id: SWS_SM_00608
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG,
                  SC_STM_FGM

   When a Function Group State ActionListItem is found in the ActionLists, StateMachine
   shall request the configured Function Group State from Execution Management.

   .. verify:: Verification of ActionListItem FunctionGroup state
      :id: VC_SWS_SM_00608
      
      Verify that FuctionGroup States are set according to the configured ActionListItem
	  
.. sw_req:: ActionList processing order
   :id: SWS_SM_00609
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG

   The ActionListItems in the ActionLists shall be processed in the order they are configured.

   .. verify:: Verification of ActionListItem processing order
      :id: VC_SWS_SM_00609
      
      Verify that the ActionListItems are processed in the configured order
	  
.. sw_req:: processing SYNC ActionListItem
   :id: SWS_SM_00610
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When processing "SYNC" ActionListItem on the list, StateMachine shall wait until all previously
   processed ActionListItems are finished before moving to the next item after "SYNC".

   .. verify:: Verification of ActionListItem SYNC
      :id: VC_SWS_SM_00610
      
      Verify that all configured ActionListItems before a SYNC are finally processed before ActionListItems 
      after the SYNC are processed
	  
.. sw_req:: processing ActionListItem
   :id: SWS_SM_00611
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   ActionListItems shall be processed in parallel unless SYNC ActionListItem is processed.
   
   .. verify:: VC_SWS_SM_00611
      :id: VC_SWS_SM_00611
      
      Verify that configured ActionListItems are processed in parallel(when possible)

.. sw_req:: Completeness of controlled Function Groups
   :id: SWS_SM_CONSTR_00015
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   Each ActionList referencing different StateMachine States of the same StateMachine shall reference the same set of Function Groups

   .. verify:: Verification that ActionLists use same set of FunctionGroups
      :id: VC_SWS_SM_CONSTR_00015
      
      Check via Code inspection that in each ActionList referencing a StateMachine the same set of FunctionGroups is used

.. sw_req:: Existence of attribute actionListTimeout
   :id: SWS_SM_EXT_CONSTR_00009
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED 
   
   For the GenericModuleInstantiation with name StmModuleInstantiation_PrpClass1, the attribute actionListTimeout shall exist 
   at the time when the creation of the manifest is finished.

   .. note:: See more details :ref:`here<state_machine_timeouts_concept>`.

   .. verify:: Verification that actionListTimeout attribute was set
      :id: VC_SWS_SM_EXT_CONSTR_00009
      
      Check via ARXML inspection that in the GenericModuleInstantiation with name StmModuleInstantiation_PrpClass1 the actionListTimeout
      attibue is defined with a positive time value.

	  
Controlling multiple StateMachine Instances
--------------------------------------------

.. sw_req:: Usage of ActionListItem "StartStateMachine" and "StopStateMachine"
   :id: SWS_SM_CONSTR_00019
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   Only the StateMachine with the role Controller shall use the ActionListItem "StartStateMachine" and "StopStateMachine".
   
   .. verify:: Verification of StartStateMachine / StopStateMAchine usage
      :id: VC_SWS_SM_CONSTR_00019
      
      Check via Code inspection that ActionListItems StartStateMachine and StopStateMachine are only used in ActionLists referencing States of StateMachine of type Controller
	  
.. sw_req:: Completeness of controlled StateMachines
   :id: SWS_SM_CONSTR_00016
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   Each ActionList referencing a StateMachine State of the same StateMachine shall reference the same set of controlled StateMachines.

   .. verify:: Verification that ActionLists use same set of StateMAchines
      :id: VC_SWS_SM_CONSTR_00016
      
      Check via Code inspection that in each ActionList referencing a StateMachine the same set of StateMachines is used

.. sw_req:: ActionListItem "Start StateMachine" without parameter, StateMachine is not running
   :id: SWS_SM_00612
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When the ActionListItem "Start StateMachine" is processed, the referenced StateMachine shall be started. 
   The StateMachine shall transition to the configured initial state.

   .. verify:: Verification of ActionListItem StartStateMachine I
      :id: VC_SWS_SM_00612
      
      Verify that the configured StateMachine is started end entering the initial state

.. sw_req:: ActionListItem "Start StateMachine" with parameter, StateMachine is not running
   :id: SWS_SM_00622
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When the ActionListItem "Start StateMachine" is processed, the referenced StateMachine shall be started. The StateMachine
   shall transition to the state, which is provided as parameter

   .. verify:: Verification of ActionListItem StartStateMachine III
      :id: VC_SWS_SM_00622
      
      Verify that the configured StateMachine is started end entering the provided state 

.. sw_req:: ActionListItem "Start StateMachine" processing - StateMachine is already running
   :id: SWS_SM_00613
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When the ActionListItem "Start StateMachine" is processed, and the referenced StateMachine is already started, 
   this processing shall be skipped.

   .. verify:: Verification of ActionListItem StartStateMachine II
      :id: VC_SWS_SM_00613
      
      Verify that configured StateMachine remains in current State

.. sw_req:: ActionListItem "Start StateMachine" - with parameter, StateMachine is already running
   :id: SWS_SM_00623
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When the ActionListItem "Start StateMachine" is processed, and the referenced StateMachine is already started, the
   StateMachine shall transition to the state, which is provided as parameter

   .. verify:: Verification of ActionListItem StartStateMachine IV
      :id: VC_SWS_SM_00623
      
      Verify that the configured StateMachine immediately enters the provided state

.. sw_req:: ActionListItem "Stop StateMachine" processing
   :id: SWS_SM_00614
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When the ActionListItem "Stop StateMachine" is processed, the StateMachine with the provided ID shall be stopped.

   .. verify:: Verification of ActionListItem StopStateMachine I
      :id: VC_SWS_SM_00614
      
      Verify that the configured StateMachine stops working and does not leave managed FunctionGroups in another State than Off
	  
.. sw_req:: ActionListItem "Stop StateMachine" processing - StateMachine is not running
   :id: SWS_SM_00615
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When the ActionListItem "Stop StateMachine" is processed, and the StateMachine with the provided ID is not running, 
   this processing shall be skipped.

   .. verify:: Verification of ActionListItem StopStateMachine II
      :id: VC_SWS_SM_00615
      
      Verify that no StateMachine is stopped and no error occurs

.. sw_req:: Processing StopStateMachine ActionListItem
   :id: SWS_SM_00651
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When an ActionListItem "Stop StateMachine" is processed (by StateMachine of type Controller) the given StateMachine shall transition to the "Off" StateMachine State.

   .. note:: 
      Please note that the "Off" state is the StateMachine State marked as FinalMode.
      See also :need:`SWS_SM_EXT_CONSTR_00008`

   .. verify:: Verification of StopStateMachine
      :id: VC_SWS_SM_00651
      
      Verify that the Controller stops an Agent by transiting the Agent to its StateMachine State marked as FinalMode.

ActionListItem Sleep
---------------------

.. sw_req:: ActionListItem - Sleep
   :id: SWS_SM_00624
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM

   When a Sleep ActionListItem is found in the ActionLists, StateMachine shall delay processing next
   ActionListItem on the ActionLists for the configured time.

   .. verify:: Verification of ActionListItem Sleep
      :id: VC_SWS_SM_00624
      
      Verify that processing of ActionListItem behind Sleep is delayed by the configured time


ActionListItem SetNetworkHandle
--------------------------------

.. sw_req:: ActionListItem - SetNetworkHandle FullCom
   :id: SWS_SM_00625
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_NETWORK_STATE

   When a SetNetworkHandle ActionListItem with parameter FullCom is found in the
   ActionLists, StateMachine shall set the corresponding NetworkHandle to FullCom.
   
   .. verify:: Verification of ActionListItem NetworkHandle FullCom
      :id: VC_SWS_SM_00625
      
      Verify that configured NetworkHandle is set to FullCom
	  
.. sw_req:: ActionListItem - SetNetworkHandle NoCom
   :id: SWS_SM_00626
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_NETWORK_STATE

   When a SetNetworkHandle ActionListItem with parameter NoCom is found in the
   ActionLists, StateMachine shall set the corresponding NetworkHandle to NoCom.
   
   .. verify:: Verification of ActionListItem NetworkHandle NoCom
      :id: VC_SWS_SM_00626
      
      Verify that configured NetworkHandle is set to NoCom

.. sw_req:: NmNetworkHandle shall only be controlled by single StateMachine
   :id: SWS_SM_CONSTR_00025
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   A NmNetworkHandle shall only be referenced by ActionListItems of exactly one StateMachine.

   .. verify:: Verification of NmNetworkHandle ownership per StateMachine
      :id: VC_SWS_SM_CONSTR_00025
      
      Check via Code inspection that each NmNetworkHandler is referenced only by one StateMachine.
	  

StateMachine State notification
--------------------------------

.. sw_req:: Notifier value during StateMachine State transition
   :id: SWS_SM_00616
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION,
				      PUB_ARA_STM_TRIGGEROUT_STATE_MACHINE_STATE_NOTIFIER

   When a TriggerOut interface is configured for the StateMachine and a StateMachine State transition has been 
   started, the value of the "Notifier" field shall be set to "inTransition".

   .. verify:: Verification of StateMachine Notifier during transition
      :id: VC_SWS_SM_00616
      
      Verify that the configured TriggerOut interface for a StateMachine is set to inTransition as soon as a State change starts
	  
.. sw_req:: Notifier value after StateMachine State transition
   :id: SWS_SM_00617
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION,
				      PUB_ARA_STM_TRIGGEROUT_STATE_MACHINE_STATE_NOTIFIER

   When a TriggerOut interface is configured for the StateMachine the value of the "Notifier" field shall be set 
   to the current StateMachine State as soon as all ActionListItems (in the ActionList referencing the current StateMachine State)
   have been executed and all results have been collected.
   
   .. verify:: Verification of StateMachine Notifier after transition
      :id: VC_SWS_SM_00617
      
      Verify that the configured TriggerOut interface for a StateMachine is set to current State as soon as no further State change is needed

.. sw_req:: Forbidden usage of "inTransition" as a StateMachine State
   :id: SWS_SM_CONSTR_00026
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   At the the time when the creation of the manifest is finished, each configured StateMachine shall not define a State named "inTransition".

   .. verify:: Verification of State existence VerifyUpdate
      :id: VC_SWS_SM_CONSTR_00026
      
      Check via ARXML inspection that there is no StateMachineState named InTransition.


StateMachine support for Update and Configuration Management
--------------------------------------------------------------

.. sw_req:: Upper multiplicity of UpdateRequest interface
   :id: SWS_SM_CONSTR_00020
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   In the context of Machine there shall be at most one instance of UpdateRequest interface at the time when the creation of the manifest is finished

   .. verify:: Verification of numbers of UpdateAllowed interface instances
      :id: VC_SWS_SM_CONSTR_00020
      
      Check via Code inspection that only one instance of UpdateAllowed interface is available

.. sw_req:: Only Process controlling StateMachine of type Controller can provide UpdateRequest interface
   :id: SWS_SM_00629
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  SC_STM_PLUGINMANAGER,
                  SC_STM_ECUCFG

   Only Modelled Process controlling StateMachine of type Controller shall be able to instantiate UpdateRequest interface.

   .. verify:: Verification of UpdateRequest instantiation
      :id: VC_SWS_SM_00629
      
      Verify that only the Process which implements StateMachine of type Controller instantiates UpdateRequest interface
	  
.. sw_req:: Rejection of update session
   :id: SWS_SM_00630
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_REQUESTUPDATE,                  
                  SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE,
                  PUB_ARA_STM_UPDATEALLOWED

   When UpdateAllowed is set to kUpdateNotAllowed, Modelled Process controlling StateMachine of
   type Controller shall return kRejected error from the RequestUpdateSession method.

   .. verify:: Verification of return value to RequestUpdateSession call I
      :id: VC_SWS_SM_00630
      
      Verify that kRejected is returned to UCM in case UpdateAllowed is set to kUpdateNotAllowed in the moment RequestUpdateSession is called
	  
.. sw_req:: Acceptance of update session
   :id: SWS_SM_00631
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_REQUESTUPDATE,                  
                  SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE,
                  PUB_ARA_STM_UPDATEALLOWED

   When UpdateAllowed is set to kUpdateAllowed, Modelled Process controlling StateMachine
   of type Controller shall return success from the RequestUpdateSession method.

   .. verify:: Verification of return value to RequestUpdateSession call II
      :id: VC_SWS_SM_00631
      
      Verify that no error is returned to UCM in case UpdateAllowed is set to kUpdateAllowed in the moment RequestUpdateSession is called

.. sw_req:: Existence of StateMachine PrepareUpdate state
   :id: SWS_SM_CONSTR_00021
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint is not valid for the xAAP STM solution. Instead :need:`SMS_SM_CONSTR_00002` applies.
   
   Each configured StateMachine shall have corresponding PrepareUpdate StateMachine State configured, 
   at the time when the creation of the manifest is finished.

   .. verify:: Verification of State existence PrepareUpdate
      :id: VC_SWS_SM_CONSTR_00021
      
      Check via Code inspection that each StateMachine has a State PrepareUpdate

.. sw_req:: Existence of StateMachine State marked as PrepareUpdate
   :id: SWS_SM_EXT_CONSTR_00002
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   Each configured StateMachine shall have corresponding StateMachine State marked as PrepareUpdate, 
   at the time when the creation of the manifest is finished.
   
   .. note::
      This constrain replaces :need:`SWS_SM_CONSTR_00021`. 
      Please see more details :ref:`here<deviation_prepare_update_prepare_rollback>`.

   .. verify:: Verification of State existence marked as PrepareUpdate
      :id: VC_SWS_SM_EXT_CONSTR_00002
      
      Check via ARXML inspection that each StateMachine has a State referenced by the PrepareUpdate attribute.

.. sw_req:: Block RequestState method after PrepareUpdate call
   :id: SWS_SM_00632
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_PREPAREUPDATE

   Any call to RequestState for StateMachine of type Controller shall return
   kUpdateInProgress once PrepareUpdate method has been invoked.

   .. verify:: Verification of return value to RequestState method of Controller once PrepareUpdate has been called
      :id: VC_SWS_SM_00632
      
      Verify that call to RequestState to StateMachine of type Controller returns kUpdateInProgress once PrepareUpdate has been called
	  
.. sw_req:: Transition affected StateMachines to PrepareUpdate state
   :id: SWS_SM_00633
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG

   Modelled Process controlling StateMachine of type Controller, during a call to 
   PrepareUpdate method, shall transition every affected StateMachine to the PrepareUpdate state.

   .. warning::
      Please note that the xAAP STM solution deviates from :need:`SWS_SM_CONSTR_00021`. 
      The PrepareUpdate is configured as an attribute :need:`SWS_SM_EXT_CONSTR_00002`. 
      Please see more details :ref:`here<deviation_prepare_update_prepare_rollback>`.


   .. verify:: Verification of StateTransition on PrepareUpdate call
      :id: VC_SWS_SM_00633
      
      Verify that the by the update affected StateMachine enters PrepareUpdate State on PrepareUpdate call
	  
.. sw_req:: Shutdown of affected StateMachines during a call to PrepareUpdate method
   :id: SWS_SM_00634
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION

   Modelled Process controlling StateMachine of type Controller, during a call to 
   PrepareUpdate method, shall stop every affected StateMachine of type Agent.

   .. verify:: Verification of StateMachine shutdown on PrepareUpdate
      :id: VC_SWS_SM_00634
      
      Verify that the by the update affected StateMachine is shutdown on PrepareUpdate call (after PrepareUpdate state was entered)
	  
.. sw_req:: Failing to prepare for update
   :id: SWS_SM_00635
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_PREPAREUPDATE
   :tags: only_via_CT

   If Modelled Process controlling StateMachine of type Controller fails to prepare for the 
   update process, it shall return kPrepareFailed error from the PrepareUpdate method
   
   .. warning:: deviation from R22/23-11: return kPrepareFailed instead of kFailed. See :need:`SWS_SM_91010`.

   .. verify:: Verification of return value to PrepareUpdate call during failure to prepare for the update process
      :id: VC_SWS_SM_00635
      
      Verify that call to PrepareUpdate returns kPrepareFailed when setting state PrepareUpdate or shutdown of affected StateMachine was not successful
	  
.. sw_req:: Successful preparation for update
   :id: SWS_SM_00636
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_PREPAREUPDATE
   :tags: only_via_CT

   When Modelled Process controlling StateMachine of type Controller successfully 
   prepares for update, it shall return success from the PrepareUpdate method

   .. verify:: Verification of return value to PrepareUpdate call during successful preparation for the update process
      :id: VC_SWS_SM_00636
      
      Verify that call to PrepareUpdate returns no error when setting state PrepareUpdate and shutdown of affected StateMachine was successful

.. sw_req:: Existence of StateMachine VerifyUpdate state
   :id: SWS_SM_CONSTR_00022
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint is not valid for the xAAP STM solution. Instead :need:`SMS_SM_CONSTR_00003` applies.
   
   Each configured StateMachine shall have corresponding VerifyUpdate StateMachine State configured, 
   at the time when the creation of the manifest is finished.

   .. verify:: Verification of State existence VerifyUpdate
      :id: VC_SWS_SM_CONSTR_00022
      
      Check via Code inspection that each StateMachine has a State VerifyUpdate

.. sw_req:: Existence of StateMachine State marked as VerifyUpdate
   :id: SWS_SM_EXT_CONSTR_00003
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   Each configured StateMachine shall have corresponding StateMachine State marked as VerifyUpdate, 
   at the time when the creation of the manifest is finished.
   
   .. warning::
      This constrain replaces :need:`SWS_SM_CONSTR_00022`. 
      Please see more details :ref:`here<deviation_verify_update>`.

   .. verify:: Verification of State existence VerifyUpdate
      :id: VC_SWS_SM_EXT_CONSTR_00003
      
      Check via ARXML inspection that each StateMachine has a State referenced by the VerifyUpdate attribute.

.. sw_req:: Block RequestState method after VerifyUpdate call
   :id: SWS_SM_00637
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_VERIFYUPDATE

   Any call to RequestState for StateMachine of type Controller shall return
   kUpdateInProgress once VerifyUpdate method has been invoked.

   .. verify:: Verification of return value on RequestState call after VerifyUpdate call
      :id: VC_SWS_SM_00637
      
      Verify that the RequestState interface of the by the update affected StateMachine returns kUpdateInProgress when in VerifyUpdate State
	  
.. sw_req:: Transition affected StateMachines to VerifyUpdate state
   :id: SWS_SM_00638
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG

   Modelled Process controlling StateMachine of type Controller, during a call to VerifyUpdate method,
   shall transition every affected StateMachine to the VerifyUpdate state.

   .. warning::
      Please note that the xAAP STM solution deviates from :need:`SWS_SM_CONSTR_00022` and introduces 
      :need:`SWS_SM_EXT_CONSTR_00003`. 
      The VerifyUpdate is configured as an attribute. Please see more details :ref:`here<deviation_verify_update>`.
   
   .. verify:: Verification of State transition on VerifyUpdate call
      :id: VC_SWS_SM_00638
      
      Verify that StateMachine - affected by the update - changes its state to VerifyUpdate on VerifyUpdate call
	  
.. sw_req:: Block RequestState method in VerifyUpdate state
   :id: SWS_SM_00649
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   Any call to RequestState for StateMachine of type Agent shall return kUpdateInProgress
   when current StateMachine State is VerifyUpdate

   .. verify:: Verification of return value to RequestState interface of Agent being in VerifyUpdate State
      :id: VC_SWS_SM_00649
      
      Verify that a call to RequestState interface of an Agent being in VerifyUpdate State returns kUpdateInProgress

.. sw_req:: Evaluation of NetworkHandle changes during VerifyUpdate state
   :id: SWS_SM_00627
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_NETWORK_STATE

   StateMachines of type Agent shall keep their StateMachine State, when current StateMachine State 
   is VerifyUpdate and changes in a NmNetworkHandle are recognized.

   .. verify:: Verification of no State change when Agent is in VerifyUpdate state on NmNetworkHandle change
      :id: VC_SWS_SM_00627
      
      Verify that Agent affected by update in State VerifyUpdate does not change state when NetworkHandle changes state
	  
.. sw_req:: Evaluation of NetworkHandle changes for StateMachine of type Controller
   :id: SWS_SM_00628
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_NETWORK_STATE,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   StateMachine of type Controller shall keep its StateMachine State, when the 
   RequestState for StateMachine of type Agent returns kUpdateInProgress and changes in a NmNetworkHandle are recognized

   .. verify:: Verification of no State change in Controller on NMHandle change
      :id: VC_SWS_SM_00628
      
      Verify that Controller does not change its State on NmNetworkHandle change during active update session

.. sw_req:: Unsuccessful verification of updated software
   :id: SWS_SM_00639
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_VERIFYUPDATE

   If Modelled Process controlling StateMachine of type Controller fails to verify updated
   software, it shall return kVerifyFailed error from the VerifyUpdate method.c
   
   .. warning:: deviation from R22/23-11: return kVerifyFailed instead of kFailed. See :need:`SWS_SM_91010`.

   .. verify:: Verification of return value to VerifyUpdate call during failure to verify updated software
      :id: VC_SWS_SM_00639
      
      Verify that call to VerifyUpdate returns kVerifyFailed when setting state VerifyUpdate or start of affected StateMachine was not successful
	  
.. sw_req:: Successful verification of updated software
   :id: SWS_SM_00640
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_VERIFYUPDATE

   When Modelled Process controlling StateMachine of type Controller successfully
   verifies updated software, it shall return success from the VerifyUpdate method

   .. verify:: Verification of return value to VerifyUpdate call during successful verification of updated software
      :id: VC_SWS_SM_00640
      
      Verify that call to VerifyUpdate returns no error when setting state VerifyUpdate and startup of affected StateMachine was successful

.. sw_req:: Existence of StateMachine PrepareRollback state
   :id: SWS_SM_CONSTR_00023
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint is not valid for the xAAP STM solution. Instead :need:`SMS_SM_CONSTR_00004` applies.
   
   Each configured StateMachine shall have corresponding PrepareRollback StateMachine State configured, 
   at the time when the creation of the manifest is finished.

   .. verify:: Verification of State existence PrepareRollback
      :id: VC_SWS_SM_CONSTR_00023
      
      Check via Code inspection that each StateMachine has a State PrepareRollback

.. sw_req:: Existence of StateMachine State marked as PrepareRollback
   :id: SWS_SM_EXT_CONSTR_00004
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   Each configured StateMachine shall have corresponding StateMachine State marked as PrepareRollback, 
   at the time when the creation of the manifest is finished.
   
   .. note::
      This constrain replaces :need:`SWS_SM_CONSTR_00023`. 
      Please see more details :ref:`here<deviation_prepare_update_prepare_rollback>`.

   .. verify:: Verification of State existence marked as PrepareRollback
      :id: VC_SWS_SM_EXT_CONSTR_00004
      
      Check via ARXML inspection that each StateMachine has a State referenced by the PrepareRollback attribute.

.. sw_req:: Block RequestState method after PrepareRollback call
   :id: SWS_SM_00641
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_PREPAREROLLBACK

   Any call to RequestState for StateMachine of type Controller shall return
   kUpdateInProgress once PrepareRollback method has been invoked.

   .. verify:: Verification of return value on RequestState call after PrepareRollback call
      :id: VC_SWS_SM_00641
      
      Verify that the RequestState interface of the by the update affected StateMachine returns kUpdateInProgress when in PrepareRollback State

.. sw_req:: Transition affected StateMachines to PrepareRollback state
   :id: SWS_SM_00642
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG

   Modelled Process controlling StateMachine of type Controller, during a call to PrepareRollback method,
   shall transition every affected StateMachine to the PrepareRollback state

   .. warning::
      Please note that the xAAP STM solution deviates from :need:`SWS_SM_CONSTR_00023`. 
      The PrepareRollback is configured as an attribute :need:`SWS_SM_CONSTR_00023`. 
      Please see more details :ref:`here<deviation_prepare_update_prepare_rollback>`.
   
   .. verify:: Verification of StateTransition on PrepareRollback call
      :id: VC_SWS_SM_00642
      
      Verify that the by the update affected StateMachine enters PrepareRollback State on PrepareRollback call

.. sw_req::  Shutdown of affected StateMachines during a call to PrepareRollback method
   :id: SWS_SM_00643
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_ECUCFG,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_NOTIFICATION

   Modelled Process controlling StateMachine of type Controller, during a call to
   PrepareRollback method, shall stop every affected StateMachine of type Agent

   .. verify:: Verification of StateMachine shutdown on PrepareRollback call
      :id: VC_SWS_SM_00643
      
      Verify that the by the update affected StateMachine is shutdown on PrepareRollback call (after PrepareRollback state was entered)
	  
.. sw_req:: Failing to prepare for rollback
   :id: SWS_SM_00644
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_PREPAREROLLBACK
   :tags: only_via_CT

   If Modelled Process controlling StateMachine of type Controller fails to prepare for the rollback process,
   it shall return kRollbackFailed error from the PrepareRollback method.
   
   .. warning:: deviation from R22/23-11: return kRollbackFailed instead of kFailed. See :need:`SWS_SM_91010`.

   .. verify:: Verification of return value to PrepareUpdate call I
      :id: VC_SWS_SM_00644
      
      Verify that call to PrepareRollback returns kRollbackFailed when setting state PrepareRollback or shutdown of affected StateMachine was not successful
	  
.. sw_req:: Successful preparation for rollback
   :id: SWS_SM_00645
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_PREPAREROLLBACK

   When Modelled Process controlling StateMachine of type Controller successfully prepares for
   rollback, it shall return success from the PrepareRollback method.

   .. verify:: Verification of return value to PrepareRollback call II
      :id: VC_SWS_SM_00645
      
      Verify that call to PrepareRollback returns no error when setting state PrepareRollback and shutdown of affected StateMachine was successful

.. sw_req:: Existence of StateMachine State marked as RestartState
   :id: SWS_SM_EXT_CONSTR_00005
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   The configured StateMachine of type Controller shall have corresponding StateMachine State marked as RestartState, 
   at the time when the creation of the manifest is finished.

   .. note:: Please see more details :ref:`here<update_session_restart>` and AR-122607.

   .. verify:: Verification of State existence marked as RestartState
      :id: VC_SWS_SM_EXT_CONSTR_00005
      
      Check via ARXML inspection that the StateMachine of type Controller has a State referenced by the RestartState attribute.

.. sw_req:: Transition of StateMachine of type Controller to Restart state
   :id: SWS_SM_EXT_00079
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_FGM,
                  PUB_ARA_STM_RESETMACHINE

   Modelled Process controlling StateMachine of type Controller, during a call to ResetMachine method, shall transition the StateMachine 
   of type Controller to the Restart state.

   .. note:: Please see more details :ref:`here<update_session_restart>` and AR-122607.

   .. verify:: Verification of transition to RestartState
      :id: VC_SWS_SM_EXT_00079 

      Verify that the StateMachine of type Controller is set to the State RestartState when ResetMachine was called

.. sw_req:: Existence of StateMachine State marked as ContinueUpdate
   :id: SWS_SM_EXT_CONSTR_00006
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   The configured StateMachine of type Controller shall have corresponding StateMachine State marked as ContinueUpdate, 
   at the time when the creation of the manifest is finished.

   .. note:: Please see more details :ref:`here<update_session_restart>` and AR-122647.

   .. verify:: Verification of State existence marked as ContinueUpdate
      :id: VC_SWS_SM_EXT_CONSTR_00006
      
      Check via ARXML inspection that the StateMachine of type Controller has a State referenced by the ContinueUpdate attribute.

.. sw_req:: Transition of StateMachine of type Controller to ContinueUpdate state
   :id: SWS_SM_EXT_00078
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_STM_FGM

   When the StateMachine of type Controller is started during an active update session it shall enter ContinueUpdate 
   State instead of Initial State.

   .. note:: Please see more details :ref:`here<update_session_restart>` and AR-122647.

   .. verify:: Verification of transition to ContinueUpdate
      :id: VC_SWS_SM_EXT_00078

      Verify that the StateMachine of type Controller enters the State ContinueUpdate when the STM daemon starts and an 
      update session in active.

.. sw_req:: Existence of StateMachine State marked as AfterUpdate
   :id: SWS_SM_EXT_CONSTR_00001
   :status: rejected
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process (validation by tooling).
   :tags: DELEGATED
   
   The configured StateMachine of type Controller shall have corresponding StateMachine State marked as AfterUpdate, 
   at the time when the creation of the manifest is finished.

   .. note:: Please see more details :ref:`here<stopupdatesession_deviation>`.

   .. verify:: Verification of State existence marked as AfterUpdate
      :id: VC_SWS_SM_EXT_CONSTR_00001
      
      Check via ARXML inspection that the StateMachine of type Controller has a State referenced by the AfterUpdate attribute.

.. sw_req:: Restoring the last known state after update session
   :id: SWS_SM_00646
   :status: rejected
   :securityrelevant: False
   :reject_reason: this SWS cannot be guaranteed. Therefore AUTOSAR 24-11 solves it by introducing the mandatory StateMachineState *AfterUpdate*. Please see :need:`SWS_SM_EXT_00646` and :ref:`here<stopupdatesession_deviation>`.

   Modelled Process controlling StateMachine of type Controller, upon receiving StopUpdateSession call,
   shall transition StateMachine of type Controller to a StateMachine State that was active when 
   RequestUpdateSession method was called.

   .. verify:: Verification of setting Controller state to a known one
      :id: VC_SWS_SM_00646
      
      Verify that the StateMachine of type Controller is set again to the State it had when RequestUpdateSession was called

.. sw_req:: Transition to AfterUpdate state after update session
   :id: SWS_SM_EXT_00646
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_STOPUPDATE

   Modelled Process controlling StateMachine of type Controller, upon receiving StopUpdateSession call,
   shall transition StateMachine of type Controller to a StateMachine State marked as AfterUpdate.
   
   .. note:: See also :ref:`here<stopupdatesession_deviation>` and AUTOSAR ticket AR-122515

   .. verify:: Verification of setting Controller state to the AfterUpdate state
      :id: VC_SWS_SM_EXT_00646
      
      Verify that the StateMachine of type Controller is set again to the State marked as AfterUpdate

.. sw_req:: Enabling RequestState method after StopUpdateSession call
   :id: SWS_SM_00647
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_STM_SMM,
                  SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   Once StopUpdateSession method has been invoked any call to RequestState for StateMachine of type 
   Controller shall not return kUpdateInProgress any longer.

   .. verify:: Verification of Controller RequestState return value when update is finished
      :id: VC_SWS_SM_00647
      
      Verify that RequestState interface of StateMachine of type Controller does not return kUpdateInProgress anymore
      

Service Interfaces
==================


StateMachine service
---------------------

.. sw_req:: Extended ErrorCodes due to AUTOSAR R22-11 and R23-11
   :id: SWS_SM_EXT_91010
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

				
   
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | **Name**                          | **Code** | **Description**                                                                         |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kCanceled                         | 14       | The request was replaced by a newer one and therefore it wascancelled                   |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kInvalidValue                     | 10       | The provided value is not mapped to any transition.                                     |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kRecoveryTransitionOngoing        | 12       | Request will not be carried out, because currently recovery is ongoing.                 |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kTransitionFailed                 | 13       | During transition to the requested state an error occurred.                             |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kTransitionNotAllowed             | 11       | Requested transition is not possible from current StateMachine state.                   |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kUpdateInProgress                 | 15       | Requested operation is not allowed as update session is in progress.                    |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_AP_00150`_, `RS_AP_00125`_, `RS_AP_00142`_, `RS_AP_00119`_, `RS_AP_00149`_)
   
   .. verify:: VC_SWS_SM_EXT_91010
      :id: VC_SWS_SM_EXT_91010
      
      Verify that the error codes are returned as specified when external interface is called
	  
.. note:: 
      Please see also 21-11 :need:`SWS_SM_91010` containing the rest of the ErrorCodes used by the xAAP STM solution.

.. sw_req:: Definition of Port StateMachineService
   :id: SWS_SM_91021
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   +-----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Name**        | StateMachineService                                                                                                   |
   +-----------------+---------------------------------------------------------------------------------+---------------+---------------------+
   | **Kind**        | ProvidedPort                                                                    | **Interface** | StateMachineService |
   +-----------------+---------------------------------------------------------------------------------+---------------+---------------------+
   | **Description** | To be used by SMControlApplications to request a change in the referenced StateMachine.                               |
   +-----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Variation**   |                                                                                                                       |
   +-----------------+-----------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_SM_91021
      :id: VC_SWS_SM_91021
      
      Verify that the interface StateMachineService can be used as specified by external interface call 

.. sw_req:: Definition of ServiceInterface StateMachineService
   :id: SWS_SM_91022
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   +---------------+-----------------------------------------------+
   | **Name**      | StateMachineService                           |
   +---------------+-----------------------------------------------+
   | **NameSpace** | ara::sm                                       |
   +---------------+-----------------------------------------------+

   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Method**             | RequestState                                                                                                          |
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description**        | Has to be called by a SMControlApplication to request a change in the referenced StateMachine.                        |
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **FireAndForget**      | false                                                                                                                 |
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Parameter**          | TransitionRequest                                                                                                     |
   +                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | **Description**                   | Represents the requested state in the StateMachine.                               |
   +                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | **Type**                          | TransitionRequestType                                                             |
   +                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | **Variation**                     |                                                                                   |
   +                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | **Direction**                     | IN                                                                                |
   +------------------------+-----------------------------------+-----------------------------------------------------------------------------------+
   | **Application Errors** | ``kInvalidValue``                 | The provided value is not mapped to any transition                                |
   +                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | ``kTransitionNotAllowed``         | Requested transition is not possible from current StateMachine state.             |
   +                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | ``kRecoveryTransitionOngoing``    | Request will not be carried out, because currently recovery is ongoing.           |
   |                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | ``kTransitionFailed``             | During transition to the requested state an error occurred.                       |
   |                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | ``kCancelled``                    | The request was replaced by a newer one and therefore it was cancelled            |
   |                        +-----------------------------------+-----------------------------------------------------------------------------------+
   |                        | ``kUpdateInProgress``             | Requested operation is not allowed as update session is in progress.              |
   +------------------------+-----------------------------------+-----------------------------------------------------------------------------------+


   .. verify:: VC_SWS_SM_91022
      :id: VC_SWS_SM_91022
      
      Verify that the interface StateMachineService can be used as specified by external interface call 

.. sw_req:: Data types for StateMachine interaction
   :id: SWS_SM_91023
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE,
                  PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE

   +------------------+------------------------------------------------------------------+
   | **Name**         | TransitionRequestType ``TransitionRequestType``                  |
   +------------------+------------------------------------------------------------------+
   | **Kind**         | u_int32                                                          |
   +------------------+------------------------------------------------------------------+
   | **Derived from** | -                                                                |
   +------------------+------------------------------------------------------------------+
   | **Description**  | a value which represents the requested state in the StateMachine.|
   +------------------+------------------------------------------------------------------+

   .. verify:: VC_SWS_SM_91023
      :id: VC_SWS_SM_91023
      
      Verify that the interface can be used as specified by external interface call 	  


StateMachine UpdateAllowed service
-----------------------------------
	  
.. sw_req:: Definition of Port UpdateAllowedService provided by functional cluster SM
   :id: SWS_SM_91024
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_UPDATEALLOWED,
                  SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE

   +-----------------+-----------------------------------------------------------------------------------------------------------+
   | **Name**        | UpdateAllowedService                                                                                      |
   +-----------------+------------------------------------------------------------------+---------------+------------------------+
   | **Kind**        | ProvidedPort                                                     | **Interface** | `UpdateAllowedService` |
   +-----------------+------------------------------------------------------------------+---------------+------------------------+
   | **Description** | To be used by SMControlApplications to allow or deny update session.                                      |
   +-----------------+-----------------------------------------------------------------------------------------------------------+
   | **Variation**   |                                                                                                           |
   +-----------------+-----------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_SM_91024
      :id: VC_SWS_SM_91024
      
      Verify that the interface UpdateAllowedService can be used as specified by external interface call 
	  
.. sw_req:: Definition of ServiceInterface UpdateAllowedService
   :id: SWS_SM_91025
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_UPDATEALLOWED,
                  SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE

   +---------------+-------------------------------------------+
   | **Name**      | UpdateAllowedService`UpdateAllowedService`|
   +---------------+-------------------------------------------+
   | **NameSpace** | ara::sm                                   |
   +---------------+-------------------------------------------+

   

   +-----------------+---------------------------------------------------------------------+
   | **Field**       | UpdateAllowed                                                       |
   +-----------------+---------------------------------------------------------------------+
   | **Description** | set by SMControllApplication to signal if update is allowed or not  |
   +-----------------+---------------------------------------------------------------------+
   | **Type**        | ``UpdateAllowedType``                                               |
   +-----------------+---------------------------------------------------------------------+
   | **HasGetter**   | true                                                                |
   +-----------------+---------------------------------------------------------------------+
   | **HasNotifier** | true                                                                |
   +-----------------+---------------------------------------------------------------------+
   | **HasSetter**   | true                                                                |
   +-----------------+---------------------------------------------------------------------+

   .. verify:: VC_SWS_SM_91025
      :id: VC_SWS_SM_91025
      
      Verify that the interface UpdateAllowedService can be used as specified by external interface call 
	  
.. sw_req:: Definition of ImplementationDataType UpdateAllowedType
   :id: SWS_SM_91026
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_UPDATEALLOWED,
                  SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE

   +--------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name**                                               | UpdateAllowedType\ ``UpdateAllowedType``                                                                                                                |
   +--------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind**                                               | u_int8                                                                                                                                                  |
   +--------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Derived from**                                       | -                                                                                                                                                       |
   +--------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description**                                        | UpdateAllowedType                                                                                                                                       |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+
   | **Range / Symbol**                                     | **Limit**                                                                               | **Description**                                               |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+
   | kUpdateAllowed                                         | 0                                                                                       | update allowed                                                |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+
   | kUpdateNotAllowed                                      | 1                                                                                       | update not allowed                                            |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+

   .. verify:: VC_SWS_SM_91026
      :id: VC_SWS_SM_91026
      
      Verify that the interface UpdateAllowedService can be used as specified by external interface call
	  