..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

DIA Public Interfaces
=====================

Interfaces provided by the dia-diagnostic-manager.

.. needflow:: Exported Interfaces
   :filter: is_need and (type == "sw_bin" or type == "pub_if")
   :link_types: includes
   :config: lefttoright
   :show_link_names:
   :align: center
   :scale: 30

Public Interfaces
-----------------

.. pub_if:: ara::diag::Monitor
   :id: PUB_ara_diag_Monitor
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_eventmanagement

   API
   """

   The :cpp:class:`ara::diag::Monitor` AUTOSAR API is used by the application to report the status of its diagnostic monitors to the diagnostic manager.

.. pub_if:: ara::diag::Event
   :id: PUB_ara_diag_Event
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_eventmanagement

   API
   """

   The :cpp:class:`ara::diag::Event` AUTOSAR API is used by the application to get the status of diagnostic events.

.. pub_if:: ara::diag::Condition
   :id: PUB_ara_diag_Condition
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_eventmanagement

   API
   """

   The :cpp:class:`ara::diag::Condition` AUTOSAR API provides functionality for handling of conditions.

.. pub_if:: ara::diag::OperationCycle
   :id: PUB_ara_diag_OperationCycle
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_eventmanagement

   API
   """

   The :cpp:class:`ara::diag::OperationCycle` AUTOSAR API provides functionality for handling of operation cycles.

.. pub_if:: ara::diag::DTCInformation
   :id: PUB_ara_diag_DTCInformation
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_eventmanagement

   API
   """

   The :cpp:class:`ara::diag::DTCInformation` AUTOSAR API is used by the application to handle DTC informations.

.. pub_if:: Typed DataElement
   :id: PUB_ara_diag_TypedDataElement
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   Used by the ReadDataByIdentifier service to read a DataIdentifier on DataElement level and for the collection of extended data values.
   The actual class definition is generated from the DiagnosticDataElementInterface definition of the application design.
   The typed DataElement is a typed version of :cpp:class:`bosch::vrte::dia::GenericDataElement`.

   Integration
   """""""""""

   See section :ref:`sect:generation_of_typed_interfaces` for a detailed overview.

.. pub_if:: bosch::vrte::dia::GenericDataElement
   :id: PUB_bosch_vrte_dia_GenericDataElement
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`bosch::vrte::dia::GenericDataElement` interface allows a generic implementation of an data element handler independent from generated code.
   It is used by the ReadDataByIdentifier service to read a DataIdentifier on DataElement level and for the collection of extended data values.

.. pub_if:: ara::diag::Conversation
   :id: PUB_ara_diag_Conversation
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::Conversation` AUTOSAR API is used by the application to handle Diagnostic Conversations.

.. pub_if:: ara::diag::EcuResetRequest
   :id: PUB_ara_diag_EcuResetRequest
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::EcuResetRequest` service requests the server to effectively perform a server reset based on the content of the resetType
   parameter value embedded in the ECUReset request message.

.. pub_if:: ara::diag::GenericUDSService
   :id: PUB_ara_diag_GenericUDSService
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::GenericUDSService` interface is used to handle UDS requests.

.. pub_if:: ara::diag::GenericDataIdentifier
   :id: PUB_ara_diag_GenericDataIdentifier
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::GenericDataIdentifier` interface is used to handle ReadDataByIdentifier / WriteDataByIdentifier requests
   and for the collection of snapshot data values.

.. pub_if:: ara::diag::GenericRoutine
   :id: PUB_ara_diag_GenericRoutine
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::GenericRoutine` interface is used to handle RoutineControl requests.

.. pub_if:: ara::diag::CancellationHandler
   :id: PUB_ara_diag_CancellationHandler
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::CancellationHandler` interface is used to cancel external service processing.

.. pub_if:: ara::diag::ServiceValidation
   :id: PUB_ara_diag_ServiceValidation
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::ServiceValidation` interface provides functionality for handling ServiceValidation
   requests.

.. pub_if:: ara::diag::SecurityAccess
   :id: PUB_ara_diag_SecurityAccess
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::SecurityAccess` interface provides functionality for handling SecurityAccess requests.

