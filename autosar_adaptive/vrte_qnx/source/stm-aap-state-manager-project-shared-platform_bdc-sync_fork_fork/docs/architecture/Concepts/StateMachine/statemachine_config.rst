.. _state_machine_configuration_docu:

State Machines parent node
---------------------------

.. warning:: 
    All StateMachine manager related configuration items including

    * StateMachinesDefinitions
    * States
    * ActionItems
    * ActionItemLists
    * Lookup Tables
    
    should be considered as **safety relevant!**

The parent element of any State Machine configuration is the *StateManagementModuleInstantiation*, introduced in AUTOSAR 22-11.
Therefore the xAAP 21-11 solution is using the *GenericModuleInstantiation*.


.. warning::  
    Until the migration to AUTOSAR 23-11 is performed, the configuration using the xAAP State Management AR-21-11 is based on Admin-Data elements. 

.. code-block:: xml

    <AR-PACKAGE>
        <SHORT-NAME>Machines</SHORT-NAME>
        <ELEMENTS>
            <MACHINE>
                <SHORT-NAME>Adaptive_Machine</SHORT-NAME>
                <MODULE-INSTANTIATIONS>
                    <GENERIC-MODULE-INSTANTIATION>
                        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>     <!-- mandatory element (shortname mandatory for release r24-03) -->
                        <ADMIN-DATA>
                            <SDGS>
                                <SDG GID="xAAP">                            <!-- mandatory element -->
                                    <SDG-CAPTION>
                                        <SHORT-NAME>xAAP</SHORT-NAME>       <!-- needed by the tool only -->
                                    </SDG-CAPTION>
                                    <SDG GID="STM">                         <!-- mandatory element -->
                                        <SDG-CAPTION>
                                            <SHORT-NAME>STM</SHORT-NAME>    <!-- needed by the tool only -->
                                        </SDG-CAPTION>
                                        ...
                                        HERE COMES ALL THE STATE MACHINE CONFIGURATIONS
                                        ...
                                    </SDG>
                                </SDG>
                            </SDGS>
                        </ADMIN-DATA>
                    </GENERIC-MODULE-INSTANTIATION>
                </MODULE-INSTANTIATIONS>

..


State Machines
---------------

The *StateMachines* have to be modelled as child elements from the *StateMachineDefinitions* SDG element, which is a child element of the 
*GenericModuleInstantiation/xAAP/STM*.

.. warning:: In the AUTOSAR TPS specifications 23-11 the *StateMachine* and the *FunctionGroup* are both defined as *ModeDeclarationGroupPrototype*.

Based on AUTOSAR 23-11 the type of the *StateMachine* has to be defined as well: *Controller* or *Agent*.

.. code-block:: xml

    <SDG GID="STM">
        <SDG-CAPTION>
            <SHORT-NAME>STM</SHORT-NAME>
        </SDG-CAPTION>
        ...
        <SDG GID="StateMachineDefinitions">                         <!-- mandatory parent element -->
            <SDG-CAPTION>
                <SHORT-NAME>StateMachineDefinitions</SHORT-NAME>    <!-- needed by the tool only (unique name free to choose) -->
            </SDG-CAPTION>
            <SDG GID="StateMachineDefinition">                      <!-- mandatory parent element for a StateMachine -->
                <SDG-CAPTION>
                    <SHORT-NAME>SM_CORE</SHORT-NAME>                <!-- mandatory element: name of the StateMachine (has to be unique) -->
                </SDG-CAPTION>
                <SD GID="Functionality_Type">Controller</SD>        <!-- mandatory element -->
                ...
                HERE COMES THE STATE MACHINE "SM_CORE" CONFIGURATION
                ...
            </SDG>
            <SDG GID="StateMachineDefinition">                      <!-- mandatory parent element for another StateMachine -->
                <SDG-CAPTION>
                    <SHORT-NAME>SM_1</SHORT-NAME>                   <!-- mandatory element: name of the StateMachine (has to be unique) -->
                </SDG-CAPTION>
                <SD GID="Functionality_Type">Agent</SD>             <!-- mandatory element -->
                ...
                HERE COMES THE STATE MACHINE "SM_1" CONFIGURATION
                ...
            </SDG>
            ...
            AS MANY STATE-MACHINES AS NEEDED CAN BE MODELLED
            ...
        </SDG>
        ...
    </SDG>

..

State Machine States and Initial Mode
---------------------------------------

In the same manner that *FunctionGroups* aggregate *FunctionGroupStates*, *StateMachines* aggregate *StateMachineStates*. Those elements have to be
modelled as child elements from the respective *StateMachine*.

.. warning:: In the AUTOSAR TPS specifications 23-11 the *StateMachineState* and the *FunctionGroupState* are both defined as *ModeDeclaration*.

The *StateMachineStates* from a *StateMachine* shall be modelled under the respective *StateMachine* SDG element.
All *StateMachineStates* with defined roles by AUTOSAR 23-11, like initial mode, final state, VerifyUpdate, ..., have to be modelled as well 
under the respective *StateMachine* SDG element.

