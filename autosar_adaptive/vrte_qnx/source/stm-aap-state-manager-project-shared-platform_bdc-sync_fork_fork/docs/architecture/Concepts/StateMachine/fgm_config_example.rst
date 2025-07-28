Splitting FunctionGroups into StateMachines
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

Therefore the initial ARXML configuration should define two *StateMachines*.
One StateMachine should be of Functionality_Type *Controller*, the other of Functionality_Type *Agent*.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="xAAP">
                    <SDG-CAPTION>
                        <SHORT-NAME>xAAP</SHORT-NAME>
                    </SDG-CAPTION>
                    <SDG GID="STM">
                        <SDG-CAPTION>
                            <SHORT-NAME>STM</SHORT-NAME>
                        </SDG-CAPTION>
                        <SDG GID="StateMachineDefinitions">
                            <SDG-CAPTION>
                                <SHORT-NAME>StateMachineDefinitions</SHORT-NAME>
                            </SDG-CAPTION>
                            <SDG GID="StateMachineDefinition">
                                <SDG-CAPTION>
                                    <SHORT-NAME>SM_CORE</SHORT-NAME>
                                </SDG-CAPTION>
                                <SD GID="Functionality_Type">Controller</SD> 
                                
                            </SDG>
                            <SDG GID="StateMachineDefinition">
                                <SDG-CAPTION>
                                    <SHORT-NAME>SM_1</SHORT-NAME>
                                </SDG-CAPTION>
                                <SD GID="Functionality_Type">Agent</SD>
                                 
                            </SDG>
                        </SDG>
                    </SDG>
                </SDG>
            </SDGS>
        </ADMIN-DATA>
    </GENERIC-MODULE-INSTANTIATION>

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

The *StateMachineStates* shall configure stable combinations between the *FunctionGroupStates* and *Agent States* mapped to them.

+------------------+------------------------+-------------------------------+------------------------------------------------------------------------+
| **StateMachine** | **StateMachineStates** | **FunctionGroup/Agent State** | **Additional information**                                             |
+==================+========================+===============================+========================================================================+
| SM_CORE          | S_Basic (InitialMode)  | MachineFG::Startup            | e.g. only main daemons are running.                                    |
+                  +                        +-------------------------------+                                                                        +
| (Controller)     |                        | SYNC                          | Once MachineFG::Startup is reached, continue with next ActionItem      |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | PlatformFG::Off               |                                                                        |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | SM_1.stop                     | Agent SM_1 shall not start in this state                               |
+                  +------------------------+-------------------------------+------------------------------------------------------------------------+
|                  | S_Full                 | MachineFG::Startup            | After both FunctionGroupStates are reached,                            |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | PlatformFG::On                | the SM_1 should be started (see :need:`TPS_MANI_01388`)                |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | SYNC                          |                                                                        |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | SM_1.start                    |                                                                        |
+                  +------------------------+-------------------------------+------------------------------------------------------------------------+
+                  | S_ShutDown             | SM_1.stop                     | Wait until SM_1 is stopped and PlatformFG is Off,                      |
+                  +                        +-------------------------------+                                                                        +
|                  | (FinalMode)            | PlatformFG::Off               |                                                                        |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | SYNC                          | then start MachineFG::Shutdown                                         |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | MachineFG::Shutdown           |                                                                        |
+                  +------------------------+-------------------------------+------------------------------------------------------------------------+
|                  | S_Recovery             | SM_1.stop                     | happens if PHM triggers error 1023. SM_1 should be stopped.            |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | PlatformFG::Off               | (see :need:`TPS_MANI_01388`)                                           |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | SYNC                          |                                                                        |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | MachineFG::Minimal            |                                                                        |
+                  +------------------------+-------------------------------+------------------------------------------------------------------------+
|                  | S_ForceRestart         | SM_1.stop                     | happens if PHM triggers error 56. Restart of *AdaptiveMachine* needed  |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | PlatformFG::Off               |                                                                        |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | MachineFG::Restart            | e.g. Restart is mandatory and to be done asap. No SYNC added           |
+------------------+------------------------+-------------------------------+------------------------------------------------------------------------+
| SM_1             | S_Off (FinalMode)      | DefaultFG::Off                |                                                                        |
+                  +                        +-------------------------------+                                                                        +
| (Agent)          |                        | UpdateFG::Off                 |                                                                        |
+                  +------------------------+-------------------------------+------------------------------------------------------------------------+
|                  | S_On (InitialMode)     | DefaultFG::On                 |                                                                        |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | UpdateFG::On                  |                                                                        |
+                  +------------------------+-------------------------------+------------------------------------------------------------------------+
|                  | S_Verify               | DefaultFG::Verify             |                                                                        |
+                  +                        +-------------------------------+                                                                        +
|                  |                        | UpdateFG::Verify              |                                                                        |
+------------------+------------------------+-------------------------------+------------------------------------------------------------------------+