.. pub_if:: ara::diag::Authentication
   :id: PUB_ara_diag_Authentication
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::Authentication` interface provides functionality for handling Service Authentication.

.. pub_if:: ara::diag::ExternalAuthentication
   :id: PUB_ara_diag_ExternalAuthentication
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::ExternalAuthentication` is used by the application to receive an instance of the ClientAuthentication Class relevant to the specific client.

.. pub_if:: ara::diag::ClientAuthentication
   :id: PUB_ara_diag_ClientAuthentication
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::ClientAuthentication` interface provides functionality for the application to inform the Diagnostic Server instance about the authentication states and the user roles that are currently authenticated.

.. pub_if:: ara::diag::DynamicAccessListDiagServiceBuilder
   :id: PUB_ara_diag_DynamicAccessListDiagServiceBuilder
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::DynamicAccessListDiagServiceBuilder` provides functionality which is used by the application to build a DynamicAccessList.

.. pub_if:: ara::diag::ClientAuthenticationHandle
   :id: PUB_ara_diag_ClientAuthenticationHandle
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::ClientAuthenticationHandle` provides functionality to perform authentication relevant operations (Set dynamic access list, etc.) on client.

.. pub_if:: ara::diag::DiagnosticServiceDynamicAccessList
   :id: PUB_ara_diag_DiagnosticServiceDynamicAccessList
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::DiagnosticServiceDynamicAccessList` provides functionality which is used by the application to create and build a DynamicAccessList.


.. pub_if:: Typed DataIdentifier
   :id: PUB_ara_diag_TypedDataIdentifier
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The actual class definition is generated from the DiagnosticDataIdentifierInterface definition of the application design.
   The typed DataIdentifier is a typed version of :cpp:class:`ara::diag::GenericDataIdentifier`.

   Integration
   """""""""""

   See section :ref:`sect:generation_of_typed_interfaces` for a detailed overview.

.. pub_if:: Typed Routine
   :id: PUB_ara_diag_TypedRoutine
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The actual class definition is generated from the Routine definition of the application design.
   The typed Routine is a typed version of :cpp:class:`ara::diag::GenericRoutine`.

   Integration
   """""""""""

   See section :ref:`sect:generation_of_typed_interfaces` for a detailed overview.

.. pub_if:: ara::diag::DiagErrorDomain
   :id: PUB_ara_diag_DiagErrorDomain
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices, SC_rb_diag_eventmanagement

   API
   """

   The :cpp:class:`ara::diag::DiagErrorDomain` used error domain for diagnostic errors.

.. pub_if:: ara::diag::DiagOfferErrorDomain
   :id: PUB_ara_diag_DiagOfferErrorDomain
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices, SC_rb_diag_eventmanagement

   API
   """

   The :cpp:class:`ara::diag::DiagOfferErrorDomain` used error domain for diagnostic offer errors.

.. pub_if:: ara::diag::DiagReportingErrorDomain
   :id: PUB_ara_diag_DiagReportingErrorDomain
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_eventmanagement

   API
   """

   The :cpp:class:`ara::diag::DiagReportingErrorDomain` used error domain for diagnostic reporting errors.

.. pub_if:: ara::diag::DiagUdsNrcErrorDomain
   :id: PUB_ara_diag_DiagUdsNrcErrorDomain
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::DiagUdsNrcErrorDomain` used error domain for errors originating from several diagnostic classes.

.. pub_if:: ara::diag::MetaInfo
   :id: PUB_ara_diag_MetaInfo
   :status: accepted
   :safety_level: QM
   :realized_by: SC_rb_diag_udsservices

   API
   """

   The :cpp:class:`ara::diag::MetaInfo` specifies a mechanism to provide meta informations, i.e. from transport protocol layer, to an interested application.

ara::diag API Documentation
---------------------------

Have a look at the :ref:`sect:diag_api_list`