.. warning:: The Strings entered in e.g. *InitialMode*, "FinalMode", etc. have to match with one of the *StateMachineStates* from the *StateMachine*. No validation check will be done.

.. code-block:: xml

    <SDG GID="StateMachineDefinition">
        <SDG-CAPTION>
            <SHORT-NAME>SM_CORE</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="InitialMode">S_Basic</SD>                  <!-- mandatory element SWS_SM_EXT_CONSTR_00007 -->
        <SD GID="FinalMode">S_Full</SD>                     <!-- mandatory element SWS_SM_EXT_CONSTR_00008 -->
        <SD GID="PrepareUpdate">S_PrepareUpdate</SD>        <!-- mandatory element SWS_SM_EXT_CONSTR_00002 -->
        <SD GID="PrepareRollback">S_PrepareRollback</SD>    <!-- mandatory element SWS_SM_EXT_CONSTR_00004 -->
        <SD GID="VerifyUpdate">S_VerifyUpdate</SD>          <!-- mandatory element SWS_SM_EXT_CONSTR_00003 -->
        <SD GID="AfterUpdate">S_Shutdown</SD>               <!-- mandatory element only for type Controller SWS_SM_EXT_CONSTR_00001 -->
        <SD GID="ContinueUpdate">S_Shutdown</SD>            <!-- mandatory element only for type Controller SWS_SM_EXT_CONSTR_00006 -->
        <SD GID="RestartState">S_Shutdown</SD>              <!-- mandatory element only for type Controller SWS_SM_EXT_CONSTR_00005 -->
        <SDG GID="States">                                  <!-- mandatory element -->
            <SDG-CAPTION>
                <SHORT-NAME>States</SHORT-NAME>             <!-- needed by the tool only -->
            </SDG-CAPTION>
            <SDG GID="state">                               <!-- mandatory element -->
                <SDG-CAPTION>
                    <SHORT-NAME>S_Basic</SHORT-NAME>        <!-- mandatory element: StateMachineState's name -->
                </SDG-CAPTION>
            </SDG>
            <SDG GID="state">                               <!-- mandatory element -->
                <SDG-CAPTION>
                    <SHORT-NAME>S_Full</SHORT-NAME>         <!-- mandatory element: StateMachineState's name -->
                </SDG-CAPTION>
            </SDG>
            ...
            AS MANY STATE-MACHINES-STATES AS NEEDED CAN BE MODELLED
            ...
        </SDG>
    </SDG>
    ...
    AS MANY STATE-MACHINES WITH THEIR STATE-MACHINE-STATES AS NEEDED CAN BE MODELLED
    ...

..


ActionItems and ActionItemLists
--------------------------------

The *ActionItems* and the *ActionItemLists* are based in the same principles as defined by AUTOSAR 23-11. 
See "Specification of Manifest AUTOSAR AP R23-11" chapter 10.14.5 for detailed information.

.. warning:: the values entered as ActionItems are written as plain text. No validation is done between the entered strings and their referenced element.

The supported *ActionItems* are as per AUTOSAR 23-11:

- State Machine State Machine Action Item. See :need:`TPS_MANI_01388`.
- Sync Action Item. See :need:`TPS_MANI_01389`.
- Function Group Action Item. See :need:`TPS_MANI_01390`.
- Network Management Action Item. See :need:`TPS_MANI_01443`
- Sleep Action Item. See :need:`TPS_MANI_01445`

The *ActionItemList* elements have to be modelled as child elements from the Admin-Data SDG *ActionItemLists*, as part of the *GenericModuleInstantiation*. Sibling element to the *StateMachineDefinitions*.

.. code-block:: xml

    <SDG GID="STM">
        <SDG-CAPTION>
            <SHORT-NAME>STM</SHORT-NAME>
        </SDG-CAPTION>
        ...
        <SDG GID="ActionItemLists">                             <!-- mandatory parent element -->
            <SDG-CAPTION>
                <SHORT-NAME>ActionItemLists</SHORT-NAME>        <!-- needed by the tool only -->
            </SDG-CAPTION>
            <SDG GID="ActionItemList">                          <!-- mandatory element -->
                <SDG-CAPTION>
                    <SHORT-NAME>ActionItemList_0</SHORT-NAME>   <!-- needed by the tool only (unique name free to choose) -->
                </SDG-CAPTION>
                <SDG GID="actionItem">                          <!-- mandatory element -->
                    <SDG-CAPTION>
                        <SHORT-NAME>actionItem_0</SHORT-NAME>   <!-- needed by the tool only (unique name free to choose) -->
                    </SDG-CAPTION>
                    <SD GID="value">Agent1/Start</SD>           <!-- ---- StateMachineState example -->
                </SDG>
                <SDG GID="actionItem">                          <!-- mandatory element -->
                    <SDG-CAPTION>
                        <SHORT-NAME>actionItem_1</SHORT-NAME>   <!-- needed by the tool only (unique name free to choose) -->
                    </SDG-CAPTION>
                    <SD GID="value">MachineFG/Startup</SD>      <!-- ---- FunctionGroupState example -->
                </SDG>
                ...
            </SDG>
            <SDG GID="ActionItemList">                          <!-- mandatory element -->
                <SDG-CAPTION>
                    <SHORT-NAME>ActionItemList_1</SHORT-NAME>   <!-- needed by the tool only (unique name free to choose) -->
                </SDG-CAPTION>
                ...
            </SDG>
            ...
            AS MANY ACTION-ITEM-LISTS AS NEEDED CAN BE MODELLED
            ...
        </SDG>
        ...
    </SDG>
          
