.. _execution_manager_base:

##########################
 Execution Manager Base
##########################

.. sw_comp::  Execution Manager Base
    :id: SC_EXM_BASE
    :status: accepted   

Encapsulates the base functionality of the execution manager daemon (process management):
    Instantiates all basic sub-components of ExM and calls the start and/or init routines of them.
    It does set up everything that is necessary to handle process startup, monitoring and shutdown,
    but does not work standalone, as the input which processes to start is missing. 
    The specialization sub-class is called to extend the basic functionality after all basic su-components are started. 

**Execution Manager Base is a base class of Execution Manager Full and therefore forms one software component together with it.**

References:
   - :ref:`Execution Manager Full<execution_manager_full>`

**Provided Interface:**
    * :cpp:class:`exm::em::IEarlyAppAccessor` implementation in: :ref:`ManifestFrontEnd<manifest_front_end>`

**Detailed Design**: 
    * :cpp:class:`exm::em::ExecutionManagerBase`

***************************
Design Decisions
***************************
.. des_dec:: Execution Manager Base
   :id: DD_EXM_BASE
   :status: accepted
   :relates_to: SC_EXM_BASE

   The execution manager shall ignore safe-catchable POSIX signals to terminate, and do not perform any self-termination as long as one or more child-processes are still running.

   The safe-catchable POSIX signals are in the following list:

   - SIGALRM
   - SIGHUP
   - SIGINT
   - SIGIO
   - SIGPOLL
   - SIGPROF
   - SIGQUIT
   - SIGTERM
   - SIGUSR1
   - SIGUSR2
   - SIGVTALRM

   Ignoring any other termination signals would lead to undefined behavior and therefore the default signal handling action, in this case abnormal termination, shall be performed.


***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_BASE" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_BASE" in tests
    :style: table
    :columns: id;status
   