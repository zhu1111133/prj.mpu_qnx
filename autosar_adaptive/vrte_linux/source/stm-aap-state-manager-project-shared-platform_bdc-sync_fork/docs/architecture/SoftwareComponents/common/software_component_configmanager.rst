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

        | The sequence diagram in Stop Update state is shown below:

        .. uml:: 

            group Previous session was Prepare Update or Prepare Rollback
            participant "UpdateRequestIF" order 1
            participant ":ECUCFG" order 2

            "UpdateRequestIF" -> ":ECUCFG": reloadEcuCfg()
            ":ECUCFG" --> "UpdateRequestIF"
            end

        | 

        The class CIConfigManager is the interface of ConfigManager:

        | **Detailed Design**: :cpp:class:`bosch::vrte::stm::ecucfg::CIConfigManager`

        Class CConfigManager will inherit from class CIConfigManager:

        **Detailed Design**

        * follow this :ref:`link<common_detailed_design-reference-label>`

.