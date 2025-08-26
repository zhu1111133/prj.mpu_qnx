Spliting FunctionGroups into StateMachines
-------------------------------------------

The following FunctionGroups will be grouped into two StateMachines.

+-------------------+------------------+
| **FunctionGroup** | **StateMachine** |
+===================+==================+
| MachineFG         | SM_CORE          |
+-------------------+                  +
| PlatformFG        |                  |
+-------------------+------------------+
| DefaultFG         | SM_1             |
+-------------------+                  +
| UpdateFG          |                  |
+-------------------+------------------+

Therefore the initial ARXML configuration should define two *StateMachines* of type *FGM*.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            <SDG GID="StateMachineDefinitions">
                <SDG GID="SM_CORE">                
                    <SDG GID="Type">
                        <SD GID="">FGM</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions"></SDG>
                    <SDG GID="InitialMode"></SDG>
                    <SDG GID="LookupTable"></SDG>
                </SDG>
                <SDG GID="SM_1">
                    <SDG GID="Type">
                        <SD GID="">FGM</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions"></SDG>
                    <SDG GID="InitialMode"></SDG>
                    <SDG GID="LookupTable"></SDG>
                </SDG>
            </SDG>
        </ADMIN-DATA>

..

Modelling StateMachineStates and its content (ActionItemList)
-------------------------------------------------------------

The FunctionGroups have the following FunctionGroupStates.

+-------------------+------------------------+
| **FunctionGroup** | **FunctionGroupState** |
+===================+========================+
| MachineFG         | Startup                |
+                   +------------------------+
|                   | Shutdown               |
+                   +------------------------+
|                   | Minimal                |
+                   +------------------------+
|                   | Restart                |
+-------------------+------------------------+
| PlatformFG        | Off                    |
+                   +------------------------+
|                   | On                     |
+                   +------------------------+
|                   | Verify                 |
+-------------------+------------------------+
| DefaultFG         | Off                    |
+                   +------------------------+
|                   | On                     |
+                   +------------------------+
|                   | Verify                 |
+-------------------+------------------------+
| UpdateFG          | Off                    |
+                   +------------------------+
|                   | On                     |
+                   +------------------------+
|                   | Verify                 |
+-------------------+------------------------+

The *StateMachineStates* shall configure stable combinations between the *FunctionGroupStates* mapped to them.

+------------------+------------------------+------------------------+------------------------------------------------------------------------+
| **StateMachine** | **StateMachineStates** | **FunctionGroupState** | **Additional information**                                             |
+==================+========================+========================+========================================================================+
| SM_CORE          | S_Basic (Initial state)| MachineFG::Startup     |                                                                        |
+                  +                        +------------------------+                                                                        +
|                  |                        | PlatformFG::Off        | Only main daemons are running.                                         |
+                  +------------------------+------------------------+------------------------------------------------------------------------+
|                  | S_Full                 | MachineFG::Startup     | After both FunctionGroupStates are reached,                            |
+                  +                        +------------------------+                                                                        +
|                  |                        | PlatformFG::On         | the SM_1 should be started (see :need:`TPS_MANI_01388`)                |
+                  +------------------------+------------------------+------------------------------------------------------------------------+
|                  | S_ShutDown             | MachineFG::Shutdown    |                                                                        |
+                  +                        +------------------------+                                                                        +
|                  |                        | PlatformFG::Off        |                                                                        |
+                  +------------------------+------------------------+------------------------------------------------------------------------+
|                  | S_Recovery             | MachineFG::Minimal     | happens if PHM triggers error 1023. SM_1 should be stopped.            |
+                  +                        +------------------------+                                                                        +
|                  |                        | PlatformFG::Off        | (see :need:`TPS_MANI_01388`)                                           |
+                  +------------------------+------------------------+------------------------------------------------------------------------+
|                  | S_ForceRestart         | MachineFG::Restart     |                                                                        |
+                  +                        +------------------------+                                                                        +
|                  |                        | PlatformFG::Off        | happens if PHM triggers error 56. Restart of *AdaptiveMachine* needed  |
+------------------+------------------------+------------------------+------------------------------------------------------------------------+
| SM_1             | S_Off (Initial state)  | DefaultFG::Off         |                                                                        |
+                  +                        +------------------------+                                                                        +
|                  |                        | UpdateFG::Off          |                                                                        |
+                  +------------------------+------------------------+------------------------------------------------------------------------+
|                  | S_On                   | DefaultFG::On          |                                                                        |
+                  +                        +------------------------+                                                                        +
|                  |                        | UpdateFG::On           |                                                                        |
+                  +------------------------+------------------------+------------------------------------------------------------------------+
|                  | S_Verify               | DefaultFG::Verify      |                                                                        |
+                  +                        +------------------------+                                                                        +
|                  |                        | UpdateFG::Verify       |                                                                        |
+------------------+------------------------+------------------------+------------------------------------------------------------------------+

