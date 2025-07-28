..
    Copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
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

.. des_dec:: dia_vrteplugin_rbdiag_udsservices provides general UDS service interface
   :id: DD_dia_vrteplugin_rbdiag_udsservices_01
   :status: accepted
   :relates_to: SC_dia_vrteplugin_rbdiag_udsservices

   The component :need:`SC_dia_vrteplugin_rbdiag_udsservices` handles the forwarding of UDS services that need to be handled by the application software to the responsible application process.
   This component encapsulates IPC mechanism for middleware and uses ``ara::com ServiceHandlerProxy`` to forward the service request to the service application.

   ``ServiceHandlerProxy`` class acting as service proxy and is used for language binding. This acts as local facade for ``AraComUdsServiceHandlerWrapper`` to propogate the service request to remote implementation i.e. ``AraUdsServiceHandler`` which acts as service skeleton to connect to service application using subclass.

.. des_dec:: dia_vrteplugin_rbdiag_udsservices error handling
   :id: DD_dia_vrteplugin_rbdiag_udsservices_02
   :status: accepted
   :relates_to: SC_dia_vrteplugin_rbdiag_udsservices

   ``ara::core::ErrorCode`` embedded in ``ara::core::Result`` is used to return application errors where all the application errors will be mapped to respective internal error codes using ``VrteNrcInternalMapping``.

.. des_dec:: ServiceHandler creation is decoupled via factory
   :id: DD_dia_vrteplugin_rbdiag_udsservices_03
   :status: accepted
   :relates_to: SC_dia_vrteplugin_rbdiag_udsservices

   Depending on configuration, ``ServiceCreator`` class creates a specific service using ``AraComUdsServiceFactory``.
   The factory decouples the parsing of the generic configuration structure (this is handled by the ``ServiceCreator``) from the parsing of the configuration specific service (this is handled by the ``create`` methods of the ``AbstractUdsServiceFactory``) and from the instantiation of the middleware-specific ``IUdsServiceHandlerWrapper`` (this is handled by the ``create`` methods of the ``AraComUdsServiceFactory``).

   The goal of the decision is to separate the concerns of

   - Plugin lifecycle (handled by ``VrtePluginRbDiagUdsServices`` and ``IActivatable``)
   - Configuration parsing (handled by ``ServiceCreator`` and ``AbstractUdsServiceFactory``)
   - Middleware instantiation (handled by ``AraComUdsServiceHandlerWrapper`` and ``AraComUdsServiceFactory``)
   - Service handler implementations (``ReadDataByIdentifier``, ``ReadByDataElement`` etc.)


Detailed Design dia_vrteplugin_rbdiag_udsservices
-------------------------------------------------

.. toctree::
    :maxdepth: 2

    UDSService
    EcuReset
    ReadByDataElement
    ServiceValidation
    GenericService
    ReadExtDataRecordByDataElement
    Authentication
