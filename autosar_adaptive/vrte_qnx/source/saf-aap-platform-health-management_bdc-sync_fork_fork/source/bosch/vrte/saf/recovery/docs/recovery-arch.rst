..
   #=================================================================================
   # C O P Y R I G H T
   #---------------------------------------------------------------------------------
   # copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   #
   # The reproduction, distribution and utilization of this file as
   # well as the communication of its contents to others without express
   # authorization is prohibited. Offenders will be held liable for the
   # payment of damages. All rights reserved in the event of the grant
   # of a patent, utility model or design.
   #=================================================================================

###########
Recovery
###########

.. sw_comp:: Recovery
   :id: SC_BOSCH_VRTE_SAF_RECOVERY
   :status: accepted

   The software component 'recovery' provides the infrastructure to trigger the following recovery actions
   which can be requested by other software components:

      - Notification to State Management
      - Set Watchdog timeout trigger condition

   .. uml:: recovery.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::recovery::Notification`
   - :cpp:class:`bosch::vrte::saf::recovery::RecoveryProxyWrapper`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::recovery::Notification`
   - :cpp:class:`bosch::vrte::saf::recovery::RecoveryProxyWrapper`

   .. _recovery-states:

   Recovery States
   """""""""""""""
   The behavior of an instance of the `Notification` class follows the following state machine:

   .. uml:: recovery-states.puml

   .. _recovery-seq-asyn:

   Asynchronous Communication
   """"""""""""""""""""""""""
   The asynchronous communication in `RecoveryHandlerAsync` is depicted in the following sequence:

   .. uml:: recovery-seq-asyn.puml

   .. _recovery-notification-send:

   Send Supervision Error Information
   """"""""""""""""""""""""""""""""""
   .. uml:: recovery-notification-send.puml

   .. _recovery-notification-cyclic:

   Trigger cyclic update of recovery notification
   """"""""""""""""""""""""""""""""""""""""""""""
   .. uml:: recovery-notification-cyclic.puml

***************************
Design Decisions
***************************

.. des_dec:: NotificationAsGenericClass
   :id: DD_RECOVERY_NOTIFICATION-AS-GENERIC-CLASS
   :status: obsolete
   :relates_to: SC_BOSCH_VRTE_SAF_RECOVERY
   :reject_reason:
      Since notification to State Management due to external health channel failures are not supported, Notification
      class need not be templatized anymore and should be made a regular class

   The class 'Notification' is designed to be a generic (template) class, as it's functionalities to execute
   are similar for notification in case of failures in Global supervision status.
   The template arguments of the Notification class determine whether the recovery notifications to State Management
   are for failures in global supervision status.

.. des_dec:: Cyclic_NotificationToStateManagement
   :id: DD_RECOVERY_CYCLIC-NOTIFICATION-TO-STATE-MANAGEMENT
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_RECOVERY

   The actual notifications to State Management shall be issued in every cycle of PHM daemon execution, although the
   conditions for sending the notifications will be set as soon as failures in Global supervision status are reported to
   the Notification class.

.. des_dec:: Cyclic_VerificationOfRecoveryHandlerResponse
   :id: DD_RECOVERY_CYCLIC-VERIFICATION-OF-RECOVERY-HANDLER-RESPONSE
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_RECOVERY

   The verification of response received from the Recovery handler execution is of non-blocking call type.
   If the recovery handler has not yet completed its execution, the Notification software component will not
   wait for the handler to complete its execution, instead the Notification software component will
   verify the response in next cycle of PHM daemon execution.

   Therefore, the verification of the response of the recovery handler calls (including the verification
   of the result and timeout) always will happen in every cycle of PHM daemon execution.

.. des_dec:: SetWatchdogTimeoutTriggerCondition
   :id: DD_RECOVERY_SET-WATCHDOG-TIMEOUT-TRIGGER-CONDITION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_RECOVERY

   In addition to sending notifications to State Management, the class 'Notification' also provides the framework
   to directly set the condition which will eventually lead to triggering of recovery via watchdog.

.. des_dec:: TimeoutInCaseProxyNotAvailable
   :id: DD_RECOVERY_SET-TIMEOUT-IF-PROXY-NOT-AVAILABLE
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_RECOVERY

   In case the proxy for the corresponding RecoveryAction service instance is not available when the RecoveryHandler 
   shall be invoked, the Notification is moved directly to the timeout state.


***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_RECOVERY" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_RECOVERY" in tests
   :style: table
   :columns: id;status