The ARXML configuration would then look as follows for the *Controller*:

.. code-block:: xml

    <SDG GID="StateMachineDefinition">
        <SDG-CAPTION>
            <SHORT-NAME>SM_CORE</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="Functionality_Type">Controller</SD>
        <SD GID="InitialMode">S_Basic</SD>
        <SD GID="FinalMode">S_Shutdown</SD>
        <SD GID="PrepareUpdate">S_Basic</SD>
        <SD GID="PrepareRollback">S_Basic</SD>
        <SD GID="VerifyUpdate">S_Full</SD>
        <SD GID="AfterUpdate">S_Basic</SD>
        <SD GID="ContinueUpdate">S_Basic</SD>
        <SD GID="RestartState">S_ForceRestart</SD>
        <SDG GID="States">
            <SDG-CAPTION>
                <SHORT-NAME>States</SHORT-NAME>
            </SDG-CAPTION>
            <SDG GID="state">
                <SDG-CAPTION>
                    <SHORT-NAME>S_Basic</SHORT-NAME>
                </SDG-CAPTION>
            </SDG>
            <SDG GID="state">
                <SDG-CAPTION>
                    <SHORT-NAME>S_Full</SHORT-NAME>
                </SDG-CAPTION>
            </SDG>
            <SDG GID="state">
                <SDG-CAPTION>
                    <SHORT-NAME>S_Shutdown</SHORT-NAME>
                </SDG-CAPTION>
            </SDG>
            <SDG GID="state">
                <SDG-CAPTION>
                    <SHORT-NAME>S_Recovery</SHORT-NAME>
                </SDG-CAPTION>
            </SDG>
            <SDG GID="state">
                <SDG-CAPTION>
                    <SHORT-NAME>S_ForceRestart</SHORT-NAME>
                </SDG-CAPTION>
            </SDG>
        </SDG>

..

The ARXML configuration would then look as follows for the *Agent*:

.. code-block:: xml

    <SDG GID="StateMachineDefinition">
        <SDG-CAPTION>
            <SHORT-NAME>SM_1</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="Functionality_Type">Agent</SD>
        <SD GID="InitialMode">S_On</SD>
        <SD GID="FinalMode">S_Off</SD>
        <SD GID="PrepareUpdate">S_Off</SD>
        <SD GID="PrepareRollback">S_Off</SD>
        <SD GID="VerifyUpdate">S_Verify</SD>
        <SD GID="AfterUpdate">S_On</SD>
        <SD GID="ContinueUpdate">S_On</SD>
        <SD GID="RestartState">S_Off</SD>
        <SDG GID="States">
            <SDG-CAPTION>
                <SHORT-NAME>States</SHORT-NAME>
            </SDG-CAPTION>
            <SDG GID="state">
                <SDG-CAPTION>
                    <SHORT-NAME>S_Off</SHORT-NAME>
                </SDG-CAPTION>
            </SDG>
            <SDG GID="state">
                <SDG-CAPTION>
                    <SHORT-NAME>S_On</SHORT-NAME>
                </SDG-CAPTION>
            </SDG>
            <SDG GID="state">
                <SDG-CAPTION>
                    <SHORT-NAME>S_Verify</SHORT-NAME>
                </SDG-CAPTION>
            </SDG>
        </SDG>

