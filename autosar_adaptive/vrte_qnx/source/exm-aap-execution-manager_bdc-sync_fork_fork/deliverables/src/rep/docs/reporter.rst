.. _reporter:

##########################
Error Reporter
##########################

.. sw_comp:: Error Reporter
    :id: SC_EXM_REP
    :status: accepted    

Error reporting component. Provides project specific callback definition for error reaction.

.. uml:: diagrams/sw_comp_reporter.puml

**Provided Interface:**
    * :cpp:class:`exm::rep::IApplicationError`
    * :cpp:class:`exm::rep::ICriticalError`

**Required Interface:**
    * :cpp:class:`exm::prd::IExecInstanceStaticDataAccessor`

**Detailed Design:**
    * :cpp:class:`exm::rep::Reporter`

***************************
Design Decisions
***************************

.. des_dec:: Error Reporter
    :id: DD_EXM_REP
    :status: accepted
    :relates_to: SC_EXM_REP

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
   