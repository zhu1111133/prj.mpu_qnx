.. _config_loader:

##########################
Config Loader
##########################

.. sw_comp::   Config Loader
    :id: SC_EXM_CFGLDR
    :status: accepted

Component responsible for requesting the ExM configuration information from a FlatBuffer binary file and to configure the Manifest Front End. 
The ConfigLoader sends queries for all the elements to be configured and receives the configuration which the Manifest Front End is then configured with.

    Data is retrieved:

        * Once at startup for the machine manifest (function groups, resource groups, …).
        * On demand at start request for each processes.

    Data stored includes:

        * Information about the startup configurations, specifically, the startup configuration name and the name of each state in which the configuration shall be used.

.. uml:: ./diagrams/sw_comp_configloader.puml

**Provided Interface:**
    * :cpp:class:`exm::cfgldr::IFlatBufferParser`
    * :cpp:class:`exm::cfgldr::IConfigLoaderDriver`
    * :cpp:class:`exm::cfgldr::IFunctionDependencies` implementation in: :ref:`ManifestFrontEnd<manifest_front_end>`

**Interfaced Class:**
    * :cpp:class:`exm::pdbp::IProcessDataBaseProvider` implementation in: :ref:`Process State Notifier<process_state_notifier>`

**Detailed Design**: 
    * :cpp:class:`exm::mfe::ManifestFrontEnd`
    * :cpp:class:`exm::cfgldr::ConfigLoader`
    * :cpp:class:`exm::cfgldr::ConfigGetter`
    * :cpp:class:`exm::cfgldr::FlatCfgUtils`

**The diagram below shows in a simplified form how ConfigLoader is involved in the interaction between the FlatBuffer and ManifestFrontEnd.**

.. uml:: ../../../../docs/software_analysis/diagrams/EM_Ucm_Interaction_Sequence.puml
    :scale: 50%

**State Transition diagram for Instance state**

.. uml:: diagrams/ClassStateTransitionDiagram-InstanceState.puml

**State Transition table for Instance state**

   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   ||                              ||                        ||                        ||                        ||                        |
   ||                              || **EMPTY**              || **INSTALLING**         || **INSTALLED**          || **PREVIOUSLY_REMOVED** |
   +===============================+=========================+=========================+=========================+=========================+
   || A1:                          ||                        ||                        ||                        ||                        |
   || Process generation           || INSTALLING             || No action (1)          || No action (1)          || No action (1)          |
   ||                              ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || A2:                          ||                        ||                        ||                        ||                        |
   || Process generation           || INSTALLING             || No action (1)          || No action (1)          || No action (1)          |
   || during reload                ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B1:                          ||                        ||                        ||                        ||                        |
   || Manifest read                || N.P.                   || INSTALLED              || N.P.                   || N.P.                   |
   ||                              ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B2:                          ||                        ||                        ||                        ||                        |
   || Manifest read on reload      || N.P.                   || INSTALLED              || N.P.                   || N.P.                   |
   ||                              ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B3:                          ||                        ||                        ||                        ||                        |
   || Manifest read failed         || N.P.                   || INSTALLING (2)         || N.P.                   || N.P.                   |
   ||                              ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B4:                          ||                        ||                        ||                        ||                        |
   || Manifest read failure        || N.P.                   || INSTALLING (2)         || N.P.                   || N.P.                   |
   || on reload                    ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C1:                          ||                        ||                        ||                        ||                        |
   || Process deletion             || N.P.                   || N.P.                   || PREVIOUSLY_REMOVED     || N.P.                   |
   || during reload                ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C2:                          ||                        ||                        ||                        ||                        |
   || Process deletion failure     || N.P.                   || N.P.                   || INSTALLED (2)          || N.P.                   |
   || during reload                ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C3:                          ||                        ||                        ||                        ||                        |
   || Updating process information || N.P.                   || N.P.                   || INSTALLING             || N.P.                   |
   || during reload                ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C4:                          ||                        ||                        ||                        ||                        |
   || Failed to update process     || N.P.                   || N.P.                   || INSTALLED (2)          || N.P.                   |
   || information during reload    ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || D1:                          ||                        ||                        ||                        ||                        |
   || Adding a deleted process     || N.P.                   || N.P.                   || N.P.                   || PREVIOUSLY_REMOVED (3) |
   || again by reloading it        ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+

   | The following are numbered (in parentheses) annotations.
   | 1.Referenced when another process creates an instance, but only new instances in the "EMPTY" state can be captured.
   | 2.If an error is detected, the status is not updated.
   | 3.After transitioning to "PREVIOUSLY_REMOVED", the instance will not be reused and will capture a new instance.





***************************
Design Decisions
***************************
.. des_dec:: Config Loader
   :id: DD_EXM_CFGLDR
   :status: accepted
   :relates_to: SC_EXM_CFGLDR

    Each configuration element present in the file (including process limit config) is retrieved by the :cpp:class:`exm::cfgldr::ConfigLoader` class 
    via the :cpp:class:`exm::cfgldr::FlatBufferUtils` driver, depending on the AUTOSAR version in use.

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
   