..


Defining state transitions (Lookup tables)
------------------------------------------

As next step, the state transitions logic for both *StateMachines* is defined based on possible *events* (*triggers* and *errors*).
Those *triggers* can be triggered on demand by external clients, or by PHM or EXM due to expected errors.

The configuration for this example looks as follows.

**Look-up table for Controller**

+---------+---------------+-------------+
| trigger | current state | next state  |
+=========+===============+=============+
| 1000    | S_Basic       | S_Full      |
+---------+---------------+-------------+
| 1000    | S_Full        | S_Basic     |
+---------+---------------+-------------+
| 999     | S_Basic       | S_Shutdown  |
+---------+---------------+-------------+
| 999     | S_Full        | S_Shutdown  |
+---------+---------------+-------------+

**Error table for the Controller**

+---------+----------------+
| error   | next state     |
+=========+================+
| 23      | S_Recovery     |
+---------+----------------+
| 56      | S_ForceRestart |
+---------+----------------+
| ANY     | S_ForceRestart |
+---------+----------------+

**Look-up table for Agent SM_1**

+---------+---------------+-------------+
| trigger | current state | next state  |
+=========+===============+=============+
| 2000    | S_Off         | S_On        |
+---------+---------------+-------------+
| 2001    | S_On          | S_Off       |
+---------+---------------+-------------+
| 2010    | S_Verify      | S_Off       |
+---------+---------------+-------------+
| 2011    | S_On          | S_Verify    |
+---------+---------------+-------------+
| 2012    | S_Off         | S_Verify    |
+---------+---------------+-------------+

**Error table for the Agent SM_1**

+---------+----------------+
| error   | next state     |
+=========+================+
| ANY     | S_Off          |
+---------+----------------+

.. uml:: diagrams/state_machine/state_transitions.puml

The configuration in ARXML is therefore the following for the *Controller*.

.. code-block:: xml

    <SDG GID="StateMachineDefinition">
        <SDG-CAPTION>
            <SHORT-NAME>SM_CORE</SHORT-NAME>
        </SDG-CAPTION>
        ...
        <SDG GID="LookupTable">
            <SDG-CAPTION>
                <SHORT-NAME>LookupTable</SHORT-NAME>
            </SDG-CAPTION>
            <SDG GID="transition">              <-- here starts the TransitionRequestTable
                <SDG-CAPTION>
                    <SHORT-NAME>transition_0</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">1000.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Basic</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Full</SD>
            </SDG>
            <SDG GID="transition">
                <SDG-CAPTION>
                    <SHORT-NAME>transition_1</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">1000.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Full</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Basic</SD>
            </SDG>
            <SDG GID="transition">
                <SDG-CAPTION>
                    <SHORT-NAME>transition_2</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">999.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Basic</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Shutdown</SD>
            </SDG>
            <SDG GID="transition">
                <SDG-CAPTION>
                    <SHORT-NAME>transition_3</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">999.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Full</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Shutdown</SD>
            </SDG>
            <SDG GID="errorHandler">                    <-- here starts the ErrorRecoveryTable
                <SDG-CAPTION>
                    <SHORT-NAME>errorHandler0</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">23.0</SD>
                <SD GID="StateManagementRequestError_nextState">S_Recovery</SD>
            </SDG>
            <SDG GID="errorHandler">
                <SDG-CAPTION>
                    <SHORT-NAME>errorHandler1</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">56.0</SD>
                <SD GID="StateManagementRequestError_nextState">S_ForceRestart</SD>
            </SDG>
            <SDG GID="errorHandler">
                <SDG-CAPTION>
                    <SHORT-NAME>errorHandler2</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">ANY</SD>
                <SD GID="StateManagementRequestError_nextState">S_ForceRestart</SD>
            </SDG>
        </SDG>

