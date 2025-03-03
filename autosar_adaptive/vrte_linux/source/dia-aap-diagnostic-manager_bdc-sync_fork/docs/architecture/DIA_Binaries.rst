..
    Copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
    ============== -- H1
    -------------- -- H2
    ~~~~~~~~~~~~~~ -- H3
    ^^^^^^^^^^^^^^ -- H4

DIA Binaries
============

This section given an overview of the binaries of the dia-diagnostic-manager and its dependencies.

External Dependencies
---------------------

Dependencies to binaries provided by other VRTE function clusters and external libraries.

.. uml:: external_dependencies.plantuml


Internal Dependencies
---------------------

Dependencies between the binaries of the dia-diagnostic-manager.

.. needflow:: Internal Binary Dependencies
    :filter: is_need and (type == "sw_bin" or type == "sw_comp")
    :link_types: includes
    :config: lefttoright
    :show_link_names:
    :align: center
    :scale: 30

.. sw_bin:: librb-diag
    :id: SB_rb_diag
    :status: accepted
    :includes: PUB_ara_diag_DTCInformation, PUB_ara_diag_EcuResetRequest, PUB_ara_diag_Event, PUB_ara_diag_Monitor, PUB_ara_diag_Condition, PUB_ara_diag_OperationCycle, PUB_ara_diag_TypedDataElement, PUB_ara_diag_Conversation, PUB_ara_diag_DiagUdsNrcErrorDomain, PUB_ara_diag_DiagErrorDomain, PUB_ara_diag_DiagOfferErrorDomain, PUB_ara_diag_DiagReportingErrorDomain, PUB_ara_diag_GenericDataIdentifier, PUB_ara_diag_GenericRoutine, PUB_ara_diag_GenericUDSService, PUB_ara_diag_SecurityAccess, PUB_ara_diag_ServiceValidation, PUB_ara_diag_TypedDataIdentifier, PUB_ara_diag_TypedRoutine, PUB_ara_diag_CancellationHandler, PUB_bosch_vrte_dia_GenericDataElement, SC_rb_diag_eventmanagement, SC_rb_diag_udsservices, SC_rb_diag_common
    :bin_type: shared_lib
    :safety_level: ASIL-B

    Provides the :cpp:any:`ara::diag` APIs to the application.

.. sw_bin:: librb-dm-rbdiag-eventmanagement-vrte
    :id: SB_dia_vrteplugin_rbdiag_eventmanagement
    :status: accepted
    :includes: SC_dia_vrteplugin_rbdiag_eventmanagement, SB_dia_ukernel, SB_dia_service_interfaces_vrte, SB_dia_vrte_flatcfg
    :bin_type: shared_lib
    :safety_level: QM

    Contains the :need:`SC_dia_vrteplugin_rbdiag_eventmanagement`.

.. sw_bin:: librb-dm-rbdiag-udsservices-vrte
    :id: SB_dia_vrteplugin_rbdiag_udsservices
    :status: accepted
    :includes: SC_dia_vrteplugin_rbdiag_udsservices, SB_dia_ukernel, SB_dia_coreplugin_engine, SB_dia_coreplugin_routines, SB_dia_service_interfaces_vrte, SB_dia_vrte_flatcfg
    :bin_type: shared_lib
    :safety_level: QM

    Contains the :need:`SC_dia_vrteplugin_rbdiag_udsservices`

.. sw_bin:: librb-dm-app_state_management-vrte
    :id: SB_dia_vrteadapter_app_state_management
    :status: draft
    :includes: SC_dia_vrteadapter_app_state_management
    :bin_type: shared_lib
    :safety_level: QM

    Contains the :need:`SC_dia_vrteadapter_app_state_management`.

.. sw_bin:: librb-dm-dia-vrte-dmconfig
    :id: SB_dia_vrte_dmconfig
    :status: accepted
    :includes: SC_dia_vrte_dmconfig
    :bin_type: shared_lib
    :safety_level: QM

    Contains the :need:`SC_dia_vrte_dmconfig`.

.. sw_bin:: librb-dm-dia-vrte-flatcfg
    :id: SB_dia_vrte_flatcfg
    :status: accepted
    :includes: SC_dia_vrte_flatcfg, SB_dia_ukernel
    :bin_type: shared_lib
    :safety_level: QM

    Contains the :need:`SC_dia_vrte_flatcfg`.

.. sw_bin:: librb-dm-dem-vrte
    :id: SB_dia_vrteplugin_dem
    :status: accepted
    :includes: SC_dia_vrteplugin_dem, SB_dia_ukernel
    :bin_type: shared_lib
    :safety_level: QM

    Contains the :need:`SC_dia_vrteplugin_dem`.

.. sw_bin:: librb-dm-dcm-vrte
    :id: SB_dia_vrteplugin_dcm
    :status: accepted
    :includes: SC_dia_vrteplugin_dcm, SC_dia_vrte_logger, SB_dia_ukernel, SB_dia_service_interfaces_vrte
    :bin_type: shared_lib
    :safety_level: QM

    Contains the :need:`SC_dia_vrteplugin_dcm`, :need:`SC_dia_vrte_logger`.

.. sw_bin:: librb-dm-service-interfaces-vrte
    :id: SB_dia_service_interfaces_vrte
    :status: accepted
    :includes: SC_dia_vrte_aracom_service_interfaces
    :bin_type: shared_lib
    :safety_level: QM

    Contains the :need:`SC_dia_vrte_aracom_service_interfaces`.

.. sw_bin:: rb-dm
    :id: SB_rb_dm
    :status: accepted
    :includes: SB_dia_coreplugin_dem_base, SB_dia_coreplugin_doip, SB_dia_coreplugin_engine, SB_dia_coreplugin_dem_srvhdl, SB_dia_coreplugin_ecureset, SB_dia_coreplugin_props, SB_dia_coreplugin_roe, SB_dia_coreplugin_routines, SB_dia_coreplugin_security, SB_dia_coreplugin_srvhdl_internal, SB_dia_coreplugin_udd, SB_dia_ukernel, SB_dia_vrteplugin_dcm, SB_dia_vrteplugin_dem, SB_dia_vrte_dmconfig, SB_dia_vrte_flatcfg, SB_dia_service_interfaces_vrte, SB_dia_vrteplugin_rbdiag_udsservices, SB_dia_vrteplugin_rbdiag_eventmanagement
    :bin_type: executable
    :safety_level: QM
