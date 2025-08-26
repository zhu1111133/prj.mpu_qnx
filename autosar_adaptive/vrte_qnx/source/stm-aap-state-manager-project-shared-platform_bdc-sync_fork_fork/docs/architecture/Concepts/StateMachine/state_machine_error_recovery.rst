.. _state_machine_error_recovery:

State Machine and Error Recovery
----------------------------------

The *ExecutionErrorEvent* can come from two different components: PHM Interface (RecoverAction), Execution Manager (StateClient API).

.. warning:: The RecoveryHandler in the xAAP was renamed to RecoveryHandlerAsync in the scope of "improving the RecoveryAction Notification result". See PR 32443.

The Error handling in the :need:`SC_STM_SMM` is based on the *ExecutionErrorEvent* content defined by AUTOSAR 21-11.

The *ExecutionErrorEvent* (:need:`SWS_EM_02544`) contains the affected *FunctionGroup* (:need:`SWS_EM_02546`) as well as the *ExecutionError* (:need:`SWS_EM_02545`).

In other words, it tells which *FunctionGroup* is in an *Undefined State*, due to a specific error.

For more information about the interaction between the PHM interface, FGM component and the StateMachines, please see the following example, as well
as the design decisions:

- :need:`DD_SMM_EXECUTION_ERROR_EVENT_HANDLING`
- :need:`DD_PLUGIN_INTERFACE_RECOVERY_ACTION_INTERACTION_WITH_STATEMACHINES`
- :need:`DD_FGM_EXECUTION_ERROR_NOTIFICATION_TO_STATEMACHINES`

.. note:: Please note, that a recovery action can happen even during a StateMachineState transition. Therefore :need:`SWS_SM_00606` is valid towards the requester of the cancelled transition.

----------------------
Configuration example
----------------------

**StateMachine SM_1**

+------------------+-----------------------+------------------------+
| **StateMachine** | **StateMachineState** | **FunctionGroupState** |
+==================+=======================+========================+
| SM_1             | S_On                  | DefaultFG::On          |
+------------------+-----------------------+------------------------+
|                  |                       | UpdateFG::On           |
+------------------+-----------------------+------------------------+
|                  | S_Off                 | UpdateFG::Off          |
+------------------+-----------------------+------------------------+
|                  |                       | DefaultFG::Off         |
+------------------+-----------------------+------------------------+
|                  | S_Recovery            | UpdateFG::Off          |
+------------------+-----------------------+------------------------+
|                  |                       | DefaultFG::Recovery    |
+------------------+-----------------------+------------------------+

**Look-up table for StateMachine SM_1**

+-------------+------------------+---------------+
| **Trigger** | **currentState** | **nextState** |
+=============+==================+===============+
| 100         | S_On             | S_Off         |
+-------------+------------------+---------------+
| 101         | S_Off            | S_On          |
+-------------+------------------+---------------+

**Error table**

+------------------+-----------------------+
| **ErrorCode**    | **StateMachineState** |
+==================+=======================+
| 43               | S_Off                 |
+------------------+-----------------------+
| 145              | S_Recovery            |
+------------------+-----------------------+
| ANY              | S_Recovery            |
+------------------+-----------------------+

.. note:: ANY is mandatory. See :need:`SWS_SM_CONSTR_00014`

.. note:: Note that the ExecutionErrorEvent informs an error at *FunctionGroup* level. The :need:`SC_STM_SMM` needs to infer which *StateMachine* is affected.


**Example for ErrorCode coming from PHM RecoverAction API**

.. uml:: diagrams/sequence/smm_recoveryaction.puml

**Example for ErrorCode coming from EXM StateClient API**

.. uml:: diagrams/sequence/smm_exm_errorcode.puml

