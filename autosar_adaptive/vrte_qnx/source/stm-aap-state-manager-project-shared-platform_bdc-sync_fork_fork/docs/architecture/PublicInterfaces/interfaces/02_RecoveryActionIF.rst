##################################
InterfacePlugin RecoveryAction
##################################

.. sw_comp:: Interface_RecoveryAction
    :id: SC_PLUGIN_INTERFACE_RECOVERY_ACTION
    :status: accepted

    This component instantiates an interface towards PlatformHealthManagement. It forwards 
    requests of PHM as an event towards the passed FunctionGroup to switch it to a recovery state via a StateMachineState transition.

    .. uml::

        component Interface_RecoveryAction
        interface  PHMRecoveryaction
        Interface_RecoveryAction . PHMRecoveryaction : RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError, ara::phm::TypeOfSupervision supervision)

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::eh::CPhmRecoveryActionPlugin`

.. des_dec:: Interface_RecoveryAction interaction with StateMachines
    :id: DD_PLUGIN_INTERFACE_RECOVERY_ACTION_INTERACTION_WITH_STATEMACHINES
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_RECOVERY_ACTION

    This is how :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION` and ara::phm::PhmRecoveryAction interact.

    The problem addressed with this interface is: how STM gets to know that something went wrong on process level. ARA21-11 defines two ways 
    how STM is informed. 
    Beside the :need:`SC_STM_FGM` is informed via GetExecutionError API, STM can be informed as well via :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION`. 

    ARA21-11 therefore has defined that STM offers an interface :need:`PUB_ARA_STM_RECOVERYHANDLER` which is implemented as :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION`.

    Within the *StateMachine* approach the recovery actions are done always at *StateMachine* level. This means,
    that any recovery action is based on configured *Error-Tables* defining the *StateMachineState* to transit
    based on an given *ErrorCode*.

    The *RecoveryAction* plugin receives the *ExecutionErrorEvent* via the PHM API, which contains the information about which 
    *FunctionGroup* is currently in an *Undefined State*, as well as the *ExecutionError*, but it has no information about
    which *StateMachine* contains the affected *FunctionGroup*. This information is available only in the :need:`SC_STM_SMM`.

    Design discussion about interaction with Configuration and :need:`SC_STM_SMM` in order to request the configured RecoveryAction-FunctionGroup state change.

    **Option 1**

    - on reception of a recovery action notification transparently create an event and forward this to :need:`SC_STM_SMM`. Let :need:`SC_STM_SMM` be aware of the configured recovery actions and perform the recovery StateMachineState.
    - Advantages
        - :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION` will be very small and easy to maintain.
    - Disadvantage
        - no real disadvantage(s) known.

    **Option 2**

    - Let :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION` read the configured recovery actions and derive the corresponding event in order to send 
    to :need:`SC_STM_SMM` the specific *StateMachineState* transition needed.

    - Advantages
        - :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION` can handle the recovery actions at StateMachine level.
    - Disadvantage
        - :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION` needs to act as :need:`SC_STM_SMM` since much more information about the *StateMachines* and its *ErrorRecoveryTables* have to be parsed by this plugin as well.

    **Decision**

    From the point of view of a clear responsibility and maintainability of :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION` **Option 1** is preferred and therefore realized.


    Therefore events with the complete content from the *ExecutionErrorEvent* are needed, so that the :need:`SC_STM_SMM`
    can process the information and identify the affected *StateMachine* and its *Error-Table*.

    **Events**

    - EV_EH_SET_SM_EXEC_ERROR_EVENT;<FunctionGroup name>;<ExecutionError>
    - EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS;<FunctionGroup name>;<ExecutionError>
    - EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED;<FunctionGroup name>;<ExecutionError>

    **Static view**

    .. uml::

        package PHM {
            component [phm-recovery-lib]
            interface  PHMRecoveryaction
        }
        package STM {
            component ECUCfg
            component Interface_RecoveryAction
            component EH
            component SMM
        }
        PHMRecoveryaction . Interface_RecoveryAction : RecoveryHandler()
        [phm-recovery-lib] - PHMRecoveryaction
        
        Interface_RecoveryAction . EH : acceptEvent
        EH . SMM : handleEvent
        SMM .. ECUCfg :get StateMachineState


    **Dynamic view**

    .. uml:: ../../Concepts/StateMachineAr/diagrams/sequence/smm_recoveryaction.puml

    See also :need:`DD_SMM_EXECUTION_ERROR_EVENT_HANDLING`.
