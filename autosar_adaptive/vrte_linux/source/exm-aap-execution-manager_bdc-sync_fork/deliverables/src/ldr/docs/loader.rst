##########################
Loader Interface
##########################

.. sw_comp:: Loader
   :id: SC_EXM_LDR
   :status: accepted

.. uml:: ./diagrams/ClassDiagram-ldr.puml   

**Detailed Design**: :cpp:class:`exm::ldr::InstanceIf`

***************************
Design Decisions
***************************

.. des_dec:: Loader
    :id: DD_LOADER
    :status: accepted
    :relates_to: SC_EXM_LDR

    Provides the configuration interface to the outside world.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_LDR" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_LDR" in tests
    :style: table
    :columns: id;status
   