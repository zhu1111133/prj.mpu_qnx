State Machines parent node
---------------------------

The parent element of any State Machine configuration is the *StateManagementModuleInstantiation*, introduced in AUTOSAR 22-11.
Therefore the XAAP 21-11 solution is using the *GenericModuleInstantiation*.

The rest of the configuration is done as Admin-Data based on the AUTOSAR 22-11 element names.

.. code-block:: xml

    <AR-PACKAGE>
        <SHORT-NAME>Machines</SHORT-NAME>
        <ELEMENTS>
            <MACHINE>
                <SHORT-NAME>Adaptive_Machine</SHORT-NAME>
                <MODULE-INSTANTIATIONS>
                    <GENERIC-MODULE-INSTANTIATION>
                        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
                        <ADMIN-DATA>
                            ...
                            HERE COMES ALL THE STATE MACHINE CONFIGURATIONS
                            ...
                        </ADMIN-DATA>

..

ActionItems and ActionItemLists
--------------------------------

The *ActionItems* and the *ActionItemLists* are based in the same principles as defined by AUTOSAR 22-11. 
See "Specification of Manifest AUTOSAR AP R22-11" chapter 10.14.5 for detailed information.

Until the migration to AUTOSAR 22-11 is performed, the configuration using the XAAP State Management AR-21-11 is based on Admin-Data elements. 

.. note:: Referencing to *FunctionGroupStates* and *StateMachineStates* is not possible using Admin-Data, therefore their names have to be entered manually as Strings.

.. warning:: the names in the Admin-Data have to match with the SHORT-NAMEs defined for the *FunctionGroup* and *FunctionGroupStates*. No validation check will be done.

The supported *ActionItems* are

- State Machine State Machine Action Item. See :need:`TPS_MANI_01388`.
- Sync Action Item. See :need:`TPS_MANI_01389`.
- Function Group Action Item. See :need:`TPS_MANI_01390`.

The *ActionItemList* elements have to be modelled as child elements from the Admin-Data SDG *ActionItemLists*, as part of the *GenericModuleInstantiation*. 

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            ...
            <SDG GID="ActionItemLists">         <!-- ---------------------------------------- Mandatory parent element -->
                <SDG GID="actionItemList_1">        <!-- ------------------------------------ ActionItemList with unique name -->
                    <SD GID="modeDeclarationGroupReference">MachineFG/Startup</SD>  <!-- ---- FunctionGroupState example -->
                    <SD GID="modeDeclarationGroupReference">SYNC</SD>   <!-- ---------------- SYNCH example -->
                    ...
                </SDG>
                <SDG GID="actionItemList_4">        <!-- ------------------------------------ other ActionItemList with unique name -->
                    <SD GID="modeDeclarationGroupReference">DefaultFG/On</SD>
                    <SD GID="modeDeclarationGroupReference">UpdateFG/On</SD>          <!-- -- StateMachineState example -->
                    ...
                </SDG>
                ...
                AS MANY ACTION-ITEM-LISTS AS NEEDED CAN BE MODELLED
                ...
            </SDG>
            ...
        </ADMIN-DATA>
          
..


State Machines
---------------

Until the migration to AUTOSAR 22-11 is performed, the configuration using the XAAP State Management AR-21-11 is based on Admin-Data elements. 

The *StateMachines* have to be modelled as child elements from the *StateMachineDefinitions* SDG element, which is a child element of the 
*GenericModuleInstantiation*.

.. warning:: In the AUTOSAR TPS specifications 22-11 the *StateMachine* and the *FunctionGroup* are both defined as *ModeDeclarationGroup*.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            ...
            <SDG GID="StateMachineDefinitions">   <!-- -------------------------- Mandatory parent element -->
                <SDG GID="SM_CORE">               <!-- -------------------------- One StateMachine with name "SM_CORE" -->
                    ...
                    HERE COMES THE STATE MACHINE "SM_CORE" CONFIGURATION
                    ...
                </SDG>
                <SDG GID="SM_1">                  <!-- -------------------------- Another StateMachine with name ""SM_1 -->
                    ..
                    HERE COMES THE STATE MACHINE "SM_1" CONFIGURATION
                    ...
                </SDG>
                ...
                AS MANY STATE-MACHINES AS NEEDED CAN BE MODELLED
                ...
            </SDG>
            ...
        </ADMIN-DATA>

