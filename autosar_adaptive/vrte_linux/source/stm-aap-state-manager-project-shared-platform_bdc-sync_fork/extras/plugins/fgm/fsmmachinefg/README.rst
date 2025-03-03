===========================
MachineFG - FunctionGroup
===========================
-------------
State diagram
-------------

.. uml:: fsmmachinefg.plantuml

This plugin is part of the StateManager configuration option.

This is the only **MANDATORY** plugin - as per AUTOSAR SWS the Function Group MachineFG must always be supported. Nevertheless the configuration of this StateMachine may be extended - depending on what states the project has defined for the MachineFG.

This plugin sets the behavior of the MachineStateFunctionGroup - see AUTOSAR SWS.

* transition to **STARTUP** -- is triggered by ExecutionManager (EXM) automatically on start-up.

* Transition to **SHUTDOWN** -- all FunctionGroups are in state OFF.

* Transition to **RESTART** -- all FunctionGroups are in state OFF.

* Transition to **RESTART_OS** -- assuming all platform processes except (STM,PHM,EXM) are terminated. A dedicated process triggers a OS restart.

* Transition to **SHUTDOWN_OS** -- assuming all platform processes except (STM,PHM,EXM) are terminated. A dedicated process triggers a OS shutdown.