..


The configuration in ARXML is therefore the following for the *Agent*.

.. code-block:: xml

    <SDG GID="StateMachineDefinition">
        <SDG-CAPTION>
            <SHORT-NAME>SM_1</SHORT-NAME>
        </SDG-CAPTION>
        ...
        <SDG GID="LookupTable">
            <SDG-CAPTION>
                <SHORT-NAME>LookupTable</SHORT-NAME>
            </SDG-CAPTION>
            <SDG GID="transition">                  <-- here starts the TransitionRequestTable
                <SDG-CAPTION>
                    <SHORT-NAME>transition_0</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">2000.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Off</SD>
                <SD GID="StateManagementRequestRule_nextState">S_On</SD>
            </SDG>
            <SDG GID="transition">
                <SDG-CAPTION>
                    <SHORT-NAME>transition_1</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">2001.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_On</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Off</SD>
            </SDG>
            <SDG GID="transition">
                <SDG-CAPTION>
                    <SHORT-NAME>transition_2</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">2010.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Verify</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Off</SD>
            </SDG>
            <SDG GID="transition">
                <SDG-CAPTION>
                    <SHORT-NAME>transition_3</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">2011.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_On</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Verify</SD>
            </SDG>
            <SDG GID="transition">
                <SDG-CAPTION>
                    <SHORT-NAME>transition_4</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">2012.0</SD>
                <SD GID="StateManagementTriggerCompareRule_assumedCurrentState">S_Off</SD>
                <SD GID="StateManagementRequestRule_nextState">S_Verify</SD>
            </SDG>
            <SDG GID="errorHandler">                <-- here starts the ErrorRecoveryTable
                <SDG-CAPTION>
                    <SHORT-NAME>errorHandler0</SHORT-NAME>
                </SDG-CAPTION>
                <SD GID="trigger">ANY</SD>
                <SD GID="StateManagementRequestError_nextState">S_Off</SD>
            </SDG>
        </SDG>

..


Defining content of each StateMachineState (ActionLists)
--------------------------------------------------------

The *ActionList* for each *StateMachineState* has to be configured as well. Via the *affectedState* it is possible to map 
a *StateMachineState* with the *ActionList*.

The configuration in ARXML is therefore the following for the *Controller*.


.. code-block:: xml

    <SDG GID="ActionItemLists">
    <SDG-CAPTION>
        <SHORT-NAME>ActionItemLists</SHORT-NAME>
    </SDG-CAPTION>
    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_0</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_CORE/S_Basic</SD>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">MachineFG/Startup</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SYNC</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_2</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">PlatformFG/Off</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_3</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SM_1/stop</SD>
        </SDG>
    </SDG>
    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_1</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_CORE/S_Full</SD>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">MachineFG/Startup</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">PlatformFG/On</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_2</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SYNC</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_3</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SM_1/start</SD>
        </SDG>
    </SDG>
    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_2</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_CORE/S_Shutdown</SD>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SM_1/stop</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">PlatformFG/Off</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_2</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SYNC</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_3</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">MachineFG/Shutdown</SD>
        </SDG>
    </SDG>
    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_3</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_CORE/S_Recovery</SD>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SM_1/stop</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">PlatformFG/Off</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_2</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SYNC</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_3</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">MachineFG/Minimal</SD>
        </SDG>
    </SDG>
    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_4</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_CORE/S_ForceRestart</SD>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">SM_1/stop</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">Platform/Off</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_2</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">MachineFG/Restart</SD>
        </SDG>
    </SDG>

..


The configuration in ARXML is therefore the following for the *Agent*.

