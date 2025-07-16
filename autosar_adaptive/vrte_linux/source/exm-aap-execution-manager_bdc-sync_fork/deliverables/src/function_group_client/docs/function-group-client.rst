##########################
Function Group Client
##########################

.. sw_comp:: Function Group Client
   :id: SC_EXM_FGCLT
   :status: accepted

.. uml:: ./diagrams/ClassDiagram-function_group_client.puml   

**Detailed Design**: :cpp:class:`exm::FuncGroupClient`

***************************
Design Decisions
***************************
.. des_dec:: Functional Group Client
    :id: DD_EXM_FGCLT
    :status: accepted
    :relates_to: SC_EXM_FGCLT

    Client part of the Function Group functionality which is integrated into the SM. 
    Implements the state client flavour of the XAAP. :need:`SC_EXM_STATE_CLIENT`
    is implemented on to of this component.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_FGCLT" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_FGCLT" in tests
    :style: table
    :columns: id;status
   