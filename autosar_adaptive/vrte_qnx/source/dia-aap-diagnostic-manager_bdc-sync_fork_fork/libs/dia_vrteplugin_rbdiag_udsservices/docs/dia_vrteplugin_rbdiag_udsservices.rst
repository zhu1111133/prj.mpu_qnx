..
   @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrteplugin_rbdiag_udsservices
=================================

.. sw_comp:: dia_vrteplugin_rbdiag_udsservices
   :id: SC_dia_vrteplugin_rbdiag_udsservices
   :status: accepted

   The component dia_vrteplugin_rbdiag_udsservices connects the rb-dm daemon to the applications for the execution of UDS services and internal services.

   .. uml:: interfaces_dia_vrteplugin_rbdiag_udsservices.plantuml

Design Decisions
----------------

.. des_dec:: dia_vrteplugin_rbdiag_udsservices error handling
   :id: DD_dia_vrteplugin_rbdiag_udsservices_02
   :status: accepted
   :relates_to: SC_dia_vrteplugin_rbdiag_udsservices

   ``ara::core::ErrorCode`` embedded in ``ara::core::Result`` is used to return application errors where all the application errors will be mapped to respective internal error codes using ``VrteNrcInternalMapping``.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: ServiceHandler creation is decoupled via factory
   :id: DD_dia_vrteplugin_rbdiag_udsservices_03
   :status: accepted
   :relates_to: SC_dia_vrteplugin_rbdiag_udsservices

   Depending on configuration, ``ServiceCreator`` class creates a specific service using ``AraComUdsServiceFactory``.
   The factory decouples the parsing of the generic configuration structure (this is handled by the ``ServiceCreator``) from the parsing of the configuration specific service (this is handled by the ``create`` methods of the ``AbstractServiceFactory``) and from the instantiation of the middleware-specific ``IUdsServiceHandlerWrapper`` (this is handled by the ``create`` methods of the ``AraComUdsServiceFactory``).

   The goal of the decision is to separate the concerns of

   - Plugin lifecycle (handled by ``VrtePluginRbDiagUdsServices`` and ``IActivatable``)
   - Configuration parsing (handled by ``ServiceCreator`` and ``AbstractServiceFactory``)
   - Middleware instantiation (handled by ``AraComUdsServiceHandlerWrapper`` and ``AraComUdsServiceFactory``)
   - Service handler implementations (``ReadDataByIdentifier``, ``ReadByDataElement`` etc.)

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Diagnostic Service Authentication checks
   :id: DD_dia_vrteplugin_rbdiag_udsservices_04
   :status: accepted
   :relates_to: SC_dia_vrteplugin_rbdiag_udsservices

   The Authentication checks for a Diagnostic Service according to :need:`SWS_DM_01223` is done is follows

   - Checks on service ID level: This check is relevant for services which do not have a sub-function/DataIdentifier/RoutineIdentifier. This implies that the check is done only for services with SIDs 0x14 and 0x34-0x38.
   - Checks on service ID and sub-function level: This check is relevant for services with sub-function except RoutineControl.
   - Checks for services with one or multiple DIDs: This check is relevant for RDBI and WDBI service
   - Check on dynamically defined DIDs: This check is relevant for service DynamicallyDefineDataIdentifier Service
   - Checks on service 0x31 per sub-function: This check is relevant for RoutineControl service.
   - Checks on service 0x19 parameter MemorySelection: This is an additional check which is not specified in ISO-14229-1. This check is done for sub-functions of 0x19 which takes MemorySelection as parameter.
   - Checks on service 0x14 parameter MemorySelection: This is an additional check which is not specified in ISO-14229-1. This check is done if MemorySelection parameter is present in the 0x14 request.

   Effectively only one Authentication check from the above list is carried out for a Diagnostic Service request. The only exception is 0x19 and 0x14 where checks on sub-function and MemorySelection is carried out separately.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Diagnostic Conversation status
   :id: DD_dia_vrteplugin_rbdiag_udsservices_05
   :status: accepted
   :relates_to: SC_dia_vrteplugin_rbdiag_udsservices

   The component :need:`SC_dia_vrteplugin_rbdiag_udsservices` implements an ara::com service interface to publish Diagnostic Conversation status (activity status, current Diagnostic Session, active Security Level) to ara::diag library.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

Detailed Design dia_vrteplugin_rbdiag_udsservices
-------------------------------------------------

.. toctree::
   :maxdepth: 2

   UDSService
   EcuReset
   ReadByDataElement
   ServiceValidation
   GenericService
   Authentication
   ConversationAdapter
   ReadVinByDid
