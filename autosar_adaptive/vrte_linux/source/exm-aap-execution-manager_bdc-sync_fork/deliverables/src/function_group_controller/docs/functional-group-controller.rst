#############################
Functional Group Controller
#############################

.. sw_comp:: Functional Group Controller
    :id: SC_EXM_FGCTRL
    :status: accepted

    .. uml:: diagrams/sw_comp_fgcontroller.puml

.. uml:: diagrams/ClassDiagram-function_group_controller.puml    
 
**Detailed Design**: :cpp:class:`exm::FuncGroupController`

***************************
Design Decisions
***************************
.. des_dec:: Functional Group Client
    :id: DD_EXM_FGCTRL
    :status: accepted
    :relates_to: SC_EXM_FGCTRL

    Forwards function group requests to the Function Group Manager. Decouples the business logic from extern details.

    It uses the Function Group Channel (:need:`SC_FGCHNL`) to read and write the request and response on the IPC channel.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_FGCTRL" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_FGCTRL" in tests
    :style: table
    :columns: id;status
   