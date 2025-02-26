===================
UCM - UpdateRequest
===================

Interfaces to interact with UpdateAndConfigurationManagement.

.. pub_if:: StartUpdate
    :id: PUB_ARA_STM_REQUESTUPDATE
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST
    :tags: architecture_public_Interfaces
   

    To be called by UCM to inform StateManager that an update session shall be started. 
    Can be rejected by StateManager when the projectspecific condions are not met.

.. pub_if:: StopUpdate
    :id: PUB_ARA_STM_STOPUPDATE
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST
    :tags: architecture_public_Interfaces
    

    To be called by UCM to inform StateManager that an update session is over.
    From now on StateManger is again resposible for settin e.g. FunctionGroup states on its own.

.. pub_if:: PrepareUpdate
    :id: PUB_ARA_STM_PREPAREUPDATE
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST
    :tags: architecture_public_Interfaces
   
    To be called by UCM to request StateManager to switch list of FunctionGroup at least to Off state,
    thus UCM can replace entities on the filesystem

.. pub_if:: VerifyUpdate
    :id: PUB_ARA_STM_VERIFYUPDATE
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST
    :tags: architecture_public_Interfaces
   
    To be called by UCM to request StateManager to switch list of FunctionGroup  to verify state,
    thus the applications can do data mirgation for updated data

.. pub_if:: PrepareRollback
    :id: PUB_ARA_STM_PREPAREROLLBACK
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST
    :tags: architecture_public_Interfaces
   
    To be called by UCM to request StateManager to switch list of FunctionGroup at least to Off state,
    thus UCM can undo the changes on the filesystem

.. pub_if:: ResetMachine
    :id: PUB_ARA_STM_RESETMACHINE
    :status: accepted
    :realized_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST
    :tags: architecture_public_Interfaces
   
    To be called by UCM to request StateManager to Reset(restart) the whole machine, it has to be ensured, that all
    FunctionGroups are switched to "Off" state upfront, thus every data can be persisted

