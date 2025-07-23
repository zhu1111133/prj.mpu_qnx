##########################
Functional Group Channel
##########################

.. sw_comp::  Functional Group Channel
   :id:  SC_EXM_FGCHNL
   :status: accepted

.. uml:: diagrams/ClassDiagram-function_group_channel.puml   

**Detailed Design**: :cpp:class:`exm::FuncGroupMessage`

***************************
Design Decisions
***************************
.. des_dec:: Functional Group Channel
    :id: DD_EXM_FGCHNL
    :status: accepted
    :relates_to: SC_EXM_FGCHNL

    IPC handling and serialization of messages for the communication between the state client (state manager process) and the execution manager process.

    Each message is received as a FuncGroupMessage and gets then interpreted to one of the specialized message.

    .. uml:: diagrams/class_diagram_fgmessage.puml

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_FGCHNL" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_FGCHNL" in tests
    :style: table
    :columns: id;status