=====================
DIA - EcuResetRequest
=====================

Interfaces to interact with Adaptive Diagnostics.

.. pub_if:: RequestReset
    :id: PUB_ARA_STM_REQUESTRESET
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST
    :tags: architecture_public_Interfaces
    

    Virtual method to be implemented by StateManagement. Has to be instatiated per DiagnosticAddress.
    Called by Diagnostics to check if the requested reset could be carried out
    Parameters:
    
    * resetType : [kSoftReset; kHardReset; kKeyOffOnReset; kCustomReset]
    * id : id of the customReset
    * metaInfo : diag::MetaInfo 
    * cancellationHandler

.. pub_if:: ExecuteReset
    :id: PUB_ARA_STM_EXECUTERESET
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST
    :tags: architecture_public_Interfaces
    

    Virtual method to be implemented by StateManagement. Has to be instatiated per DiagnosticAddress.
    Called by Diagnostics to execute the previously requested reset with the help of StateManagement
    Parameters: 

    * metaInfo : diag::MetaInfo

.. pub_if:: EnableRapidShutdown
    :id: PUB_ARA_STM_ENABLERAPIDSHUTDOWN
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST
    :tags: architecture_public_Interfaces

    !!! release will be done after #37971 !!!
    Virtual method to be implemented by StateManagement. Has to be instatiated per DiagnosticAddress.
    Called by Diagnostics to force StateManagement to en- /disable the rapid shutdown.
    Parameters: 

    * enable : boolean
    * metaInfo : diag::MetaInfo
    * cancellationHandler

