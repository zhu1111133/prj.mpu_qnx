##########################
Application Worker
##########################

.. sw_comp:: Application Worker
   :id: SC_EXM_APW
   :status: accepted

   .. uml:: ./diagrams/sw_comp_app_worker.puml
   
.. uml:: ./diagrams/ClassDiagram-app_worker.puml

**Detailed Design**: :cpp:class:`exm::apw::ApplicationWorker`


***************************
Design Decisions
***************************
.. des_dec:: Application Worker
   :id: DD_EXM_APW
   :status: accepted
   :relates_to: SC_EXM_APW

    Forwards request made to the Application Launcher by serializing the notifications via IPC. 

    Decouples the business logic from the extern details (threads, IPC, ...).

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_APW" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_APW" in tests
    :style: table
    :columns: id;status