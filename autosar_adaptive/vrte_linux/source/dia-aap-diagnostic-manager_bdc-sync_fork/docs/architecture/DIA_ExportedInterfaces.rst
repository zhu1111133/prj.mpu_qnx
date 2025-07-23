..
    Copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
    ============== -- H1
    -------------- -- H2
    ~~~~~~~~~~~~~~ -- H3
    ^^^^^^^^^^^^^^ -- H4

DIA Exported Interfaces
=======================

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
    :realized_by: SC_rb_diag_eventmanagement

    The :cpp:class:`ara::diag::Monitor` AUTOSAR API that is used by the application to report the status of its diagnostic monitors to the diagnostic manager.

.. pub_if:: ara::diag::Event
    :id: PUB_ara_diag_Event
    :status: accepted
    :realized_by: SC_rb_diag_eventmanagement

    The :cpp:class:`ara::diag::Event` AUTOSAR API that is used by the application to get the status of diagnostic events.

.. pub_if:: ara::diag::Condition
    :id: PUB_ara_diag_Condition
    :status: accepted
    :realized_by: SC_rb_diag_eventmanagement

    The :cpp:class:`ara::diag::Condition` AUTOSAR API provides functionality for handling of conditions.

.. pub_if:: ara::diag::OperationCycle
    :id: PUB_ara_diag_OperationCycle
    :status: accepted
    :realized_by: SC_rb_diag_eventmanagement

    The :cpp:class:`ara::diag::OperationCycle` AUTOSAR API provides functionality for handling of operation cycles.

.. pub_if:: ara::diag::DTCInformation
    :id: PUB_ara_diag_DTCInformation
    :status: accepted
    :realized_by: SC_rb_diag_eventmanagement

    The :cpp:class:`ara::diag::DTCInformation` AUTOSAR API that is used by the application to handle DTC informations.

.. pub_if:: Typed DataElement
    :id: PUB_ara_diag_TypedDataElement
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    Used by the ReadDataByIdentifier service to read a DataIdentifier on DataElement level.
    The actual class definition is generated from the DiagnosticDataElementInterface definition of the application design.
    The typed DataElement is a typed version of :cpp:class:`bosch::vrte::dia::GenericDataElement`.

.. pub_if:: bosch::vrte::dia::GenericDataElement
    :id: PUB_bosch_vrte_dia_GenericDataElement
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`bosch::vrte::dia::GenericDataElement` interface allows a generic implementation of an data element handler independent from generated code.
    It is used by the ReadDataByIdentifier service to read a DataIdentifier on DataElement level.

.. pub_if:: ara::diag::Conversation
    :id: PUB_ara_diag_Conversation
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::Conversation` AUTOSAR API that is used by the application to handle Diagnostic Conversations.

.. pub_if:: ara::diag::EcuResetRequest
    :id: PUB_ara_diag_EcuResetRequest
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::EcuResetRequest` service requests the server to effectively perform a server reset based on the content of the resetType
    parameter value embedded in the ECUReset request message.

.. pub_if:: ara::diag::GenericUDSService
    :id: PUB_ara_diag_GenericUDSService
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::GenericUDSService` interface is used to handle UDS requests.

.. pub_if:: ara::diag::GenericDataIdentifier
    :id: PUB_ara_diag_GenericDataIdentifier
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::GenericDataIdentifier` interface is used to handle ReadDataByIdentifier
    and WriteDataByIdentifier requests.

.. pub_if:: ara::diag::GenericRoutine
    :id: PUB_ara_diag_GenericRoutine
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::GenericRoutine` interface is used to handle RoutineControl requests.

.. pub_if:: ara::diag::CancellationHandler
    :id: PUB_ara_diag_CancellationHandler
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::CancellationHandler` interface is used to cancel external service processing.

.. pub_if:: ara::diag::ServiceValidation
    :id: PUB_ara_diag_ServiceValidation
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::ServiceValidation` interface provides functionality for handling ServiceValidation
    requests.

.. pub_if:: ara::diag::SecurityAccess
    :id: PUB_ara_diag_SecurityAccess
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::SecurityAccess` interface provides functionality for handling SecurityAccess requests.

.. pub_if:: Typed DataIdentifier
    :id: PUB_ara_diag_TypedDataIdentifier
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The actual class definition is generated from the DiagnosticDataIdentifierInterface definition of the application design.
    The typed DataIdentifier is a typed version of :cpp:class:`bosch::vrte::dia::GenericDataIdentifier`.

.. pub_if:: Typed Routine
    :id: PUB_ara_diag_TypedRoutine
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The actual class definition is generated from the Routine definition of the application design.
    The typed Routine is a typed version of :cpp:class:`dia::routines::Routine`.

.. pub_if:: ara::diag::DiagErrorDomain
    :id: PUB_ara_diag_DiagErrorDomain
    :status: accepted
    :realized_by: SC_rb_diag_udsservices, SC_rb_diag_eventmanagement

    The :cpp:class:`ara::diag::DiagErrorDomain` used error domain for diagnostic errors.

.. pub_if:: ara::diag::DiagOfferErrorDomain
    :id: PUB_ara_diag_DiagOfferErrorDomain
    :status: accepted
    :realized_by: SC_rb_diag_udsservices, SC_rb_diag_eventmanagement

    The :cpp:class:`ara::diag::DiagOfferErrorDomain` used error domain for diagnostic offer errors.

.. pub_if:: ara::diag::DiagReportingErrorDomain
    :id: PUB_ara_diag_DiagReportingErrorDomain
    :status: accepted
    :realized_by: SC_rb_diag_eventmanagement

    The :cpp:class:`ara::diag::DiagReportingErrorDomain` used error domain for diagnostic reporting errors.

.. pub_if:: ara::diag::DiagUdsNrcErrorDomain
    :id: PUB_ara_diag_DiagUdsNrcErrorDomain
    :status: accepted
    :realized_by: SC_rb_diag_udsservices

    The :cpp:class:`ara::diag::DiagUdsNrcErrorDomain` used error domain for errors originating from several diagnostic classes.

ara::diag API Documentation
---------------------------

Have a look at the :ref:`sect:diag_api_list`
