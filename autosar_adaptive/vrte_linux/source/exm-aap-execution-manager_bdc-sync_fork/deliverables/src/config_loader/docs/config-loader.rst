##########################
Config Loader
##########################

.. sw_comp::   Config Loader
    :id: SC_EXM_CFGLDR
    :status: accepted

.. uml:: diagrams/ClassDiagram-config_loader.puml

**Detailed Design**: :cpp:class:`exm::cfgldr::ConfigLoader`

***************************
Design Decisions
***************************
.. des_dec:: Config Loader
   :id: DD_EXM_CFGLDR
   :status: accepted
   :relates_to: SC_EXM_CFGLDR

    Component responsible for requesting the ExM configuration information from ECUCFG or FlatBuffer binary file. 
    Each configuration element present in the file (including process limit config) is retrieved by the :cpp:class:`exm::cfgldr::ConfigLoader` class 
    via the :cpp:class:`exm::cfgldr::EcuCfgUtils`, or :cpp:class:`exm::cfgldr::FlatBufferUtils` driver, depending on the AUTOSAR version in use.

    Data is retrieved:

        * Once at startup for the machine manifest (function groups, resource groups, …).
        * On demand at start request for each processes.

    Data stored includes:

        * Information about the startup configurations, specifically, the startup configuration name and the name of each state in which the configuration shall be used.

    .. uml:: diagrams/class_diagram_config-loader_simplified.puml


***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_CFGLDR" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_CFGLDR" in tests
    :style: table
    :columns: id;status
   