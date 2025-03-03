===========================
MachineFG - FunctionGroup
===========================
-------------
State diagram
-------------

* transition to **STARTUP** -- is triggered by ExecutionManager (EXM) automatically on start-up.

* Transition to **SHUTDOWN** -- all FunctionGroups are in state OFF.

* Transition to **RESTART** -- all FunctionGroups are in state OFF.

* Transition to **RESTART_OS** -- assuming all platform processes except (STM,PHM,EXM) are terminated. A dedicated process triggers a OS restart.

* Transition to **SHUTDOWN_OS** -- assuming all platform processes except (STM,PHM,EXM) are terminated. A dedicated process triggers a OS shutdown.