.. code-block:: xml

    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_5</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_1/S_Off</SD>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">DefaultFG/Off</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">UpdateFG/Off</SD>
        </SDG>
    </SDG>
    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_6</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_1/S_On</SD>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">DefaultFG/Off</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">UpdateFG/On</SD>
        </SDG>
    </SDG>
    <SDG GID="ActionItemList">
        <SDG-CAPTION>
            <SHORT-NAME>ActionItemList_7</SHORT-NAME>
        </SDG-CAPTION>
        <SD GID="affectedState">SM_1/S_Verify</SD>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">DefaultFG/Verify</SD>
        </SDG>
        <SDG GID="actionItem">
            <SDG-CAPTION>
                <SHORT-NAME>actionItem_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="value">UpdateFG/Verify</SD>
        </SDG>
    </SDG>

..


Adding reference to ServiceInstance for StateMachineService
------------------------------------------------------------

.. note:: please follow the AUTOSAR TPS 23-11 specifications in order to model all needed elements up to ProvidedSomeipServiceInstance

For each *StateMachine*, a *ProvidedSomeipServiceInstance* is needed.

Here the configuration in ARXML for the two StateMachines.

.. code-block:: xml

    <SDG GID="StateMachineDefinitions">
        <SDG-CAPTION>
            <SHORT-NAME>StateMachineDefinitions</SHORT-NAME>
        </SDG-CAPTION>
        <SDG GID="StateMachineDefinition">
            <SDG-CAPTION>
                <SHORT-NAME>SM_CORE</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="Functionality_Type">Controller</SD> 

            <SDX-REF DEST="PROVIDED-SOMEIP-SERVICE-INSTANCE">ArPath_to_instance/StateMachineServiceInstance_for_SM_CORE</SDX-REF>
        </SDG>
        <SDG GID="StateMachineDefinition">
            <SDG-CAPTION>
                <SHORT-NAME>SM_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="Functionality_Type">Agent</SD>
                
            <SDX-REF DEST="PROVIDED-SOMEIP-SERVICE-INSTANCE">ArPath_to_instance/StateMachineServiceInstance_for_SM_1</SDX-REF>
        </SDG>
    </SDG>         

..

Adding reference to ServiceInstance for TriggerOut_StateMachine
----------------------------------------------------------------

.. note:: please follow the AUTOSAR TPS 23-11 specifications in order to model all needed elements up to ProvidedSomeipServiceInstance

For each *StateMachine*, a *ProvidedSomeipServiceInstance* is needed.

Here the configuration in ARXML for the two StateMachines.

.. code-block:: xml

    <SDG GID="StateManagementStateNotifications">
        <SDG-CAPTION>
            <SHORT-NAME>StateManagementStateNotifications</SHORT-NAME>
        </SDG-CAPTION>
        <SDG GID="StateManagementStateNotification">
            <SDG-CAPTION>
                <SHORT-NAME>StateManagementStateNotification_SM_CORE</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="StateMachineReference">SM_CORE</SD>
            <SDG GID="NotificationServiceReference">
                <SDG-CAPTION>
                    <SHORT-NAME>NotificationServiceReference_SM_CORE</SHORT-NAME>
                </SDG-CAPTION>
                <SDX-REF DEST="PROVIDED-SOMEIP-SERVICE-INSTANCE">ArPath_to_instance/TriggerOut_StateMachine_SM_Core</SDX-REF>
            </SDG>
        </SDG>
        <SDG GID="StateManagementStateNotification">
            <SDG-CAPTION>
                <SHORT-NAME>StateManagementStateNotification_SM_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="StateMachineReference">SM_1</SD>
            <SDG GID="NotificationServiceReference">
                <SDG-CAPTION>
                    <SHORT-NAME>NotificationServiceReference_SM_1</SHORT-NAME>
                </SDG-CAPTION>
                <SDX-REF DEST="PROVIDED-SOMEIP-SERVICE-INSTANCE">ArPath_to_instance/TriggerOut_StateMachine_SM_1</SDX-REF>
            </SDG>
        </SDG>
    </SDG>      

..