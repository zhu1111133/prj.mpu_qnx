##########################
Functional Group Manager
##########################

.. sw_comp:: Function Group Manager
   :id: SC_EXM_FGM
   :status: accepted

   .. uml:: diagrams/sw_comp_fgm.puml

.. uml:: diagrams/ClassDiagram-function_group_manager.puml

**Detailed Design**: :cpp:class:`exm::FuncGroupManager`

***************************
Design Decisions
***************************

.. des_dec:: Function Group Manager
    :id: DD_EXM_FGM
    :status: accepted
    :relates_to: SC_EXM_FGM

    Manages the function group state change request coming from the Function Group Controller.

    Depending on the startup configuration of the processes, applications will be selected for stopping, starting or a sequence of stop/start that describes a restart.

    In case of an application entering timeout while in state transition, it will be restarted by the number of restart attempts left.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_FGM" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_FGM" in tests
    :style: table
    :columns: id;status
