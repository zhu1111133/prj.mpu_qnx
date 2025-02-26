##################################
InterfacePlugin RecoveryAction
##################################

.. sw_comp:: Interface_RecoveryAction
    :id: SC_PLUGIN_INTERFACE_RECOVERY_ACTION
    :status: accepted
    :relates_to:  SC_STM_ECUCFG

    This component instantiates an interface towards PlatformHealthManagement. It forwards 
    requests of PHM as an event towards the passed FunctionGroup to switch it to a recovery state.

    .. uml::

        component Interface_RecoveryAction
        interface  PHMRecoveryaction
        Interface_RecoveryAction . PHMRecoveryaction : RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError, ara::phm::TypeOfSupervision supervision)

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::eh::CPhmRecoveryActionPlugin`

.. des_dec:: Interface_RecoveryAction Interactions
    :id: DD_PLUGIN_INTERFACE_RECOVERY_ACTION_INTERACTION
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_RECOVERY_ACTION

    This is how :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION` and ara::phm::PhmRecoveryAction interact.

    Here is a static view:

    .. uml::

        package PHM {
            component [phm-recovery-lib]
            interface  PHMRecoveyaction
        }
        package STM {
            component ECUCfg
            component Interface_RecoveryAction
            component EH
            component FG
        }
        PHMRecoveyaction . Interface_RecoveryAction : RecoveryHandler()
        [phm-recovery-lib] - PHMRecoveyaction
        Interface_RecoveryAction .. ECUCfg :getFGInfo
        Interface_RecoveryAction . EH : acceptEvent
        EH . FG : handleEvent

    
    Here is a dynamic view:

    .. uml::

        box PHM
            participant "phm-recovery-lib"
        end box
        box STM
            participant ECUCFG
            participant Interface_RecoveryAction
            participant EH
            participant FGM
            participant FG
            participant FSM
            participant StateClient
        end box
        box EXM
            participant EXM
        end box

        "phm-recovery-lib" -> Interface_RecoveryAction: RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,\n ara::phm::TypeOfSupervision supervision)
        Interface_RecoveryAction --> ECUCFG : fallbackstate=getFGInfo()

        Interface_RecoveryAction -> EH: acceptEvent(EV_EH_SET_FG_STATE,\n executionError.functionGroup.token.short_name\n + FUNCTION_GROUP_STATE_ADD_DELIMITER + fallbackstate)
        EH -> FGM : acceptEvent(EV_EH_SET_FG_STATE,\n executionError.functionGroup.token.short_name\n + FUNCTION_GROUP_STATE_ADD_DELIMITER + fallbackstate)
        FGM -> FG : EV_EH_SET_FG_STATE, fallbackstate
        FG -> FSM : EV_EH_SET_FG_STATE, fallbackstate
        FSM -> StateClient : setState(executionError.functionGroup.token.short_name, fallbackstate)
        StateClient -> EXM : setState(executionError.functionGroup.token.short_name, fallbackstate)

External view

.. uml:: ../../SequenceDiagrams/external/10_phm_recoveryaction_handler.puml   