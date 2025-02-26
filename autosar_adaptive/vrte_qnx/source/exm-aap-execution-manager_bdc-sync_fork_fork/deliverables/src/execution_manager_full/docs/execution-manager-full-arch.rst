.. _execution_manager_full:

#################################
Execution Manager Full
#################################

.. sw_comp:: ExecutionManagerFull
    :id: SC_EXM_EM_FULL
    :status: accepted

Encapsulates the full functionality of the execution manager daemon. This is used in the main() of the daemon process: 

**Execution Manager Full is a sub-class of Execution Manager Base and therefore forms one software component together with it.**

References:
   - :ref:`Execution Manager Base<execution_manager_base>`

**Detailed Design**: 
    * :cpp:class:`exm::em::ExecutionManagerFull`

**The following diagram shows the instantiation of an ExecutionManagerFull object.
The numbers indicate the order of instantiation of the base classes.**

.. uml:: ../../../../docs/software_analysis/diagrams/EM_ExmMgrFull_NoNamespace_Class.puml
    :scale: 45%

**The following diagram shows how the system starts, starting from main() and Execution Manager Full.**

.. uml:: ../../../../docs/software_analysis/diagrams/EM_System_Starting_Sequence.puml
    :scale: 50%

**State Transition diagram for exm overall**

.. uml:: diagrams/ClassStateTransitionDiagram-execution_manager_full.puml

**State Transition table for exm overall**

   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   ||                              ||                     || **Manifest Read**   || **Preparation**     || **Startup**         || **Running**         || **Unrecoverable**   ||                     |
   ||                              || **Enter**           || **Phase**           || **Phase**           || **Phase**           || **Phase**           || **State**           || **Exit**            |
   +===============================+======================+======================+======================+======================+======================+======================+======================+
   || A1:                          ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Success to Spawn             || Manifest Read Phase || N.P.                || N.P.                || N.P.                || N.P.                || N.P.                || N.P.                |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || B1:                          ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Success to Read Manifest     || N.P.                || Preparation Phase   || N.P.                || N.P.                || N.P.                || N.P.                || N.P.                |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || B2:                          ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Fail to Read Manifest        || N.P.                || Exit                || N.P.                || N.P.                || N.P.                || N.P.                || N.P.                |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || C1:                          ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Success to Prepare           || N.P.                || N.P.                || Startup Phase       || N.P.                || N.P.                || N.P.                || N.P.                |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || C2:                          ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Fail to Prepare              || N.P.                || N.P.                || Exit                || N.P.                || N.P.                || N.P.                || N.P.                |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || D1:                          ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Reach to Startup             || N.P.                || N.P.                || N.P.                || Running Phase       || N.P.                || N.P.                || N.P.                |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || D2:                          ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Fail to reach to             ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Startup                      || N.P.                || N.P.                || N.P.                || Exit                || N.P.                || N.P.                || N.P.                |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || E:                           ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || Unrecoverable transition     ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || error                        || N.P.                || N.P.                || N.P.                || N.P.                || Unrecoverable State || N.P.                || N.P.                |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || F:                           ||                     ||                     ||                     ||                     ||                     ||                     ||                     |
   || W/D Expired                  || N.P.                || N.P.                || N.P.                || N.P.                || N.P.                || Enter               || Enter               |
   +-------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+

   | Running Phase is a stable state, state transition will always manage to reach to it.
   | When the state transitions to unrecoverable state, OS reboot is performed via W/D.


***************************
Design Decisions
***************************

.. des_dec:: DynamicComponentExecutionandInteraction
    :id: DD_DYNAMIC_EXECUTION_INTERACTION
    :status: accepted
    :relates_to: SC_EXM_EM_FULL

    A fundamental design decision is the dynamism within the exmd process, i.e. how and in which order the components within exmd are invoked.
    
    Basically, there are three options.

    1. Thread- and polling-based execution. Each component runs in a dedicated thread (or are invoked in one large main loop), polls its external and internal inputs, performs calculations and writes outputs. To ensure independent execution, all communication via components must happen asynchronously, i.e. via queues or pipes. This includes outside events such as timeouts.
        * Simple, clear execution order
        * Data integrity ensured without locks
        * Slow reaction on new inputs
        * Communication overhead

    2. Direct event-based execution. Only components handling some kind of external input (including signals and timeouts) run dedicated threads, internal calls between components are done synchronously (i.e. directly via interface calls). Concurrent external inputs may happen, thus locking shared data is necessary.
        * Fast reaction on external inputs
        * Good testability of individual components
        * Many resources require a lock 
        * Not-so-obvious execution flow, prone to race conditions and deadlocks

    3. Event-based execution with main dispatcher. As a combination of the above, the third approach collects all external inputs in some kind of main execution dispatcher, which calls components synchronously as in concept 2. Thus, incoming events are handled one-by-one, making the execution flow more clear and avoiding locks. Unrelated execution paths may also be dispatched in parallel with worker threads.
        * Fast reaction on inputs
        * Clear execution order
        * Data integrity ensured without locks
        * High initial cost to set up dispatcher, complex event collection and distribution logic
        * All external inputs/events must be channeled through main dispatcher

    **Decision for exmd**
        Due to the need for high reaction times and moderate initial effort, the second approach was chosen for exmd. Components without external inputs such as APL or FGM are "threadless", i.e. they don't execute a dedicated thread. Instead, the code is executed in one of the "input" threads, e.g. the TimeoutServer thread or the FGCTRL input thread.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_EM_FULL" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_EM_FULL" in tests
    :style: table
    :columns: id;status