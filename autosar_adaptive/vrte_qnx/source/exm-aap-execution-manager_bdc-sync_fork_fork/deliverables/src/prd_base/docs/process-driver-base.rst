.. _process_driver_base:

##########################
 Process Driver Base
##########################

.. sw_comp:: Process Driver Base
    :id: SC_EXM_PRD_BASE
    :status: accepted

The main task of exmd is to start and stop processes in the system. To ensure any variations in the 
used operating system don’t propagate to the core logic of exmd, the PRD was introduced which encapsulates 
the interaction between exmd and the used operating system (OS). It is responsible both for starting 
processes and for using the OS to monitor process states. In effect, it is also responsible for mapping 
the internal ApplicationID to any OS-specific identifier, such as the PID.

Other components (i.e. the Application Launcher :need:`SC_EXM_APL`) communicate with the PRD via the 
:cpp:class:`exm::apl::IExecutor` and :cpp:class:`exm::apl::IProcess` interface, using the interaction pattern described in :need:`SC_EXM_PRD_BASE`.

    .. uml:: diagrams/sw_comp_prd_base.puml        

**Process Driver Base should be viewed as one software component with either Process Driver Linux or Process Driver QNX**

References:
    * :ref:`Process Driver Linux<process_driver_linux>`
    * :ref:`Process Driver QNX<process_driver_qnx>`

**Provided Interface:**
    * :cpp:class:`exm::prd::IExecInfo`
    * :cpp:class:`exm::prd::IExecInstanceStaticDataAccessor`
    * :cpp:class:`exm::prd::IResourceGroupStaticDataAccessor`

**Required Interface:**
    * :cpp:class:`exm::apl::IExecutor`
    * :cpp:class:`exm::apl::IProcess`
    * :cpp:class:`exm::fds::IProcessFd`
    * :cpp:class:`exm::utils::ISecurityPolicy`
    * :cpp:class:`exm::rep::ICriticalError`

**Detailed Design:** 
    * :cpp:class:`exm::prd::ProcessDriverBase`
    * :cpp:class:`exm::prd::StateReporter`
    * :cpp:class:`exm::prd::StateNotification`
    * :cpp:class:`exm::prd::ExecInfo`

***************************
Design  Decisions
***************************

.. des_dec::  Process Driver Base
    :id: DD_EXM_PRD_BASE
    :status: accepted
    :relates_to: SC_EXM_PRD_BASE

XAAP is supposed to support both a Linux and QNX variant. Those operating systems however have different preferences 
on how to create new processes. QNX prefers the ‘spawn’ command whereas for Linux ‘fork/exec’ is preferred.

To easily accommodate these variations in PRD, the decision was made to create a ProcessDriverBase class which manages 
interaction with other rb-exmd daemon components (such as the MFE) and handles common process termination tracking.

Subclasses have to implement the actual spawn and termination calls to start and stop processes. The correct subclass is 
selected and checked at compile time using the build system.

The Process state reporting is managed by the :cpp:class:`exm::prd::StateReporter` and :cpp:class:`exm::prd::StateNotification` classes.

    Note:
        * It is enough to call one single method from exm::prd::IExecInstanceStaticDataAccessor to get all required data for Process spawn.
        * The StateReporter thread sleeps 10 ms per loop to reduce cpu load. Time needs to be adjusted as necessary.
        * If the process fails to start, retry starting the process if there is possibility the succeed to start process.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_PRD_BASE" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_PRD_BASE" in tests
    :style: table
    :columns: id;status
   