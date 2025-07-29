..
   @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


rb_diag_udsservices
===================

.. sw_comp:: rb_diag_udsservices
   :id: SC_rb_diag_udsservices
   :status: accepted

   Description
   """""""""""

   This component provides the :cpp:any:`ara::diag` interfaces for UDS services to the application and handles the communication to the rb-dm for these.
   In addition to the standard AUTOSAR interfaces the following VRTE-specific extensions are provided: :cpp:class:`bosch::vrte::dia::GenericDataElement`.

   .. uml:: interfaces_rb_diag_udsservices.plantuml

   Provided Interfaces
   """""""""""""""""""

   - :linkdoxygen:`ara::diag::Authentication <classara_1_1diag_1_1Authentication.html>`
   - :linkdoxygen:`ara::diag::ClientAuthentication <classara_1_1diag_1_1ClientAuthentication.html>`
   - :linkdoxygen:`ara::diag::ClientAuthenticationHandle <classara_1_1diag_1_1ClientAuthenticationHandle.html>`
   - :linkdoxygen:`ara::diag::ExternalAuthentication <classara_1_1diag_1_1ExternalAuthentication.html>`
   - :linkdoxygen:`ara::diag::Conversation <classara_1_1diag_1_1Conversation.html>`
   - :linkdoxygen:`ara::diag::MetaInfo <classara_1_1diag_1_1MetaInfo.html>`
   - :linkdoxygen:`ara::diag::EcuResetRequest <classara_1_1diag_1_1EcuResetRequest.html>`
   - :linkdoxygen:`ara::diag::SecurityAccess <classara_1_1diag_1_1SecurityAccess.html>`
   - :linkdoxygen:`ara::diag::ServiceValidation <classara_1_1diag_1_1ServiceValidation.html>`
   - :linkdoxygen:`ara::diag::GenericUDSService <classara_1_1diag_1_1GenericUDSService.html>`
   - :linkdoxygen:`ara::diag::CancellationHandler <classara_1_1diag_1_1CancellationHandler.html>`
   - :linkdoxygen:`ara::diag::GenericRoutine <classara_1_1diag_1_1GenericRoutine.html>`
   - :linkdoxygen:`ara::diag::GenericDataIdentifier <classara_1_1diag_1_1GenericDataIdentifier.html>`
   - :linkdoxygen:`bosch::vrte::dia::GenericDataElement <classbosch_1_1vrte_1_1dia_1_1GenericDataElement.html>`
   - :linkdoxygen:`ara::diag::DiagErrorDomain <classara_1_1diag_1_1DiagErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagOfferErrorDomain <classara_1_1diag_1_1DiagOfferErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagUdsNrcErrorDomain <classara_1_1diag_1_1DiagUdsNrcErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagnosticServiceDynamicAccessList <classara_1_1diag_1_1DiagnosticServiceDynamicAccessList.html>`
   - :linkdoxygen:`ara::diag::DynamicAccessListDiagServiceBuilder <classara_1_1diag_1_1DynamicAccessListDiagServiceBuilder.html>`

   In addition to the above interfaces this software component provides typed DataElement, DataIdentifier and Routine interfaces that can be used to
   read data within the application or to execute a routine in the server.

   Required Interfaces
   """""""""""""""""""

   - EXT: ara::core::String
   - EXT: ara::core::StringView
   - EXT: ara::core::Result
   - EXT: ara::core::Future
   - EXT: ara::core::Promise
   - EXT: ara::core::Span
   - EXT: ara::core::Vector
   - EXT: ara::core::Optional
   - EXT: ara::core::InstanceSpecifier
   - EXT: ara::com::InstanceIdentifier
   - EXT: bosch::vrte::exm::ExecutionClientExt
   - ara::diag::internal::DiagnosticConversation (generated code used for IPC via ara::com)
   - bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::Authentication (generated code used for IPC via ara::com)
   - bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ServiceHandler (generated code used for IPC via ara::com)
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_common::Logger <classbosch_1_1vrte_1_1dia_1_1rb__diag__common_1_1Logger.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_common::FlatCfgFactory <classbosch_1_1vrte_1_1dia_1_1rb__diag__common_1_1FlatCfgFactory.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory <classbosch_1_1vrte_1_1dia_1_1rb__diag__common_1_1ara__com_1_1CAraComProxyFactory.html>`

   Detailed Design
   """""""""""""""

   - :linkdoxygen:`ara::diag::Authentication <classara_1_1diag_1_1Authentication.html>`
   - :linkdoxygen:`ara::diag::ClientAuthentication <classara_1_1diag_1_1ClientAuthentication.html>`
   - :linkdoxygen:`ara::diag::ClientAuthenticationHandle <classara_1_1diag_1_1ClientAuthentication_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::ExternalAuthentication <classara_1_1diag_1_1ExternalAuthentication.html>`
   - :linkdoxygen:`ara::diag::Conversation <classara_1_1diag_1_1Conversation.html>`
   - :linkdoxygen:`ara::diag::MetaInfo <classara_1_1diag_1_1MetaInfo.html>`
   - :linkdoxygen:`ara::diag::EcuResetRequest <classara_1_1diag_1_1EcuResetRequest.html>`
   - :linkdoxygen:`ara::diag::SecurityAccess <classara_1_1diag_1_1SecurityAccess.html>`
   - :linkdoxygen:`ara::diag::ServiceValidation <classara_1_1diag_1_1ServiceValidation.html>`
   - :linkdoxygen:`ara::diag::GenericUDSService <classara_1_1diag_1_1GenericUDSService.html>`
   - :linkdoxygen:`ara::diag::CancellationHandler <classara_1_1diag_1_1CancellationHandler.html>`
   - :linkdoxygen:`ara::diag::GenericRoutine <classara_1_1diag_1_1GenericRoutine.html>`
   - :linkdoxygen:`ara::diag::GenericDataIdentifier <classara_1_1diag_1_1GenericDataIdentifier.html>`
   - :linkdoxygen:`ara::diag::DiagErrorDomain <classara_1_1diag_1_1DiagErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagOfferErrorDomain <classara_1_1diag_1_1DiagOfferErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagUdsNrcErrorDomain <classara_1_1diag_1_1DiagUdsNrcErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagnosticServiceDynamicAccessList <classara_1_1diag_1_1DiagnosticServiceDynamicAccessList.html>`
   - :linkdoxygen:`ara::diag::DynamicAccessListDiagServiceBuilder <classara_1_1diag_1_1DynamicAccessListDiagServiceBuilder.html>`
   - :linkdoxygen:`bosch::vrte::dia::GenericDataElement <classbosch_1_1vrte_1_1dia_1_1GenericDataElement.html>`
   - :linkdoxygen:`ara::diag::Authentication::Impl <classara_1_1diag_1_1Authentication_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::ClientAuthentication::Impl <classara_1_1diag_1_1ClientAuthentication.html>`
   - :linkdoxygen:`ara::diag::ClientAuthenticationHandle::Impl <classara_1_1diag_1_1ClientAuthenticationHandle_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::ClientAuthenticationHandleImplAuthenticate <classara_1_1diag_1_1ClientAuthenticationHandleImplAuthenticate.html>`
   - :linkdoxygen:`ara::diag::ClientAuthenticationHandleImplOverrideDefaultRoles <classara_1_1diag_1_1ClientAuthenticationHandleImplOverrideDefaultRoles.html>`
   - :linkdoxygen:`ara::diag::ExternalAuthentication::Impl <classara_1_1diag_1_1ExternalAuthentication_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::DiagnosticServiceDynamicAccessList::Impl <classara_1_1diag_1_1DiagnosticServiceDynamicAccessList_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::DynamicAccessListDiagServiceBuilder::Impl <classara_1_1diag_1_1DynamicAccessListDiagServiceBuilder_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::Conversation::Impl <classara_1_1diag_1_1Conversation_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::EcuResetRequest::Impl <classara_1_1diag_1_1EcuResetRequest_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::SecurityAccess::Impl <classara_1_1diag_1_1SecurityAccess_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::ServiceValidation::Impl <classara_1_1diag_1_1ServiceValidation_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::GenericUDSService::Impl <classara_1_1diag_1_1GenericUDSService_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::GenericRoutine::Impl <classara_1_1diag_1_1GenericRoutine_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::GenericDataIdentifier::Impl <classara_1_1diag_1_1GenericDataIdentifier_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::internal::CancelNotifier <classara_1_1diag_1_1internal_1_1CancelNotifier.html>`
   - :linkdoxygen:`ara::diag::internal::AraUdsServiceHandler <classara_1_1diag_1_1internal_1_1AraUdsServiceHandler.html>`
   - :linkdoxygen:`bosch::vrte::dia::GenericDataElement::Impl <classbosch_1_1vrte_1_1dia_1_1GenericDataElement_1_1Impl.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler <classbosch_1_1vrte_1_1dia_1_1rb__diag__udsservices_1_1IUdsServiceHandler.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton <classbosch_1_1vrte_1_1dia_1_1rb__diag__udsservices_1_1IUdsServiceSkeleton.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_udsservices::ServiceResponse <classbosch_1_1vrte_1_1dia_1_1rb__diag__udsservices_1_1ServiceResponse.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory <classbosch_1_1vrte_1_1dia_1_1rb__diag__udsservices_1_1AbstractUdsServiceSkeletonFactory.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComConversationManager <classbosch_1_1vrte_1_1dia_1_1rb__diag__udsservices_1_1ara__com_1_1AraComConversationManager.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeleton <classbosch_1_1vrte_1_1dia_1_1rb__diag__udsservices_1_1ara__com_1_1AraComUdsServiceSkeleton.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeletonFactory <classbosch_1_1vrte_1_1dia_1_1rb__diag__udsservices_1_1ara__com_1_1AraComUdsServiceSkeletonFactory.html>`

   Dynamic Behavior
   """"""""""""""""

   See :ref:`Detailed design section <sect:rb_diag_udsservices_detailed_design>` for a high level overview.

Design Decisions
----------------

.. des_dec:: UDS service handling and ara::com services are decoupled
   :id: DD_rb_diag_udsservices_01
   :status: accepted
   :relates_to: SC_rb_diag_udsservices

   The rb_diag_udsservices component provides a means to decouple the UDS service handling from the ara::com service handling.
   The ``AraUdsServiceHandler`` class implements the functionalities of the interface class ``IUdsServiceHandler`` via which the incoming UDS service requests will be propagated to the service application.
   The ``AraComUdsServiceSkeleton`` class implements the functionalities of the interface class ``IUdsServiceSkeleton``. This class acts as an ara::com service interface via which the services can be offered.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. _sect:rb_diag_udsservices_detailed_design:

Detailed Design
---------------

.. toctree::
   :maxdepth: 2

   UdsServiceProcessing
   Authentication
   Conversation
   EcuReset
   GenericDataElement
   GenericService
   ServiceValidation
