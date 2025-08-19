.. _state_machine_timeouts_concept:

State Machine timeouts concept
----------------------------------

.. warning:: A StateMachine transition request shall not take for ever. 

Parting from the previous expectation, a simple way to guarantee that either a *StateMachine* state transition is performed within a 
**maximum amount of time** is by adding a timeout concept to the *StateMachine* approach.

The *UpdateSession* (interaction between STM and UCM) already considers its own timeout handling. See :ref:`here<update_session_timeouts_concept>`.

Collection of actions and elements, which shall be performed within a maximum amount of time (*UCM* cases already considered):

- Each *ActionItem* requesting a *FunctionGroupState* transition
- Each *ActionItem* requesting a *NmNetworkHandler* state transition 
- Each *ActionItem* starting or stopping a *StateMachine* (as for AUTOSAR 23-11, this is only valid for the *Controller*)
- Each *ActionList* in order to cover *SYNC* and *Sleep* elements as well
- Each recovery actions triggered by *PHM* or *EXM* 
- Each transition triggered by a notification from *NM*.
- Each Diagnostic request towards *EcuReset*.

**Option 1**

Configure for each above action a timeout

Advantage:

- Very granular control for maximum execution time of each of them

Disadvantage:

- Increase ARXML configuration complexity to the user
- Increase CPU usage from STM since of several timeouts running in parallel (e.g. when several actions are grouped by a SYNC element)
- More threads creation and more challenges for avoiding dynamic memory allocation

**Option 2**

Following the KISS principle (also used in the UCM timeout concept) define one timeout per *ActionList*.

Advantage:

- Less configuration and implementation effort 
- At the end, any action to be processes is done in the scope of a StateMachineState transition, and therefore the *ActionList* shall cover even corner cases, which may not be identified in Option 1.

Disadvantage:

- Not possible to define timeouts per action

**Final decision**

Option 2 offers the same output with less complexity, and therefore less error prone.


.. _actionlist_timeout_configuration:

-----------------------------------------
ActionList timeout configuration
-----------------------------------------

In order to reduce the configuration effort for the user, the *ActionList* timeout shall be defined at *StateManagement* level (:need:`SWS_SM_EXT_CONSTR_00009`),
with the possibility to override the value (optional) per *ActionList*.

.. uml:: diagrams/class/actionlist_timeout.puml

**Global timeout configuration for ActionLists**

The value shall be entered as attribute for the *GenericModuleInstantiation* for the *StateManagement*.
See other values :ref:`here<generic_module_instantiation_config>`.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>  <--- mandatory name
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="STM">                    
                    <SD GID="actionListTimeout">300</SD>        <--- mandatory timeout value in seconds
                </SDG>

..


**Local timeout configuration overriding global timeout for ActionLists**

If desired by the user, *ActionLists* with a larger or shorter timeout can be defined at *ActionList* level.

.. code-block:: xml

    <SDG GID="ActionLists">
        <SDG-CAPTION>
            <SHORT-NAME>ActionLists</SHORT-NAME>
        </SDG-CAPTION>
        <SDG GID="ActionList">
            <SDG-CAPTION>
                <SHORT-NAME>ActionList_0</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="actionListTimeout">150</SD>            <--- optional timeout value in seconds
        </SDG>
        ...
        <SDG GID="ActionList">
            <SDG-CAPTION>
                <SHORT-NAME>ActionList_1</SHORT-NAME>
            </SDG-CAPTION>
            <SD GID="actionListTimeout">600</SD>            <--- optional timeout value in seconds
        </SDG>
        ...
..

Once the timeout elapses the ongoing *StateMachineState* transition shall be marked as failed.

.. note:: 
    Please note that if no error was detected at the time of the timeout elapses, no recovery action 
    will be triggered neither by EXM nor by PHM. 
    Therefore an internal recovery action will be needed. 
    Per default, the *StateMachineState* mapped to the Error *ANY* in the ErrorRecoveryTable shall be taken.
    
    Discussions will be started in AR-122883 as well.

.. uml:: diagrams/sequence/actionlist_timeout.puml