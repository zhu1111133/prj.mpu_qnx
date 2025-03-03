.. _functionalities-reference-label:

***************
Features/ Main Functionalities
***************

**The State Management (STM) offers the following functionalities.**

.. note:: 
    - The State Management implementation (internal behavior and configuration) is based on the AUTOSAR 23-11 StateMachine concept.
    - The State Management APIs towards the other Functional Clusters remain AUTOSAR 21-11.
    - The State Management APIs towards the Adaptive (Platform) applications are based on AUTOSAR 23-11.

* Provides to the user via configuration the possibility to define the Startup, Restart and Shutdown sequences from the Adaptive Machine.
* Provides the functionality to request Function Group states to the Execution Manager based on the logical combination of external and internal conditions and information.
* Reacts on Platform Health Management Recovery Action and ExecutionManager ExecutionError information e.g. setting StateMachines into recovery states.
* Performs StateMachine State changes based on requests from Update and Configuration Management in the scope of an update session.
* Informs Adaptive Applications about StateMachine state changes. 
* Reacts on StateMachine transition requests from Adaptive (Platform) applications.
* Triggers StateMachine State transitions based on the changed state of NmNetworkHandlers (controlling partial networks and/or VLANs) and vice versa.

* (**DISABLED** for the release r24-04) Reacts on Diagnostic Reset Requests.
* (**PLANNED** for next releases) Informs Adaptive Applications about FunctionGroup state changes. 
