..
   @copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
   @copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Buffer size for response messages
   :id: DD_dia_coreplugin_engine_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_engine

   We assume a minimum value of 4 kByte (e.g. seed for :term:`SECA` must fit into buffer)
   for response message buffer. 4 kByte is chosen, because it is supported by :term:`ISO`-TP and
   the size check can be omitted for services which provide short responses. If we would
   provide NRC 0x14 even for small responses, the whole diagnostics service would not
   be sensible anymore. Currently, services which use
   :code:`vSendPositiveResponseBeforeProcessing` are not handled and checked since these
   shall fit in minimum expected buffer. Additionally, the response message size check
   is performed inside of :code:`vSendPositiveResponse`. Thus, this method can send a negative
   result in case the buffer is too small.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Stop S3 timer in case tester is disconnected
   :id: DD_dia_coreplugin_engine_02
   :status: accepted
   :relates_to: SC_dia_coreplugin_engine

   The ISO 14229 specification (UDS) does not really define how a UDS server shall react (with
   respect to S3 timer handling) in case the external tester is disconnected.

   Depending on the used TP layer a disconnection of the external tester might be detected (e.g.
   for DoIP the TCP socket is closed by the client) within the ECU. If the disconnection can be
   detected (for example within the DoIP TP layer) a notification will be sent to the conversation
   management. The associated diagnostic conversation instance is informed. It will stop the S3 timer (if
   running) and will perform a transition from internal state 'TesterPresent' to 'Idle'. Purpose of the
   S3 timer is to keep a non-default session alive as long as a tester is connected. In case the S3 timer
   is elapsed it is assumed that the tester is disconnected and the UDS engine will initiate a session
   change from non-default to default session (if required). In case the disconnection is detected
   within the TP layer and can be notified to the conversation management there is no need to run
   the S3 timer anymore as we already know that the communication was stopped by the tester.

   In case a different TP layer than DoIP is used which is not able to detect a disconnection
   of the tester no notification to the conversation management will be sent and a running S3 timer
   will not be stopped. When the S3 timer elapses the trigger to change the session to default
   session (if required) is generated inside the diagnostic conversation instance.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
