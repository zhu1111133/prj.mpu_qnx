##########################
 Execution Client 
##########################

.. sw_comp::   Execution Client
    :id: SC_EXM_EXCLT
    :status: accepted

.. uml:: ./diagrams/ClassDiagram-exclt.puml

**Detailed Design**: 
    * :cpp:class:`bosch::vrte::exm::ExecutionClientExt`
    * :cpp:class:`exm::exclt::ExecutionClientImpl`

***************************
Design Decisions
***************************
.. des_dec:: Execution Client
   :id: DD_EXM_EXCLT
   :status: accepted
   :relates_to: SC_EXM_EXCLT

    Implements the:
        * Execution client functionality.
        * Extensions required by XAAP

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
   