The ARXML configuration would then look as follows

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            <SDG GID="StateMachineDefinitions">
                <SDG GID="SM_CORE">                
                    <SDG GID="Type">
                        <SD GID="">FGM</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        <SD GID="">S_Basic</SD>
                        <SD GID="">S_Full</SD>
                        <SD GID="">S_ShutDown</SD>
                        <SD GID="">S_Recovery</SD>
                        <SD GID="">S_ForceRestart</SD>
                    </SDG>
                    <SDG GID="InitialMode">
                        <SD GID="">S_Basic</SD>
                    </SDG>
                    <SDG GID="LookupTable"></SDG>
                </SDG>
                <SDG GID="SM_1">
                    <SDG GID="Type">
                        <SD GID="">FGM</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        <SD GID="">S_Off</SD>
                        <SD GID="">S_On</SD>
                        <SD GID="">S_Verify</SD>
                    </SDG>
                    <SDG GID="InitialMode">
                        <SD GID="">S_Off</SD>
                    </SDG>
                    <SDG GID="LookupTable"></SDG>
                </SDG>
            </SDG>
            <SDG GID="ActionItemLists">
                <SDG GID="actionItemList_10">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Startup</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/Off</SD>
                    <SD GID="affectedState">SM_CORE/S_Basic</SD>
                </SDG>
                <SDG GID="actionItemList_12">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Startup</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/On</SD>
                    <SD GID="modeDeclarationGroupReference">SYNC</SD>
                    <SD GID="modeDeclarationGroupReference">SM_1/start</SD>
                    <SD GID="affectedState">SM_CORE/S_Full</SD>
                </SDG>
                <SDG GID="actionItemList_13">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Shutdown</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/Off</SD>
                    <SD GID="affectedState">SM_CORE/S_ShutDown</SD>
                </SDG>
                <SDG GID="actionItemList_14">
                    <SD GID="modeDeclarationGroupReference">SM_1/stop</SD>
                    <SD GID="modeDeclarationGroupReference">SYNC</SD>
                    <SD GID="modeDeclarationGroupReference">MachineFG/Minimal</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/Off</SD>
                    <SD GID="affectedState">SM_CORE/S_Recovery</SD>
                </SDG>
                <SDG GID="actionItemList_15">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Restart</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/Off</SD>
                    <SD GID="affectedState">SM_CORE/S_ForceRestart</SD>
                </SDG>
                <SDG GID="actionItemList_20">
                    <SD GID="modeDeclarationGroupReference">DefaultFG/Off</SD>
                    <SD GID="modeDeclarationGroupReference">UpdateFG/Off</SD>
                    <SD GID="affectedState">SM_1/S_Off</SD>
                </SDG>
                <SDG GID="actionItemList_21">
                    <SD GID="modeDeclarationGroupReference">DefaultFG/On</SD>
                    <SD GID="modeDeclarationGroupReference">UpdateFG/On</SD>
                    <SD GID="affectedState">SM_1/S_On</SD>
                </SDG>
                <SDG GID="actionItemList_22">
                    <SD GID="modeDeclarationGroupReference">DefaultFG/Verify</SD>
                    <SD GID="modeDeclarationGroupReference">UpdateFG/Verify</SD>
                    <SD GID="affectedState">SM_1/S_Verify</SD>
                </SDG>
            </SDG>
        </ADMIN-DATA>

..

Defining state transitions (Lookup table)
------------------------------------------

As last step, the state transitions logic for both *StateMachines* is defined based on possible *events* (*triggers*).
Those *triggers* can be triggered on demand by external clients, or by PHM due to expected errors.

The configuration for this example looks as follows.

.. uml:: diagrams/state_machine/state_transitions.puml

The final configuration in ARXML is therefore the following.


