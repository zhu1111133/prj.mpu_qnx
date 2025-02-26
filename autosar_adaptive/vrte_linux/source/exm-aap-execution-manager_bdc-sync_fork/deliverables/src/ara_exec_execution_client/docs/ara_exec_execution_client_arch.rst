##################################################
Ara Execution Client (Ara execution Client lib)
##################################################

.. sw_comp:: Ara Execution Client (Ara execution Client lib)
   :id: SC_ARA_EXEC_EXECUTION_CLIENT
   :status: accepted

.. uml:: ./diagrams/ara_exec_execution_client.puml

**Detailed Design**: 
   
   - :cpp:class:`ara::exec::ExecutionClient`

***************************
Design  Decisions
***************************
.. des_dec:: ReportExecutionState
   :id: DD_REPORT_EXECUTION_STATE
   :status: accepted
   :relates_to: SC_ARA_EXEC_EXECUTION_CLIENT, SC_EXM_EXCLT, SC_EXM_UTILS
   
   - A write file descriptor of a pipe is inherited from the exmd process (parent) to each spawned processes.
   - They are made known via a well defined environment variable.
   - pseudo-PIMPL pattern shall be used, so that the customer doesn’t see the implementation in Execution Client Component (:need:`SC_EXM_EXCLT`).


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