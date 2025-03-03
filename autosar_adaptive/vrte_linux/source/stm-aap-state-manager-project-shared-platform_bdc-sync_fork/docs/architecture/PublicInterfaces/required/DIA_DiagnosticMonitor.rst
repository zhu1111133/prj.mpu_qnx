=======================
DIA - DiagnosticMonitor
=======================

Plugin interface to interact with DiagnosticManagement's monitor.

.. pub_if:: InitMonitor
    :id: PUB_ARA_DIA_MONITOR_INIT_MONITOR
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR
    :tags: architecture_public_Interfaces
   
    Called once per power-cycle per FunctionGroupby StateManagement,
    thus the communication between StateManagement and DiagnosticManagement is established.
    Parameters: 
    m_instanceSpecifier 
    
.. pub_if:: ReportMonitorAction
    :id: PUB_ARA_DIA_MONITOR_REPORT_MONITOR_ACTION
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR
    :tags: architecture_public_Interfaces
   
    - Called by FunctionGroupManager for each FunctionGroup, 
      thus the failure is reset in DiagnosticManagement on successful transition and a failure is set when transition was not successful.
    - Called by ComponentManager for every Component on every transition, thus the failure is set when transition was not successful.
    Parameters: 
    ara::diag::MonitorAction::kPassed / ara::diag::MonitorAction::kFailed : ara::diag::MonitorAction 

    

