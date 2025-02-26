#####################
Recovery Notification
#####################

.. sw_comp:: Recovery Notification
   :id: SC_ARA_PHM_RECOVERY-NOTIFICATION
   :status: accepted
   :includes:

   "Platform Health Management Recovery notification Library" provides AR standard PHM interfaces which can be used
   for registering the recovery service handlers from State Management

   .. uml:: recovery-notification.puml

   **Provided Interface**:

   - :cpp:class:`ara::phm::RecoveryAction`

   **Detailed Design**:

   - :cpp:class:`ara::phm::RecoveryAction`
   - :cpp:class:`ara::phm::RecoveryActionImpl`
   - :c:func: `VersionInfo_LibrbPhmRecoveryNotification()`

***************************
Design Decisions
***************************

.. des_dec:: ara_com_Method_AsCommunicationChannelForRecoveryNotification
   :id: DD_RECOVERYNOTIFICATION_ARA-COM-METHOD-FOR-RECOVERY-HANDLER
   :status: accepted
   :relates_to: SC_ARA_PHM_RECOVERY-NOTIFICATION, PUB_ARA_PHM_RECOVERYACTION

   Based on the Autosar requirements, PHM should notify State Management in case of supervision failures.
   Due to the fact that notifications are to be sent and their responses should also be
   verified, it is found that ara::com methods (Remote procedure calls - request response type) are appropriate for
   such communication needs.

.. des_dec:: Wrapper_For_RecoveryHandler
   :id: DD_RECOVERYNOTIFICATION_WRAPPER-FOR-RECOVERY-HANDLER
   :status: accepted
   :relates_to: SC_ARA_PHM_RECOVERY-NOTIFICATION, PUB_ARA_PHM_RECOVERYACTION

   The Autosar R20-11 API specification states that the RecoveryHandler interface is a pure virtual function with
   void return type. However since, the other part of the requirement states that PHM should verify the response
   of the RecoveryHandler, it is required that the RecoveryHandler call returns a status, which is not supported
   by the Autosar API. Therefore, an internal wrapper function is required which forwards the calls to the Autosar
   RecoveryHandler interface and returns a status based on the execution status of the RecoveryHandler interface.

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_ARA_PHM_RECOVERY-NOTIFICATION" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_ARA_PHM_RECOVERY-NOTIFICATION" in tests
   :style: table
   :columns: id;status
