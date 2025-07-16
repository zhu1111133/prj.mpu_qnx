######################################
InterfacePlugin DiagnosticMonitor
######################################

.. sw_comp:: Interface_DiagnosticMonitor
    :id: SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR
    :status: accepted

    This component instantiates an interface towards DiagnosticManagement. it is called by :need:`SC_STM_FGM` and :need:`SC_STM_CM` to report 
    when either a FunctionGroup or a Component State could not be set. 

    

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::Interface_DiagnosticMonitor`

.. des_dec:: Interface_DiagnosticMonitor Interactions
    :id: DD_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR

    This is how :need:`SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR` and :need:`SC_STM_FGM` respective :need:`SC_STM_CM` interact.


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
            component CM
            }
            [librb-diag] - DiagnosticMonitor
            DiagnosticMonitor . DiagnosticMonitorIF : -
            DiagnosticMonitorIF . EH : -
            EH . FG : -
            EH .. CM : -

 
        Here is a dynamic view:

        .. uml::

            box DM
                participant DiagnosticMonitor
            end box
            box STM
                participant DiagnosticMonitorIF
                participant EH
                participant FG
                participant CM
            end box

            DiagnosticMonitorIF -> DiagnosticMonitor : reportInitMonitor

            FG -> EH: [EV_EH_DIAGMONITOR_CREATE_INSTANCE]
            EH -> DiagnosticMonitorIF: [EV_EH_DIAGMONITOR_CREATE_INSTANCE]

            FG -> EH: [EV_EH_DIAGMONITOR_REGISTER_EVENT]
            EH -> DiagnosticMonitorIF: [EV_EH_DIAGMONITOR_REGISTER_EVENT]

            FG -> EH: [EV_FGM_SET_FG_STATE_SUCCESS, \nEV_FGM_SET_FG_STATE_FAIL]
            CM -> EH: EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED
            EH -> DiagnosticMonitorIF: [EV_FGM_SET_FG_STATE_SUCCESS, \nEV_FGM_SET_FG_STATE_FAIL,\nEV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED]
            DiagnosticMonitorIF -> DiagnosticMonitor : ReportMonitorAction(ara::diag::MonitorAction::kPassed / ara::diag::MonitorAction::kFailed)

            FG -> EH: [EV_EH_DIAGMONITOR_DESTROY_INSTANCE]
            EH -> DiagnosticMonitorIF: [EV_EH_DIAGMONITOR_DESTROY_INSTANCE]


        more detailed dynamic views 
        
        .. uml:: ../../SequenceDiagrams/internal/12_95_detailed_LCM_Errorhandling.puml

        .. uml:: ../../SequenceDiagrams/external/08_Errorhandling.puml
