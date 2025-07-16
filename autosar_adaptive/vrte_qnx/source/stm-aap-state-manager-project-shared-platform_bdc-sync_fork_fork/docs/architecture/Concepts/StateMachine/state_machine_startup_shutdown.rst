.. _state_machine_startup_shutdown:

State Machine concept at Adaptive Machine startup and shutdown
---------------------------------------------------------------

- The startup phase of the xAAP platform is a special case, where Adaptive Platform *processes* have to be started in a well defined sequence. 
- The shutdown and restart phases have to ensure a well synchronized termination or processes.
- The *daemons* and *processes* part of the startup phase could be split into different *FunctionGroups* and therefore it is completely possible to have them mapped to more than one *StateMachine*.
- Those *StateMachines* could handle not only *FunctionGroupState* transitions but also partial network or VLAN state transitions.

.. note:: The startup, shutdown and restart phases shall be configured for each project based on the project's needs.

- The startup sequence could also need special synchronization with other xAAP features like: 
    - to be ready for an update session only after the startup phase is reached, or recognize that an update session is still ongoing after restart,
    - enabling StateMachineState transition requests for StateMachines via the StateMachineService instances only after the startup phase is reached,
    - accept partial network changes or VLAN changes after startup was reached,
    - react to RecoveryErrors during the startup phase without waiting the startup phase to be reached,
    - etc.
- The same applies for the shutdown and restart sequences.


-----------------------------------------------------------
Configuring StateMachines with the MachineFG FunctionGroup
-----------------------------------------------------------

.. note:: 
    The *MachineFG* *FunctionGroup* needs a special handling since it is the only *FunctionGroup* with additional mandatory *FunctionGroupStates* *Startup*, *Shutdown* and *Restart* (:need:`TPS_MANI_01330`). 

**Constraints to keep in mind**

- The *FunctionGroup* *MachineFG* has to be part of the *Controller* (:need:`SWS_SM_CONSTR_00017`).
- In general, having the *MachineFG* in the *Controller* as only *FunctionGroup* in the *ActionItemList* is strongly recommended.

------------------------------------------------------------------------------
Example Controller and Agents configuration for startup, shutdown and restart 
------------------------------------------------------------------------------

The following example can help as reference of a startup configuration using the StateMachine concept and the xAAP STM.

.. note:: the mandatory MachineFG::Verify state as well as a Verify StateMachineState are not part of this partial example.

**StateMachine for the Controller**

+------------------+-----------------------+------------------------------+
| **StateMachine** | **StateMachineState** | **ActionItemList**           |
+==================+=======================+==============================+
| Controller       | S_Off                 | MachineFG::Off               |
+                  +                       +------------------------------+
|                  |                       | Agent_01::stop               |
+                  +                       +------------------------------+
|                  |                       | Agent_02::stop               |
+                  +-----------------------+------------------------------+
|                  | S_On (InitialMode)    | MachineFG::Startup           |
+                  +                       +------------------------------+
|                  |                       | SYNC                         |
+                  +                       +------------------------------+
|                  |                       | Agent_01::start              |
+                  +                       +------------------------------+
|                  |                       | Agent_02::start              |
+                  +-----------------------+------------------------------+
|                  | S_OtherState          | MachineFG::Startup           |
+                  +                       +------------------------------+
|                  |                       | Agent_01::start              |
+                  +                       +------------------------------+
|                  |                       | Agent_02::stop               |
+                  +-----------------------+------------------------------+
|                  | S_Shutdown (FinalMode)| Agent_02::stop               |
+                  +                       +------------------------------+
|                  |                       | Agent_01::stop               |
+                  +                       +------------------------------+
|                  |                       | SYNC                         |
+                  +                       +------------------------------+
|                  |                       | MachineFG::Shutdown          |
+                  +                       +------------------------------+
|                  |                       | SYNC                         |
+                  +                       +------------------------------+
|                  |                       | Sleep(600)                   |
+                  +                       +                              +
|                  |                       | e.g. AfterrunTimeout         |
+                  +                       +------------------------------+
|                  |                       | MachineFG::ShutdownOS        |
+                  +-----------------------+------------------------------+
|                  | S_Restart             | Agent_02::stop               |
+                  +                       +------------------------------+
|                  |                       | Agent_01::stop               |
+                  +                       +------------------------------+
|                  |                       | SYNC                         |
+                  +                       +------------------------------+
|                  |                       | MachineFG::Restart           |
+                  +                       +------------------------------+
|                  |                       | SYNC                         |
+                  +                       +------------------------------+
|                  |                       | MachineFG::RestartOS         |
+------------------+-----------------------+------------------------------+

.. note::
    Note that the *Controller* has no assignment to specific *SoftwareCluster*, since it contains all *Agents* 
    as well as the *MachineFG* *FunctionGroup*.

**Look up table for the Controller**

+---------+---------------+--------------+
| trigger | current state | next state   |
+=========+===============+==============+
| 101     | S_On          | S_Shutdown   |
+---------+---------------+--------------+
| 102     | S_On          | S_Restart    |
+---------+---------------+--------------+
| 103     | S_On          | S_OtherState |
+---------+---------------+--------------+


