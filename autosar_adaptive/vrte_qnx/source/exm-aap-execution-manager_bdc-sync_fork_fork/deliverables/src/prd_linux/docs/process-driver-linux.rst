.. _process_driver_linux:

##########################
 Process Driver Linux
##########################

.. sw_comp::  Process Driver Linux
    :id: SC_EXM_PRD_LINUX
    :status: accepted

This component is a Linux abstraction layer that provides the functionality defines in IExecutor and IProcess. 
Tracks the state of application:

    * termination of the process.
    * internal state reported by the application.
    * Spawns processes and apply limits to them.
    * Stores process IDs for each application
    * Terminate (or kill if needed) processes.

.. uml:: diagrams/sw_comp_prd_linux.puml

**Process Driver Linux forms one software component together with Process Driver Base**

**Detailed Design:**
    * :cpp:class:`exm::prd::ProcessDriverBase`
    * :cpp:class:`exm::prd::ProcessDriver`

***************************
Design Decisions
***************************

.. des_dec:: Process Driver Linux
    :id: DD_EXM_PRD_LINUX
    :status: accepted
    :relates_to: SC_EXM_PRD_LINUX

.. des_dec:: Process Retry Processing Linux
    :id: DD_PROCESS_RETRY_PROCESSING_LINUX
    :status: accepted
    :relates_to: SC_EXM_PRD_LINUX

    In a Linux environment, if a process fails to start, retry processing is not performed because there is no case that can be retried.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_PRD_LINUX" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_PRD_LINUX" in tests
    :style: table
    :columns: id;status
   