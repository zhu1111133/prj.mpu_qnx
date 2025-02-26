*************
ConfigManager
*************

.. sw_comp:: ConfigManager
    :id: SC_STM_ECUCFG
    :status: accepted
    
    

        | This component is used to load and reload the STM specific configuration items from the ECUCFG file. These information contain amongst others the SWCL-, FunctionGroup- and FunctionGroup state information.

        | At "Machine Startup" phase the ConfigManager is triggered by its constructor to load the configuration data for the first time.

        | In case of an ongoing Application Update, STM receives a trigger via its UpdateRequest interface and the ConfigManager is triggered to reparse the updated configuration data information from ECUCFG file.
    
        | The sequence diagram in Startup state is shown below:

        .. uml:: 

            group Machine Startup session
            participant "main" order 1
            participant ":ECUCFG" order 2

            "main" -> ":ECUCFG": Create object
            ":ECUCFG" -> ":ECUCFG": loadDataFromEcuCfg()

        |

        | The sequence diagram in Verify Update state is shown below:

        .. uml:: 

            group First Verify session
            participant "UpdateRequestIF" order 1
            participant ":ECUCFG" order 2

            "UpdateRequestIF" -> ":ECUCFG": reloadEcuCfg()
            ":ECUCFG" --> "UpdateRequestIF"
            end

        |

        The class CIConfigManager is the interface of ConfigManager:

        | **Detailed Design**: :cpp:class:`bosch::vrte::stm::ecucfg::CIConfigManager`

        Class CConfigManager will inherit from class CIConfigManager:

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
    
    The "PhmRecoverAction" or the "CFunctionGroupManagerProject" sends the ExecutionErrorEvent to :need:`SC_STM_SMM`.
    The :need:`SC_STM_SMM` reads from the ECUCFG via CIConfigManager the action that depends on FG and
    execution error and affects a StateMachine.
    If the action is not defined, then ANY applies [SWS_SM_CONSTR_00014].

    |

    | Here is a static view:

    .. uml::

        component ECUCFG
        component PhmRecoverAction
        component CFunctionGroupManagerProject
        component StateClient
        component SMM
        interface CIConfigManager
        SMM .down.> CIConfigManager : uses
        PhmRecoverAction .left.> SMM : informs
        StateClient .right.> CFunctionGroupManagerProject :uses
        CFunctionGroupManagerProject .right.> SMM : informs
        SMM -up.> "FGM, NM" : request changes
        CIConfigManager - ECUCFG

    |

    | Here are the dynamic views:

    .. uml::

        participant "Phm" order 1
        participant "PhmRecoverAction" order 1
        participant "SMM" order 2
        participant ":ECUCFG" order 3
        participant "FGM, NM" as swcomps order 4 

        "Phm" -> "PhmRecoverAction" : RecoveryHandler(ExecutionErrorEvent)
        "PhmRecoverAction" -> "SMM"
        
        "SMM" <-> ":ECUCFG": get ErrorRecoveryTable
        "SMM" -> swcomps: perform action(s)
    |

    .. uml::

        participant "StateClient" order 1
        participant "CFunctionGroupManagerProject" order 1
        participant "SMM" order 2
        participant ":ECUCFG" order 3
        participant "FGM, NM" as swcomps order 4

        "StateClient" -> "StateClient" : CallBack(ExecutionErrorEvent) OR\n GetExecuionError()
        "StateClient" -> "CFunctionGroupManagerProject"
        "CFunctionGroupManagerProject" -> "SMM"
        
        "SMM" -> ":ECUCFG": get ErrorRecoveryTable
        "SMM" -> swcomps: perform action(s)
    |
 
    