.. _ara_exclt:

##################################################
Ara Execution Client (Ara execution Client lib)
##################################################

.. sw_comp:: Ara Execution Client (Ara execution Client lib)
   :id: SC_ARA_EXEC_EXECUTION_CLIENT
   :status: accepted

Implements the Execution Client AUTOSAR public API.
Each Process shall create an instance of this class to report its state.

The implementation in exm::exclt::ExecutionClientImpl is hidden from the user behind 
a pseudo-implementation in the ara::exec::ExecutionClientR211.cpp file (pseudo-PIMPL design pattern). 

.. uml:: diagrams/sw_comp_ara_exec_client.puml

**Provided Interface:**
   * :cpp:class:`ara::exec::IExecutionClient`

**Detailed Design:**    
   * :cpp:class:`exm::exclt::ExecutionClientImpl`

***************************
Design  Decisions
***************************
.. des_dec:: ReportExecutionState
   :id: DD_REPORT_EXECUTION_STATE
   :status: accepted
   :relates_to: SC_ARA_EXEC_EXECUTION_CLIENT, SC_EXM_EXCLT, SC_EXM_UTILS
   
   - A write file descriptor of a pipe is inherited from the exmd process (parent) to each spawned processes.
   - They are made known via a well defined environment variable.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_EXCLT" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_EXCLT" in tests
    :style: table
    :columns: id;status