..

State Machine States and Initial Mode
---------------------------------------

In the same manner that *FunctionGroups* aggreate *FunctionGroupStates*, *StateMachines* aggreate *StateMachineStates*. Those elements have to be
modelled as child elements from the respective *StateMachine*.

.. warning:: In the AUTOSAR TPS specifications 22-11 the *StateMachineState* and the *FunctionGroupState* are both defined as *ModeDeclaration*.

The *StateMachineStates* from a *StateMachine* shall be modelled under the parent SDG element *StateMachineStateDefinitions*.
The default *StateMachineState* shall be defined under the parent SDG element *InitialMode*.

.. warning:: The String entered in the *InitialMode* has to match with one of the *StateMachineStates* from the *StateMachine*. No validation check will be done.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            ...
            <SDG GID="StateMachineDefinitions">
                <SDG GID="SM_CORE">
                    ...
                    <SDG GID="StateMachineStateDefinitions">  <!-- -------------- Mandatory parent element -->
                        <SD GID="">S_SM_CORE_Basic</SD>       <!-- -------------- One StateMachineState with name "S_SM_CORE_Basic" -->
                        <SD GID="">S_SM_CORE_Full</SD>
                        ...
                    </SDG>
                    <SDG GID="InitialMode">         <!-- ------------------------ Mandatory parent element -->
                        <SD GID="">S_SM_CORE_Basic</SD>       <!-- -------------- Default StateMachineState -->
                    </SDG>
                    ...
                </SDG>
                <SDG GID="SM_1">                  <!-- -------------------------- Another StateMachine with name S_SM_CORE_Basic -->
                    ...
                    <SDG GID="StateMachineStateDefinitions">  <!-- -------------- Mandatory parent element -->
                        <SD GID="">S_SM_1_Off</SD>
                        <SD GID="">S_SM_1_On</SD>
                        ...
                    </SDG>
                    <SDG GID="InitialMode">          <!-- ----------------------- Mandatory parent element -->
                        <SD GID="">S_SM_1_Off</SD>
                    </SDG>
                    ...
                </SDG>
                ...
                AS MANY STATE-MACHINES AS NEEDED CAN BE MODELLED
                ...
            </SDG>
            ...
        </ADMIN-DATA>

..

Mapping ActionItemList with StateMachineState
-----------------------------------------------

Based on AUTOSAR 22-11 the *ActionItemList* shall reference the affected *StateMachineState*. This is done with the SD element *affectedState*.

.. note:: The configuration of the *StateMachine*, its *StateMachineStates* and the *StateMachineState*'s *ActionItemList* is now completed.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            ...
            <SDG GID="ActionItemLists">
                <SDG GID="actionItemList_1">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Startup</SD>
                    <SD GID="modeDeclarationGroupReference">SYNC</SD>
                    ...
                    <SD GID="affectedState">SM_CORE/S_SM_CORE_Basic</SD>    <!-- ---- Reference to a StateMachineState -->
                </SDG>
                <SDG GID="actionItemList_4">
                    <SD GID="modeDeclarationGroupReference">DefaultFG/On</SD>
                    <SD GID="modeDeclarationGroupReference">UpdateFG/On</SD>
                    ...
                    <SD GID="affectedState">SM_1/S_SM_1_On</SD>             <!-- ---- Reference to a StateMachineState -->
                </SDG>
                ...
                AS MANY ACTION-ITEM-LISTS AS NEEDED CAN BE MODELLED
                ...
            </SDG>
            ...
        </ADMIN-DATA>
          
..


State Machine State transitions - Lookup Table
-----------------------------------------------

