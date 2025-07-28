##########################
Application Launcher
##########################

.. sw_comp:: Application Launcher
   :id: SC_EXM_APL
   :status: accepted

   .. uml:: diagrams/sw_comp_app_launcher.puml

.. uml:: diagrams/ClassDiagram-app_launcher.puml

**Detailed Design**: :cpp:class:`exm::apl::ApplicationLauncher`

.. sw_diagram:: Application Launcher


***************************
Design Decisions
***************************
.. des_dec:: ApplicationInstanceLauncher
   :id: DD_APPLICATION_INSTANCE_LAUNCHER
   :status: accepted
   :relates_to: SC_EXM_APL
   
   Manages Application instances: 

   - Start/Stops of executable instances
   - Startup dependency of executable instances
   - State maintenance of the executable instances

   A component start/stop can be requested via the ``IAppInstanceLauncher`` interface:
   
   - When the start/stop is completed (i.e. running/idle application state are reached), the requester gets notified via the ``IAppInstanceLauncherNotificator`` class.
   - If a start/stop request fails, then the requester will be notified via the ``IAppInstanceLauncherNotificator`` class.
   - If a start /stop request is made on an application that is currently processed, then the first request gets cancelled (notification via ``IAppInstanceLauncherNotificator``) and the last request will be applied ("last request wins" strategy).
   - The operating system interface is abstracted by the ``IExecutor`` and ``IProcess`` interfaces.
   
***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_APL" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_APL" in tests
    :style: table
    :columns: id;status