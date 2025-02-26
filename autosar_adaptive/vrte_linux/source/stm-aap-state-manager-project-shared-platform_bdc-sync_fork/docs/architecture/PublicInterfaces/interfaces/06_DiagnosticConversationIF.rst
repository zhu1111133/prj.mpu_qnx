######################################
InterfacePlugin DiagnosticConversation
######################################

.. sw_comp:: Interface_DiagnosticConversation
    :id: SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION
    :status: accepted
    

    This component instantiates an interface towards DiagnosticManagement. DiagnosticManagement reflects its internal
    state via this interface. Diagnostics internal state will be considered in :need:`SC_STM_OSM`

    

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::Interface_DiagnosticConversation`

.. des_dec:: Interface_DiagnosticConversation Interactions
    :id: DD_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION

    This is how :need:`SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION` and ara::diag::DiagnosticConversation interact.


        Here is a static view:

        .. uml::

            package DM{           
            component [librb-diag]
            interface DiagnosticConversation
            }
            package STM{
            component DiagnosticConversationIF
            component EH
            component OSM
            }
            [librb-diag] - DiagnosticConversation
            DiagnosticConversation . DiagnosticConversationIF : -
            DiagnosticConversationIF . EH : -
            EH .OSM : -

 
    Here is a dynamic view:

    .. uml::

        box DM
            participant DiagnosticConversation
        end box

        box STM
            participant DiagnosticConversationIF
            participant EH
            participant OSM
        end box

        DiagnosticConversation -> DiagnosticConversationIF : ara::diag::ActivityStatusType::kActive / ara::diag::ActivityStatusType::kInactive
        DiagnosticConversationIF -> EH : EV_EH_DIAG_ACTIVITY_ACTIVE / EV_EH_DIAG_ACTIVITY_INACTIVE
        EH -> OSM : EV_EH_DIAG_ACTIVITY_ACTIVE / EV_EH_DIAG_ACTIVITY_INACTIVE