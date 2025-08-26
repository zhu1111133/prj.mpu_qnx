##########################
 Execution Manager Base
##########################

.. sw_comp::  Execution Manager Base
    :id: SC_EXM_BASE
    :status: accepted

.. uml:: ./diagrams/ClassDiagram-execution_manager_base.puml    

***************************
Design Decisions
***************************
.. des_dec:: Execution Manager Base
   :id: DD_EXM_BASE
   :status: accepted
   :relates_to: SC_EXM_BASE

    Encapsulates the base functionality of the execution manager daemon (process management).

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
   