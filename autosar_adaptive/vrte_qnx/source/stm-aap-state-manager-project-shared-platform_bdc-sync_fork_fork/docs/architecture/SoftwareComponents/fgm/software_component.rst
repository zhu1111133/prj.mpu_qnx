######################
Function Group Manager
######################

.. sw_comp:: FunctionGroupManager
    :id: SC_STM_FGM
    :status: accepted
    :relates_to:  SC_STM_ECUCFG


    This component manages internal states of FunctionGroups. Interacts with ExecutionManager to process requests of FunctionGroup states.

    Method SetState of ara::exm::StateClient in exm-state-client-lib has to be called when FunctionGroupManager wants to change the state 
    of the FunctionGroup Parameters: state :FunctionGroupState.

    Method GetExecutionError of ara::exm::StateClient in exm-state-client-lib has to be called by FunctionGroupManager in case that setState
    method has returned with an error. This method will provide the FunctionGroup and the ExecutionError of the Process which caused 
    the problem.

    The undefinedStateCallback is used by the ExecutionManagement in order to inform FunctionGroupManager that a FunctionGroup is in an 
    UndefinedFunctionGroupState due to an unexpected error outside a FunctionGroup state transition.
    
    Method GetInitialMachineStateTransitionResult of ara::exm::StateClient in exm-state-client-lib has to be called once (after reporting 
    kRunning via ExecutionClient), thus FunctionGroupManager is informed by ExecutionManagement when startup state of MachineFG has been 
    processed.
    Parameters: state :FunctionGroupState

    .. uml::

        component FunctionGroupManager
        interface StateClient
        FunctionGroupManager . StateClient : setState(FunctionGroupState)\nGetExecutionError(FunctionGroup)\nundefinedStateCallback(ExecutionErrorEvent)

    **Detailed Design**

    * follow this :ref:`link<fgm_detailed_design-reference-label>`

.. des_dec:: FunctionGroupManager Interactions
    :id: DD_FGM_INTERACTION
    :status: accepted
    :relates_to:  SC_STM_FGM
   

    This is how :need:`SC_STM_FGM` and other StateManager components interact.

    Here is a static view:

    .. uml::

        package EXM {
            component ExecutionManager
            interface StateClient
        }
        package STM {
            component FunctionGroupManager
        }
        FunctionGroupManager . StateClient : setState(FunctionGroupState)\nGetExecutionError(FunctionGroup)\nundefinedStateCallback(ExecutionErrorEvent)
        StateClient - ExecutionManager
    
    Here is a dynamic view:

    .. uml::

        box STM
            participant FunctionGroupManager
        end box
        box EXM
            participant StateClient
        end box

        == transition request ==
        FunctionGroupManager -> StateClient: setState(FunctionGroupState)
        group #LightGreen OK  
            StateClient --> FunctionGroupManager: OK
        else #Pink NOK
            StateClient --> FunctionGroupManager: NOK
            FunctionGroupManager -> StateClient: getExecutionError(FunctionGroup)
            StateClient --> FunctionGroupManager: ExecutionErrorEvent
        end 

        == outside transition ==

        StateClient --> FunctionGroupManager: undefinedStateCallback(ExecutionErrorEvent)
        note right #Red
            UnexpectedTermination 
            from process X
        end note

    This is how :need:`SC_STM_FGM` interacts with other subcomponents in StateManager.

    Here is a static view:

    .. uml::

        package STM {
            component FunctionGroupManager as FGM
            component EventHandler as EH
            component StateMachineManager as SMM
            interface IEventHandler
        }
        package EXM {
            component ExecutionManager as ExM
            interface StateClient
        }

        EH .up.> IEventHandler : exports
        FGM .down.> IEventHandler : uses
        SMM .down.> IEventHandler : uses
        FGM .right. StateClient : setState(FunctionGroupState)\nGetExecutionError(FunctionGroup)\nundefinedStateCallback(ExecutionErrorEvent)
        StateClient -right- ExM

    Here is a dynamic view:

    .. uml:: ../../Concepts/StateMachine/diagrams/sequence/fgm_with_smm_seq.puml

.. des_dec:: ExecutionError notification to StateMachines
    :id: DD_FGM_EXECUTION_ERROR_NOTIFICATION_TO_STATEMACHINES
    :status: accepted
    :relates_to: SC_STM_FGM

    Within the *StateMachine* approach the recovery actions are done always at *StateMachine* level. This means,
    that any recovery action is based on configured *Error-Tables* defining the *StateMachineState* to transit
    based on an given *ErrorCode*.

    The :need:`SC_STM_FGM` receives the *ExecutionErrorEvent* via the GetExecutionError API, which contains the information about which 
    *FunctionGroup* is currently in an *Undefined State*, as well as the *ExecutionError*, but it has no information about
    which *StateMachine* contains the affected *FunctionGroup*. This information is available only in the :need:`SC_STM_SMM`.

    Therefore events with the complete content from the *ExecutionErrorEvent* are needed, so that the :need:`SC_STM_SMM`
    can process the information and identify the affected *StateMachine* an its *Error-Table*.

    **Events**

    - EV_EH_SET_SM_EXEC_ERROR_EVENT;<FunctionGroup name>;<ExecutionError>
    - EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS;<FunctionGroup name>;<ExecutionError>
    - EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED;<FunctionGroup name>;<ExecutionError>

    **Dynamic view**

    .. uml:: ../../Concepts/StateMachine/diagrams/sequence/smm_exm_errorcode.puml

    See also :need:`DD_SMM_EXECUTION_ERROR_EVENT_HANDLING`.

.. des_dec:: No error for kAlreadyInState and kInTransitionToSameState
    :id: DD_FGM_TREAT_SOME_STATECLIENT_ERRORS_AS_SUCCESSFUL_TRANSITION
    :status: accepted
    :relates_to: SC_STM_FGM

    Within the *StateMachine* approach the errors from :need:`SWS_EM_02281` (*kAlreadyInState* and *kInTransitionToSameState*) cannot
    be treated as *FunctionGroupState* transition errors. Otherwise transiting from one *StateMachineState* to another, where one or 
    more *ActionItems* are identical, would cause that the transition never succeeds.

    Since the platform solution is based on AUTOSAR 21-11 the following options could be considered.

    - Option 1: modify the existing StateClient::SetState (:need:`SWS_EM_02278`) 
        - The Execution Manager should no longer report the errors *kAlreadyInState* and *kInTransitionToSameState* and treat the request as successful.
        - Advantages:
            - no changes in :need:`SC_STM_FGM` needed
        - Disadvantages:
            - Deviation from AUTOSAR 21-11 
            - The State Management implementation is dependent on other function cluster changes.

    - Option 2: treat these two errors sent by Execution Manager as succeed transition 
        - Whenever :need:`SC_STM_FGM` receives *kAlreadyInState* or *kInTransitionToSameState* it still shall response to :need:`SC_STM_SMM` with EV_EH_SET_SM_STATE_SUCCESS
        - Advantages:
            - no change to AUTOSAR 21-11 APIs nor internal Execution Management behavior needed
            - implementation fully controlled by State Management development
        - Disadvantages:
            - :need:`SC_STM_FGM` needs to implement this special logic

    
    Final decision: option 2.

    For an example how the :need:`SC_STM_SMM` interacts with option 2 see please :ref:`here<stateclient_setstate_error_as_successful>`.