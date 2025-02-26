##########################
 Process Driver QNX
##########################

.. sw_comp:: QNX
    :id: SC_EXM_PRD_QNX
    :status: accepted

    .. uml:: diagrams/sw_comp_prd_qnx.puml 

.. uml:: diagrams/ClassDiagram-prd_qnx.puml 

**Detailed Design**: :cpp:class:`exm::prd::ProcessDriverBase`, :cpp:class:`exm::prd::ProcessDriver`

***************************
Design Decisions
***************************

.. des_dec:: Process Driver QNX
    :id: DD_EXM_PRD_QNX
    :status: accepted
    :relates_to: SC_EXM_PRD_QNX

    This component is a QNX abstraction layer that provides the functionality defines in IExecutor and IProcess. 
    Tracks the state of application:

        * termination of the process.
        * internal state reported by the application.
        * Spawns processes and apply limits to them.
        * Stores process IDs for each application.
        * Terminate (or kill if needed) processes.


.. des_dec:: Process resource management
    :id: DD_PROCESS_RESOURCE_MANAGEMENT
    :status: accepted
    :relates_to: SC_EXM_PRD_QNX, SC_EXM_MFE

    The AUTOSAR standard specifies the following configuration parameters as boundaries for process resource consumption:

    - ResourceConsumption.HeapUsage: Describes the heap usage of a process
    - ResourceConsumption.systemMemoryUsage: Describes the overall memory usage of a process

    The ExM uses the mechanism of POSIX rlimits in order to configure resource limits for processes. 
    Above mentioned boundaries are mapped to POSIX rlimit types as defined in the QNX documentation:

    - ResourceConsumption.HeapUsage -> RLIMIT_DATA
    - ResourceConsumption.systemMemoryUsage -> RLIMIT_AS

    This is applied in Process Driver QNX (:need:`SC_EXM_PRD_QNX`) and provided by Manifest Front End (:need:`SC_EXM_MFE`).

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_PRD_QNX" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_PRD_QNX" in tests
    :style: table
    :columns: id;status
   