.. note:: 
    The transition S_Off to init-state (S_On) is done automatically when the stm daemon is started. 
    See :need:`SWS_SM_00648` and :need:`SWS_SM_00612` as reference.

**StateMachine for the Agent_01**

+------------------+-----------------------+------------------------+
| **StateMachine** | **StateMachineState** | **ActionItemList**     |
+==================+=======================+========================+
| Agent_01         | S_Off (FinalMode)     | PlatformFG::Off        |
+                  +                       +------------------------+
| (belongs to      |                       | UpdateFG::Off          |
+                  +-----------------------+------------------------+
| SoftwareCluster  | S_On (InitialMode)    | PlatformFG::On         |
+                  +                       +------------------------+
| PLATFORM)        |                       | SYNC                   |
+                  +                       +------------------------+
|                  |                       | UpdateFG::On           |
+------------------+-----------------------+------------------------+

.. note:: 
    The mandatory Verify state is not modelled in this example, since it is out of scope for the startup and shutdown cases.
    See more details about the Verify state in the :ref:`update use case<state_machine_update_session>`.

**Look up table for Agent_01**

+---------+---------------+-------------+
| trigger | current state | next state  |
+=========+===============+=============+
| 1000    | S_Off         | S_On        |
+---------+---------------+-------------+
| 1000    | S_On          | S_Off       |
+---------+---------------+-------------+

**StateMachine for the Agent_02**

+--------------------+-----------------------+------------------------+
| **StateMachine**   | **StateMachineState** | **ActionItemList**     |
+====================+=======================+========================+
| Agent_02           | S_Off (FinalMode)     | DefaultFG::Off         |
+                    +                       +------------------------+
| (belongs to        |                       | FG11::Off              |
+                    +-----------------------+------------------------+
| SoftwareCluster    | S_On (InitialMode)    | DefaultFG::On          |
+                    +                       +------------------------+
| APPLICATION_LAYER) |                       | FG11::On               |
+--------------------+-----------------------+------------------------+

.. note:: 
    The mandatory Verify state is not modelled in this example, since it is out of scope for the startup and shutdown cases.
    See more details about the Verify state in the :ref:`update use case<state_machine_update_session>`.

**Look up table for Agent_02**

+---------+---------------+-------------+
| trigger | current state | next state  |
+=========+===============+=============+
| 2000    | S_Off         | S_On        |
+---------+---------------+-------------+
| 2001    | S_On          | S_Off       |
+---------+---------------+-------------+

-------------------------
Example startup phase 
-------------------------

.. uml:: diagrams/sequence/smm_startup_phase.puml

.. note::
    Remark about the *MachineFG::Startup* current handling.
    - Very first *MachineFG::Startup* can only be reached by stimulating the FGM with the event EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT

        - NOTE: This special handling is needed, since the ExecutionManagement is not yet 23-11.

    - Any further time, the *MachineFG::Startup* should be treated as any other FunctionGroup state transition, via the SetState. 

        - See  :ref:`Controller-Agent interaction diagrams <example_controller_agents_interaction>`.


-------------------------
Example shutdown phase 
-------------------------

The *Shutdown* phase is also highly project specific. Therefore here are only some hints about the configuration at *StateMachine* level:

.. note:: these are only recommendations!

- It is recommended that the *Controller* contains one *StateMachineState* having as ActionItems the *MachineFG::Shutdown* and *MachineFG::ShutdownOS*
- It is expected, that the stm-daemon runs in the *MachineFG::Shutdown*, but no longer in the *MachineFG::ShutdownOS*.
- Usually there should be a SLEEP time (timeout) at some point during the Shutdown called Afterrun. In some real projects it is set to 10 minutes.
    - Via diagnostics it is possible to disable the AfterrunTimeout via a the RadpidShutdown concept. See more details about diagnostic interaction :ref:`here<state_machine_diag_ifs>`.
- The *SIGTERM* is expected to be sent by the exm-daemon to the stm-daemon while transiting to *MachineFG::ShutdownOS*,
    - the stm main thread will be the one making a clean shutdown of the stm-daemon, as it already does.
    - the stm main thread will therefore at some point terminate the :need:`SC_STM_SMM` making that the MachineFG::ShudownOS actionItem and further items in the ActionList will no more be traced.

.. uml:: diagrams/sequence/smm_shutdown_phase.puml

-------------------------
Example restart phase 
-------------------------

.. note:: 
    - The Restart sequence is the same as the Shutdown sequence but requesting 102 : S_Restart.
    - The S_Restart will request among other ActionItems the MachineFG::Restart and MachineFG::RestartOS.

.. warning:: 
    **OUT OF SCOPE**
    The Restart situation depicted here happens if an external request is received asking for Restarting the adaptive machine.
    A restart scenario during an update session is covered :ref:`here<state_machine_update_session>`.
    A restart scenario during a diagnostic session is covered :ref:`here<state_machine_diag_ifs>`.
