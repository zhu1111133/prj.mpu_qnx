



**************************
ConfigManager Interactions
**************************


.. des_dec:: ConfigManager Interactions
    :id: DD_STM_ECUCFG
    :status: accepted
    :relates_to: SC_STM_ECUCFG

    | This is how :need:`SC_STM_ECUCFG` and :need:`SC_STM_FGM` interact with each others.

    | Here is a static view:

    .. uml::

        component ECUCFG
        component FunctionGroupManager
        interface CIConfigManager
        FunctionGroupManager . CIConfigManager : uses
        CIConfigManager - ECUCFG

    |

    | Here is a dynamic view:

    .. uml::

        participant "FunctionGroupManager" order 1
        participant ":ECUCFG" order 2
        
        "FunctionGroupManager" -> ":ECUCFG": getFGDataInfoList()
        ":ECUCFG" --> "FunctionGroupManager": m_fgDataInfoList

    |

    | This is how :need:`SC_STM_ECUCFG` and :need:`SC_STM_EH` interact with each others.

    | Here is a static view:

    .. uml::

        component ECUCFG
        component EventHandler
        interface CIConfigManager
        EventHandler . CIConfigManager : uses
        CIConfigManager - ECUCFG

    |

    | Here is a dynamic view:

    .. uml::

        participant "EventHandler" order 1
        participant ":ECUCFG" order 2
        
        "EventHandler" -> ":ECUCFG": getFGDataInfoList()
        ":ECUCFG" --> "EventHandler": m_fgDataInfoList

    |

    | This is how :need:`SC_STM_ECUCFG`, :need:`SC_STM_EH`, :need:`SC_STM_FGM` and :need:`SC_PLUGIN_INTERFACE_RECOVERY_ACTION` interact with each others.
    
    The "PhmRecoverAction" or the "CFunctionGroupManagerProject" calls the "ErrorHandler".
    This "ErrorHandler" reads from the ECUCFG via CIConfigManager the action that depends on FG and
    execution error.
    If the action is not defined this is a bad configuration. In this case,
    this error must be reported and the function group is set to "Off" state.

    |

    | Here is a static view:

    .. uml::

        component ECUCFG
        component EH
        component PhmRecoverAction
        component CFunctionGroupManagerProject
        component StateClient
        component ErrorHandler
        interface CIEventHandler
        interface CIConfigManager
        ErrorHandler .up.> CIEventHandler : uses
        ErrorHandler .down.> CIConfigManager : uses
        PhmRecoverAction .left.> ErrorHandler : uses
        StateClient .right.> CFunctionGroupManagerProject :uses
        CFunctionGroupManagerProject .right.> ErrorHandler : uses
        EH -> FGM
        CIConfigManager - ECUCFG
        CIEventHandler - EH

    |

    | Here are the dynamic views:

    .. uml::

        participant "Phm" order 1
        participant "PhmRecoverAction" order 1
        participant "ErrorHandler" order 2
        participant ":EH" order 3 
        participant ":ECUCFG" order 4

        "Phm" -> "PhmRecoverAction" : RecoveryHandler(ExecutionErrorEvent)
        "PhmRecoverAction" -> "ErrorHandler"
        
        "ErrorHandler" -> ":ECUCFG": getFGRecoveryAction(ExecutionErrorEvent)
        "ErrorHandler" -> ":EH": acceptEvent(action)
        "ErrorHandler" -> "PhmRecoverAction"
    |

    .. uml::

        participant "StateClient" order 1
        participant "CFunctionGroupManagerProject" order 1
        participant "ErrorHandler" order 2
        participant ":EH" order 3 
        participant ":ECUCFG" order 4

        "StateClient" -> "StateClient" : CallBack(ExecutionErrorEvent)
        "StateClient" -> "CFunctionGroupManagerProject"
        "CFunctionGroupManagerProject" -> "ErrorHandler"
        
        "ErrorHandler" -> ":ECUCFG": getFGRecoveryAction(ExecutionErrorEvent)
        "ErrorHandler" -> ":EH": acceptEvent(action)
        "ErrorHandler" -> "CFunctionGroupManagerProject"
        "CFunctionGroupManagerProject" -> "StateClient"
    |

    .. verify:: ConfigManager Interaction VC
        :id: VC_DD_ECUCFG_INTERACTION
        :status: accepted

        | ``getFGDataInfoList`` Gets list of Function Group configurations
        | ``getFGRecoveryAction`` Gets specified recoveryaction from list of Function Group configurations
        ``m_fgDataInfoList`` List of FG data information

    |


