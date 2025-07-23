.. _application_worker_arch:

##########################
Application Worker
##########################

.. sw_comp:: Application Worker
   :id: SC_EXM_APW
   :status: accepted

Manages start and stop requests for application instances:

    - Forwards request made to the Application Launcher by serializing the notifications via IPC
    - Starts and stops application instances
    - Each application instance has a callback function (handler) stored in the requestArray as an instance of the ApplicationWorkerRequest class
    - Creates the "EM_AppWorker" notification thread. In this thread:
        If available, reads data that is available as an ApplicationWorkerMessage from the notification channel and 
        calls the corresponding handler for the message. The handler is of type IAppInstanceWorkerNotificator; it calls the callback 
        function AppInsStatusChanged() to indicate a new state of AppInstance

**Application Worker forms one software component together with Application Launcher**

References:
   - :ref:`Application Launcher<application_launcher_arch>`

.. uml:: ./diagrams/sw_comp_app_worker.puml 

**Provided Interface:**
    * :cpp:class:`exm::IAppInstanceWorker`
    * :cpp:class:`exm::IAppInstanceWorkerNotificator` implementation in: :ref:`Function Group Manager<function_group_manager>`

**Required Interface:**
    * :cpp:class:`exm::IAppInstanceLauncher` implementation in: :ref:`Application Launcher<application_launcher_arch>`

**Detailed Design:**
    * :cpp:class:`exm::apw::ApplicationWorker`
    * :cpp:class:`exm::apw::ApplicationWorkerRequest`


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