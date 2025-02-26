=====================
DIA - EcuResetRequest
=====================

Interfaces to interact with Adaptive Diagnostics.

.. warning:: The StateMachine approach does not implement the interaction with DIA. The integration is planned for releases newer as r24-04.

.. pub_if:: RequestReset
    :id: PUB_ARA_STM_REQUESTRESET
    :status: draft
    :realized_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST
    :safety_level: ASIL-B
    :tags: architecture_public_Interfaces
    

    Virtual method to be implemented by StateManagement. Has to be instantiated per DiagnosticAddress.
    Called by Diagnostics to check if the requested reset could be carried out
    Parameters:
    
    * resetType : [kSoftReset; kHardReset; kKeyOffOnReset; kCustomReset]
    * id : id of the customReset
    * metaInfo : diag::MetaInfo 
    * cancellationHandler

.. pub_if:: ExecuteReset
    :id: PUB_ARA_STM_EXECUTERESET
    :status: draft
    :realized_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST
    :safety_level: ASIL-B
    :tags: architecture_public_Interfaces
    

    Virtual method to be implemented by StateManagement. Has to be instantiated per DiagnosticAddress.
    Called by Diagnostics to execute the previously requested reset with the help of StateManagement
    Parameters: 

    * metaInfo : diag::MetaInfo

.. pub_if:: EnableRapidShutdown
    :id: PUB_ARA_STM_ENABLERAPIDSHUTDOWN
    :status: draft
    :realized_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST
    :safety_level: ASIL-B
    :tags: architecture_public_Interfaces

    Virtual method to be implemented by StateManagement. Has to be instantiated per DiagnosticAddress.
    Called by Diagnostics to force StateManagement to en- /disable the rapid shutdown.
    Parameters: 

    * enable : boolean
    * metaInfo : diag::MetaInfo
    * cancellationHandler