Once the *StateMachine* and its *StateMachineStates* are modelled, the allowed state transitions between the *StateMachineStates* have to be configurred
as well. 

The configuration is done as a *Lookup table* based in the AUTOSAR TPS Specifications 22-11.

The state transitions shall be configured under the SDG parent element *LookupTable*, which is a child element from *StateMachine*.

The *trigger* must be the SDG element, and its child SD elements define *assumedCurrentState* and *nextState*. 

.. note:: In case that the trigger is an error, only the *nextState* shall be configured.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            ...
            <SDG GID="StateMachineDefinitions">
                <SDG GID="SM_CORE">             <!-- ------------------------------------------------------------------- One StateMachine with name "SM_CORE" -->
                    <SDG GID="LookupTable">           <!-- ------------------------------------------------------------- Mandatory parent element -->
                        <SDG GID="ev_S_SM_CORE_Full">     <!-- --------------------------------------------------------- Trigger -->
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_SM_CORE_Basic</SD>    <!-- Current StateMachineState -->
                            <SD GID="StateManagementRequestRule.nextState">S_SM_CORE_Full</SD>  <!-- ------------------- Next StateMachineState -->
                        </SDG>
                        <SDG GID="Error_0">             <!-- ----------------------------------------------------------- Trigger -->
                            <SD GID="StateManagementRequestRule.nextState">S_SM_CORE_ShutDown</SD>   <!-- -------------- Next StateMachineState -->
                        </SDG>
                        ...
                        MORE STATE TRANSITIONS CAN BE ADDED
                        ...
                    </SDG>
                    ...
                </SDG>
                <SDG GID="SM_1">            <!-- ----------------------------------------------------------------------- Another StateMachine with name S_SM_CORE_Basic -->
                    <SDG GID="LookupTable">     <!-- ------------------------------------------------------------------- Mandatory parent element -->
                        <SDG GID="ev_S_SM_1_Off">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_SM_1_On</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_SM_1_Off</SD>
                        </SDG>
                        <SDG GID="Error_1">
                            <SD GID="StateManagementRequestRule.nextState">S_SM_CORE_ShutDown</SD>
                        </SDG>
                        ...
                        MORE STATE TRANSITIONS CAN BE ADDED
                        ...
                    </SDG>
                    ...
                </SDG>
                ...
                AS MANY STATE-MACHINES AS NEEDED CAN BE MODELLED
                ...
            </SDG>
          
..


State Machine types
--------------------

As already stated the XAAP State Management solution provides the possibility to configure state machines at three different levels

- FunctionGroup - FGM (FunctionGroupManager)
- Component - CM (ComponentManager)
- Internal global states - OSM (OperationalStateManager)

.. note:: Since the configuration from the three levels is base on state machines and state transitions, the AUTOSAR 22-11 ARXML configuration fits perfectly as well.

In order to distinguish between each of the three *StateMachines* the mandatory Admin-Data *Type* has to be configured as child of the *StateMachine* element.

The possible enum values are: FGM, CM, OSM.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            ...
            <SDG GID="StateMachineDefinitions">
                <SDG GID="SM_CORE">             <!-- -------------------- One StateMachine with name "SM_CORE" -->
                    ...
                    <SDG GID="Type">            <!-- -------------------- Mandatory parent element -->
                        <SD GID="">OSM</SD>     <!-- -------------------- Mandatory enum value -->
                    </SDG>
                    ...
                </SDG>
                <SDG GID="SM_1">            <!-- ------------------------ Another StateMachine with name S_SM_CORE_Basic -->
                    ...
                    <SDG GID="Type">
                        <SD GID="">FGM</SD>
                    </SDG>
                    ...
                </SDG>
                ...
                AS MANY STATE-MACHINES AS NEEDED CAN BE MODELLED
                ...
            </SDG>
          
..


Complete configuration example for 2 FGM StateMachines
-------------------------------------------------------

.. toctree::
    :maxdepth: 1

    fgm_config_example.rst