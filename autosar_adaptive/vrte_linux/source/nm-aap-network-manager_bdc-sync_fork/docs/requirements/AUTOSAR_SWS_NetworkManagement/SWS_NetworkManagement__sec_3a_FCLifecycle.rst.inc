Functional Cluster Lifecycle
============================


Startup
-------

No special startup handling needed for Network Management. The environment is expected to take care that Network Management is running and able to serve communication requests as soon as network communication is needed. If and how the Nm is actually start up in advance depends on platform constraints like e.g. fast (re-)start etc.


Shutdown
--------

.. sw_req:: Communication Shutdown
   :id: SWS_ANM_00090
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MAIN, SC_NM_NETWORK_MANAGEMENT, SC_NM_UDP
   
   When a *SIGTERM* is received by NM, any active Network Requests shall be withdrawn and *NetworkCurrentState* shall be set to kNoCom. Afterwards all provided service offers shall be stopped.
   
   (`RS_Nm_00043`_)
   
   .. verify:: Shutdown of NM
      :id: VC_SWS_ANM_00090
      
      When a *SIGTERM* is received by NM, any active Network Requests shall be withdrawn and *NetworkCurrentState* shall be set to kNoCom. Afterwards all provided service offers shall be stopped.
   
Note: The NetworkHardware might be shutdown afterwards. It is assumed that StateManagement takes care that no shutdown is initiated while Network Communication is still needed and that active Network Requests during shutdown are an exceptional situation.

