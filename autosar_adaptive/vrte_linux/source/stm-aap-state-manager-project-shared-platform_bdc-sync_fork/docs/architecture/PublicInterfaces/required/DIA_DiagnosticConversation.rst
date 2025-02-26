============================
DIA - DiagnosticConversation
============================

Plugin interface to interact with DiagnosticManagement.

.. pub_if:: activityStatusNotifier
    :id: PUB_ARA_DIA_CONVERSATION_ACTIVITY_STATUS
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION
    :tags: architecture_public_Interfaces
    
    StateManagement has to register to this interface of Diagnostics thus it can receive status changes of Diagnosis.
    Information is used within OperationalStateManager to prevent shutdown/restart when a diagnostic session is ongoing
    Parameters: 
    f_activityStatus :ara::diag::ActivityStatusType
