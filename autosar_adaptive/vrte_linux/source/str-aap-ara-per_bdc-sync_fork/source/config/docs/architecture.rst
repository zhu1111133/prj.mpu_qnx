######
Config
######

.. sw_comp:: SW component Config
   :id: SC_PER_CONFIG
   :status: accepted

   Contains the functionality to read the configuration from FlatCfg library and expose it in a simplified way to clients.
   Configuration for persistency is aligned to the quite complex Autosar meta-model. In order to provide easy and efficient access to all configuration elements, 
   an abstraction level was implemented in SW Component Config.

   **Detailed Design**: :doc:`detailed_design`

*****************
Design  Decisions
*****************

.. des_dec:: Load the configuration during initialization.
   :id: DD_CFG_LOAD_DURING_INIT
   :status: accepted
   :relates_to: SC_PER_CONFIG

   Adaptive application is initializing all related modules with call of ara::core::Initialize(). Reading of configuration is done in this stage.
   For each configured storage (Port linked to the process) separate configuration element is created. This element is accessible through the port shortname.
   
   .. uml::
        
      participant AdaptiveApplication
      participant Persistency
      participant "Config" as Configuration #99FF99
      participant "FlatCfg Library" as FlatCfgLib

      AdaptiveApplication -> Persistency: ara::core::Initialize()
      Persistency -> Configuration: create configuration
      Configuration -> FlatCfgLib: extract all data from FlatCfg
      FlatCfgLib --> Configuration: done
      Configuration -> Configuration: build configuration data model


.. des_dec:: Provide convenient interface to obtain configuration.
    :id: DD_CFG_PROVIDE_CONVENIENT_IFACE
    :status: accepted
    :relates_to: SC_PER_CONFIG

    Internal "consumer" of configuration shall have convenient interface to obtain all configuration element. This is achieved by:
    
    * Make the configuration available to all potential internal clients using singleton design pattern.
    * Precedence of the deployment time configuration is implemented completely transparent to client(s). 

    .. uml::

        component FileStorage
        component KeyValueStorage
        component UpdateInstall
        component Config #99FF99
            
        interface Cfg
        FileStorage .down. Cfg : uses
        KeyValueStorage .down. Cfg : uses
        UpdateInstall .down. Cfg : uses
        Cfg -down- Config

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_CONFIG" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_CONFIG" in tests
   :style: table
   :columns: id;status
