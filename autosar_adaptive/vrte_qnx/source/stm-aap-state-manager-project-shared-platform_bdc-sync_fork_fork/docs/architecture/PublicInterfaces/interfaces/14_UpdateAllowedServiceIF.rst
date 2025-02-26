######################################
InterfacePlugin UpdateAllowedService
######################################

.. sw_comp:: Interface_UpdateAllowedService
    :id: SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE
    :status: accepted
   
    This component instantiates an ara::com UpdateAllowedService interface towards Applications. 
    UpdateAllowed field shall be set by the SMControllApplication (external application) to signal if an update is allowed or not.
    Main usecase is to determine on demand if a requested update session may be granted or not.

    For detailed information about the interaction with the :need:`SC_STM_SMM` see here: :ref:`link<state_machine_update_session>`

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::eh::CUpdateAllowedSkeletonImpl`


.. des_dec:: Interface_UpdateAllowedService Interactions
    :id: DD_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE

    This is how :need:`SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE`, :need:`SC_STM_EH` and :need:`SC_STM_SMM` interact.

    .. uml:: ../../Concepts/StateMachine/diagrams/component/updateallowedserviceif.puml

.. des_dec:: Default_UpdateAllowed Field from UpdateAllowedService
    :id: DD_PLUGIN_INTERFACE_UPDATE_ALLOWED_DEFAULT_VALUE
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE

    To allow an update session is no longer a decision of the *StateManagement*, but of the *SMControllApplication* (adaptive application).
    But until the *SMControllApplication* is not subscribed to the STM via the *UpdateAllowedService*, due to safety reasons, the
    default value for the *UpdateAllowed* Field (:need:`SWS_SM_91025`) should be *kUpdateNotAllowed* (:need:`SWS_SM_91026`).

    For more details please see here: :ref:`link<state_machine_update_session>`.