.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation</SHORT-NAME>
        <ADMIN-DATA>
            <SDG GID="StateMachineDefinitions">
                <SDG GID="SM_CORE">                
                    <SDG GID="Type">
                        <SD GID="">FGM</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        <SD GID="">S_Basic</SD>
                        <SD GID="">S_Full</SD>
                        <SD GID="">S_ShutDown</SD>
                        <SD GID="">S_Recovery</SD>
                        <SD GID="">S_ForceRestart</SD>
                    </SDG>
                    <SDG GID="InitialMode">
                        <SD GID="">S_Basic</SD>
                    </SDG>
                    <SDG GID="LookupTable">
                        <SDG GID="ev_Full">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_Basic</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_Full</SD>
                        </SDG>
                        <SDG GID="ev_Basic">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_Full</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_Basic</SD>
                        </SDG>
                        <SDG GID="ev_Shutdown">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_Basic</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_Shutdown</SD>
                        </SDG>
                        <SDG GID="ev_Shutdown">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_Full</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_Shutdown</SD>
                        </SDG>
                        <SDG GID="phm_error_1023">
                            <SD GID="StateManagementRequestRule.nextState">S_Recovery</SD>
                        </SDG>
                        <SDG GID="phm_error_56">
                            <SD GID="StateManagementRequestRule.nextState">S_ForceRestart</SD>
                        </SDG>
                    </SDG>
                </SDG>
                <SDG GID="SM_1">
                    <SDG GID="Type">
                        <SD GID="">FGM</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        <SD GID="">S_Off</SD>
                        <SD GID="">S_On</SD>
                        <SD GID="">S_Verify</SD>
                    </SDG>
                    <SDG GID="InitialMode">
                        <SD GID="">S_Off</SD>
                    </SDG>
                    <SDG GID="LookupTable">
                        <SDG GID="ev_On">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_Off</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_On</SD>
                        </SDG>
                        <SDG GID="ev_Off">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_On</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_Off</SD>
                        </SDG>
                        <SDG GID="ev_Off">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_Verify</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_Off</SD>
                        </SDG>
                        <SDG GID="ev_Verify">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_On</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_Verify</SD>
                        </SDG>
                        <SDG GID="ev_Verify">
                            <SD GID="StateManagementTriggerCompareRule.assumedCurrentState">S_Off</SD>
                            <SD GID="StateManagementRequestRule.nextState">S_Verify</SD>
                        </SDG>
                    </SDG>
                </SDG>
            </SDG>
            <SDG GID="ActionItemLists">
                <SDG GID="actionItemList_10">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Startup</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/Off</SD>
                    <SD GID="affectedState">SM_CORE/S_Basic</SD>
                </SDG>
                <SDG GID="actionItemList_12">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Startup</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/On</SD>
                    <SD GID="modeDeclarationGroupReference">SYNC</SD>
                    <SD GID="modeDeclarationGroupReference">SM_1/start</SD>
                    <SD GID="affectedState">SM_CORE/S_Full</SD>
                </SDG>
                <SDG GID="actionItemList_13">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Shutdown</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/Off</SD>
                    <SD GID="affectedState">SM_CORE/S_ShutDown</SD>
                </SDG>
                <SDG GID="actionItemList_14">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Minimal</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/Off</SD>
                    <SD GID="modeDeclarationGroupReference">SYNC</SD>
                    <SD GID="modeDeclarationGroupReference">SM_1/stop</SD>
                    <SD GID="affectedState">SM_CORE/S_Recovery</SD>
                </SDG>
                <SDG GID="actionItemList_15">
                    <SD GID="modeDeclarationGroupReference">MachineFG/Restart</SD>
                    <SD GID="modeDeclarationGroupReference">PlatformFG/Off</SD>
                    <SD GID="affectedState">SM_CORE/S_ForceRestart</SD>
                </SDG>
                <SDG GID="actionItemList_20">
                    <SD GID="modeDeclarationGroupReference">DefaultFG/Off</SD>
                    <SD GID="modeDeclarationGroupReference">UpdateFG/Off</SD>
                    <SD GID="affectedState">SM_1/S_Off</SD>
                </SDG>
                <SDG GID="actionItemList_21">
                    <SD GID="modeDeclarationGroupReference">DefaultFG/On</SD>
                    <SD GID="modeDeclarationGroupReference">UpdateFG/On</SD>
                    <SD GID="affectedState">SM_1/S_On</SD>
                </SDG>
                <SDG GID="actionItemList_22">
                    <SD GID="modeDeclarationGroupReference">DefaultFG/Verify</SD>
                    <SD GID="modeDeclarationGroupReference">UpdateFG/Verify</SD>
                    <SD GID="affectedState">SM_1/S_Verify</SD>
                </SDG>
            </SDG>
        </ADMIN-DATA>

..