.. _fgm_adjustments_state_machine:

Funtion Group Manager adjustments
----------------------------------

-----------------------------------------
Requesting a FunctionGroupState approach 
-----------------------------------------

The state machine logic from each *FunctionGroup* was part of the *FGM* component in combination with 
the *FSM* modelling and the *SMC* generator for each *FunctionGroup*.

This was done in a hard-coded manner. Adding/removing/adjusting any *FunctionGroup* state machine logic had to be done at code level.

For each *FunctionGroup* in the project the following elements were needed:

.. uml:: diagrams/component/fgm_with_smc_and_fsm_comp.puml

The verification if the requested *FuntionGroupState* could be done or not, was done via the glue code and the generated files for the
specific *FunctionGroup*.

.. uml:: diagrams/sequence/fgm_with_smc_and_fsm_seq.puml

.. note::
    Using the *StateMachine* concept from AUTOSAR 23-11 the usage of *FunctionGroups* and their state machine transition tables are 100% 
    configurable at ARXML level. This makes, that the STM code compiles only once and in runtime the behaviour and transition-decisions are 
    based on the loaded configuration.

.. uml:: diagrams/component/fgm_with_smm_comp.puml

The :need:`SC_STM_FGM` does not need to request the FunctionGroup specific *FSM* code for validation, since this is already 
done in the :need:`SC_STM_SMM`.

.. uml:: diagrams/sequence/fgm_with_smm_seq.puml


.. _stateclient_setstate_error_as_successful:

---------------------------------------------------------
Handling some StateClient::SetState errors as successful 
---------------------------------------------------------

In AUTOSAR 21-11 requesting the same "current" *FunctionGroupState* and requesting a *FunctionGroupState* which is already in transition are seen as errors.
See :need:`SWS_EM_02281` errors *kAlreadyInState* and *kInTransitionToSameState*.

However, these 2 responses from the *Execution Manager* should be treated as merely informative within the StateMachine approach. Otherwise transiting from
one *StateMachineState* to another, where one or more *ActionItems* are identical, would cause that the transition never succeeds.

Here an example: 

+-----------------------+------------------------+
| **StateMachineState** | **FunctionGroupState** |
+=======================+========================+
| S_1                   | **DefaultFG::On**      |
+                       +------------------------+
|                       | UpdateFG::On           |
+-----------------------+------------------------+
| S_2                   | **DefaultFG::On**      |
+                       +------------------------+
|                       | UpdateFG::Off          |
+-----------------------+------------------------+

For the S_1 -> S_2 transition the *DefaultFG* remains in the state *On*, but the *UpdateFG* changes from state.

To overcome this issue without affecting any AUTOSAR 21-11 interface, the internal logic from the :need:`SC_STM_FGM` will treat these two errors 
as a successful transition. See :need:`DD_FGM_TREAT_SOME_STATECLIENT_ERRORS_AS_SUCCESSFUL_TRANSITION`.

.. uml:: diagrams/sequence/fgm_exm_errors_as_succeed.puml


-----------------------------------------
Error recovery logic moved to SMM 
-----------------------------------------

Without the *StateMachine* concept, errors coming from *FunctionGroupState* transitions where directly handled by the :need:`SC_STM_FGM` based
on *ARXML* configured "next FunctionGroupStates" in case of specific *ExecutionError* codes. Where the *ExecutionError* codes were sent either
by the *EXM* (via the *GetExecutionError*) or by the *PHM* (via the *RecoveryAction*).

.. uml:: diagrams/component/fgm_old_recovery_logic.puml

This is no longer needed, since the error reactions are now covered in the *ErrorRecoveryTable* from each *StateMachine* configured at *ARXML* for each project.
Therefore the :need:`SC_STM_FGM` shall not perform any additional action towards configured recovery actions and only process the requests 
coming from the :need:`SC_STM_SMM`. If the error is coming from the EXM directly, then the :need:`SC_STM_FGM` shall forward the error to :need:`SC_STM_SMM` 
and wait for the next action. See more details :ref:`here<state_machine_error_recovery>`.

.. uml:: diagrams/component/fgm_via_smm_recovery_logic.puml

There is an additional feature, which has to be moved from :need:`SC_STM_FGM` to :need:`SC_STM_SMM`: stopping the alive supervision internal check 
if a second recovery action requests the same *FunctionGroupState* as the first recovery action did.
In the *xAAP STM* version without the *StateMachine* approach, the :need:`SC_STM_FGM` receives directly the error events, and therefore the 
:need:`SC_STM_FGM` can assess if already 2 consecutive recovery actions are requesting the same transition; and if so, this is seen as an error 
and the internal supervision is stopped. This will cause that the *PHM* at some later point in time will detect the anomaly in the *STM* daemon and 
most probably reset the adaptive machine.

.. uml:: diagrams/sequence/fgm_old_supervision_recovery_logic.puml

In the *StateMachine* approach, the :need:`SC_STM_SMM` is the component which can recognize if 2 consecutive recovery actions are requesting the 
same transition. The :need:`SC_STM_FGM` has no longer this information available. From the PHM and general STM supervision approach nothing changes.
Simply instead of :need:`SC_STM_FGM` stopping the internal supervision checkpoint, :need:`SC_STM_SMM` has to do it.

.. uml:: diagrams/sequence/smm_supervision_recovery_logic.puml