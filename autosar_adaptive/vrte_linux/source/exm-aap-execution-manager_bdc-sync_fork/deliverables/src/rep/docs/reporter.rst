##########################
Error Reporter
##########################

.. sw_comp:: Error Reporter
    :id: SC_EXM_REP
    :status: accepted

.. uml:: ./diagrams/ClassDiagram-rep.puml    

**Detailed Design**: :cpp:class:`exm::rep::Reporter`

***************************
Design Decisions
***************************

.. des_dec:: Error Reporter
    :id: DD_EXM_REP
    :status: accepted
    :relates_to: SC_EXM_REP

    Error reporting component. Provides project specific callback definition for error reaction.

    We differentiate between: - Process specific error reporting (recoverable) - critical error reporting (unrecorevable).       

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_REP" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_REP" in tests
    :style: table
    :columns: id;status
   