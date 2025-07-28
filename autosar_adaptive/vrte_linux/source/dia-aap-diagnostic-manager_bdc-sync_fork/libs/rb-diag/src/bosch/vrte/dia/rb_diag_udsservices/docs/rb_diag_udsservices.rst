..
    Copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
    ============== -- H1
    -------------- -- H2
    ~~~~~~~~~~~~~~ -- H3
    ^^^^^^^^^^^^^^ -- H4


rb_diag_udsservices
===================

.. sw_comp:: rb_diag_udsservices
    :id: SC_rb_diag_udsservices
    :status: accepted

    This component provides the :cpp:any:`ara::diag` interfaces for UDS services to the application and handles the communication to the rb-dm for these.

    .. uml:: interfaces_rb_diag_udsservices.plantuml

    In addition to the standard AUTOSAR interfaces the following VRTE-specific extensions are provided:

    - :cpp:class:`bosch::vrte::dia::GenericDataElement`



Design Decisions
----------------

.. des_dec:: UDS service handling and ara::com services are decoupled
    :id: DD_rb_diag_udsservices_01
    :status: accepted
    :relates_to: SC_rb_diag_udsservices

    The rb_diag_udsservices component provides a means to decouple the UDS service handling from the ara::com service handling.
    The ``AraUdsServiceHandler`` class implements the functionalities of the interface class ``IUdsServiceHandler`` via which the incoming UDS service requests will be propagated to the service application.
    The ``AraComUdsServiceSkeleton`` class implements the functionalities of the interface class ``IUdsServiceSkeleton``. This class acts as an ara::com service interface via which the services can be offered.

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
