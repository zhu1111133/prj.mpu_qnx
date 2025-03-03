######################################
InterfacePlugin DiagnosticMonitor
######################################

.. sw_comp:: Interface_DiagnosticMonitor
    :id: SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR
    :status: accepted

    This component instantiates an interface towards DiagnosticManagement. It is called by :need:`SC_STM_FGM` to report 
    when a FunctionGroup could not be set.

    Implements InitMonitor of ara::diag::Monitor in librb-diag.
    Is called once per power-cycle per FunctionGroup by StateManagement,
    thus the communication between StateManagement and DiagnosticManagement is established.
    Parameters: m_instanceSpecifier

    Implements ReportMonitorAction of ara::diag::Monitor in librb-diag.
    Called by FunctionGroupManager for each FunctionGroup, thus the failure is reset in DiagnosticManagement 
    on successful transition and a failure is set when transition was not successful.
    Parameters: kPassed / kFailed :ara::diag::MonitorAction 

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::Interface_DiagnosticMonitor`

.. des_dec:: Interface_DiagnosticMonitor Interactions
    :id: DD_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR

    This is how :need:`SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR` and :need:`SC_STM_FGM` interact.


        Here is a static view:

        .. uml::


            package DM{           
            component [librb-diag]
            interface DiagnosticMonitor
            }
            package STM{
            component DiagnosticMonitorIF
            component EH
            component FG
            }
            [librb-diag] - DiagnosticMonitor
            DiagnosticMonitor . DiagnosticMonitorIF : -
            DiagnosticMonitorIF . EH : -
            EH . FG : -
            

 
        Here is a dynamic view:

        .. uml::

            box DM
                participant DiagnosticMonitor
            end box
            box STM
                participant DiagnosticMonitorIF
                participant EH
                participant FG
                
            end box

            DiagnosticMonitorIF -> DiagnosticMonitor : reportInitMonitor

            FG -> EH: [EV_EH_DIAGMONITOR_CREATE_INSTANCE]
            EH -> DiagnosticMonitorIF: [EV_EH_DIAGMONITOR_CREATE_INSTANCE]

            FG -> EH: [EV_EH_DIAGMONITOR_REGISTER_EVENT]
            EH -> DiagnosticMonitorIF: [EV_EH_DIAGMONITOR_REGISTER_EVENT]

            FG -> EH: [EV_FGM_SET_FG_STATE_SUCCESS, \nEV_FGM_SET_FG_STATE_FAIL]
            
            EH -> DiagnosticMonitorIF: [EV_FGM_SET_FG_STATE_SUCCESS, \nEV_FGM_SET_FG_STATE_FAIL,\nEV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED]
            note left
                EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED is 
                disabled, since no ComponentState
            end note 
            DiagnosticMonitorIF -> DiagnosticMonitor : ReportMonitorAction(ara::diag::MonitorAction::kPassed / ara::diag::MonitorAction::kFailed)

            FG -> EH: [EV_EH_DIAGMONITOR_DESTROY_INSTANCE]
            EH -> DiagnosticMonitorIF: [EV_EH_DIAGMONITOR_DESTROY_INSTANCE]


        more detailed dynamic views 
        
        .. uml:: ../../SequenceDiagrams/internal/12_95_detailed_LCM_Errorhandling.puml

        .. uml:: ../../SequenceDiagrams/external/08_DiagnosticMonitor_FunctionGroups.puml

        .. Disabled since of Component Management
        .. .. uml:: ../../SequenceDiagrams/external/08_DiagnosticMonitor_CM.puml