..


Mapping ActionItemList with StateMachineState
-----------------------------------------------

Based on AUTOSAR 23-11 the *ActionItemList* shall reference the affected *StateMachineState*. This is done with the SD element *affectedState*.

.. note:: The configuration of the *StateMachine*, its *StateMachineStates* and the *StateMachineState*'s *ActionItemList* is now completed.

.. code-block:: xml

    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_0</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_CORE/S_Basic</SD>        <!-- mandatory element -->
        ...
    </SDG>

..


State Machine State transitions - Lookup Table
-----------------------------------------------

Once the *StateMachine* and its *StateMachineStates* are modelled, the allowed state transitions between the *StateMachineStates* have to be 
configured as well. 

The configuration is done as a *Lookup table* based in the AUTOSAR TPS Specifications 23-11.

The state transitions shall be configured under the SDG parent element *LookupTable*, which is a child element from a *StateMachineDefinition*
and therefore sibling to *States*.

The *TransitionRequestTable* as well as the *ErrorRecoveryTable* are modelled under the *Lookup table* as shown in the example below.

.. code-block:: xml

    <SDG GID="StateMachineDefinition">
        <SDG-CAPTION>
            <SHORT-NAME>S_CORE</SHORT-NAME>
        </SDG-CAPTION>
        ...
        <SDG GID="LookupTable">                             <!-- mandatory element -->
            <SDG-CAPTION>
                <SHORT-NAME>LookupTable</SHORT-NAME>        <!-- needed by the tool only -->
            </SDG-CAPTION>
            <SDG GID="transition">                          <!-- mandatory element for each row in the TransitionRequestTable -->
                <SDG-CAPTION>
                    <SHORT-NAME>transition_0</SHORT-NAME>   <!-- needed by the tool only (unique name) -->
                </SDG-CAPTION>
                <SD GID="trigger">1000</SD>                                                     <!-- mandatory element -->
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Basic</SD>    <!-- mandatory element -->
                <SD GID="StateManagementRequestRule_nextState">S_Full</SD>                      <!-- mandatory element -->
            </SDG>
            <SDG GID="transition">
                <SDG-CAPTION>
                    <SHORT-NAME>transition_1</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">2000.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Full</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Basic</SD>
            </SDG>
            ...
            AS MANY TRANSITIONS AS NEEDED CAN BE MODELLED
            ...
            <SDG GID="errorHandler">                                                <!-- mandatory element for each row in the ErrorRecoveryTable -->
                <SDG-CAPTION>
                    <SHORT-NAME>errorHandler0</SHORT-NAME>                          <!-- needed by the tool only (unique name) -->
                </SDG-CAPTION>
                <SD GID="trigger">1023</SD>                                         <!-- mandatory element (in the role of ExecutionError) -->
                <SD GID="StateManagementRequestError_nextState">S_Recovery</SD>     <!-- mandatory element -->
            </SDG>
            <SDG GID="errorHandler">
                <SDG-CAPTION>
                    <SHORT-NAME>errorHandler1</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">ANY</SD>                                          <!-- mandatory element -->
                <SD GID="StateManagementRequestError_nextState">S_ForceRestart</SD>
            </SDG>
            ...
            AS MANY ERROR RECOVERY TRANSITIONS AS NEEDED CAN BE MODELLED
            ...
        </SDG>
    </SDG>
          
..


StateMachine to StateMachineService and TriggerOut instances mapping
---------------------------------------------------------------------

The *StateMachineService*, *TriggerOut_StateMachine* and *TriggerOut_FunctionGroup* service interfaces follows the AUTOSAR 23-11 specifications. 
The only additional configuration to be added is the mapping between the *StateMachine* and a specific *ServiceInstance*.

The AUTOSAR modelling for the following elements shall be done as defined in AUTOSAR 23-11:
- ServiceInterface design
- SOMEIP deployment of the ServiceInterface (here each ServiceInstance gets its unique InstanceID).

.. note:: The service deployment elements are very important, since only at this level, the ServiceInstance ID can be given.

Once the *ProvidedSomeipServiceInstance* is modelled, then it has to be mapped to the *StateMachine*.

Example for the *StateMachineService* design and deployment.

.. uml:: diagrams/component/mapping_instance_sm.puml

Please see detailed information here:

- for StateMachineService see :ref:`here<state_machine_service_concept>`.
- for TriggerOut_StateMachine see :ref:`here<triggerout_state_machine_notification_concept>`.
- for TriggerOut_FunctionGroup see :ref:`here<triggerout_functiongroup_notification_concept>`.


Configuration example for 2 StateMachines
------------------------------------------

.. toctree::
    :maxdepth: 1

    fgm_config_example.rst