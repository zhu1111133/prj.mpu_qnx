..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

DIA Binaries
============

This section given an overview of the binaries of the dia-diagnostic-manager and its dependencies.

.. _sect:external_dependencies:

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
   :includes: PUB_ara_diag_DTCInformation, PUB_ara_diag_EcuResetRequest, PUB_ara_diag_Event, PUB_ara_diag_Monitor, PUB_ara_diag_Condition, PUB_ara_diag_OperationCycle, PUB_ara_diag_TypedDataElement, PUB_ara_diag_Conversation, PUB_ara_diag_DiagUdsNrcErrorDomain, PUB_ara_diag_DiagErrorDomain, PUB_ara_diag_DiagOfferErrorDomain, PUB_ara_diag_DiagReportingErrorDomain, PUB_ara_diag_GenericDataIdentifier, PUB_ara_diag_GenericRoutine, PUB_ara_diag_GenericUDSService, PUB_ara_diag_SecurityAccess, PUB_ara_diag_Authentication, PUB_ara_diag_ExternalAuthentication, PUB_ara_diag_ClientAuthentication, PUB_ara_diag_ClientAuthenticationHandle, PUB_ara_diag_DiagnosticServiceDynamicAccessList, PUB_ara_diag_DynamicAccessListDiagServiceBuilder, PUB_ara_diag_ServiceValidation, PUB_ara_diag_TypedDataIdentifier, PUB_ara_diag_TypedRoutine, PUB_ara_diag_CancellationHandler, PUB_bosch_vrte_dia_GenericDataElement, SC_rb_diag_eventmanagement, SC_rb_diag_udsservices, SC_rb_diag_common, PUB_ara_diag_MetaInfo
   :bin_type: shared_lib
   :safety_level: ASIL-B
   :configured_by: CFG_rb_diag

   Description:
   """"""""""""

   Provides the :cpp:any:`ara::diag` APIs to the application.

   Provided Interfaces:
   """"""""""""""""""""

   PUB_ara_diag_DTCInformation, PUB_ara_diag_EcuResetRequest, PUB_ara_diag_Event, PUB_ara_diag_Monitor, PUB_ara_diag_Condition, PUB_ara_diag_OperationCycle, PUB_ara_diag_TypedDataElement, PUB_ara_diag_Conversation, PUB_ara_diag_DiagUdsNrcErrorDomain, PUB_ara_diag_DiagErrorDomain, PUB_ara_diag_DiagOfferErrorDomain, PUB_ara_diag_DiagReportingErrorDomain, PUB_ara_diag_GenericDataIdentifier, PUB_ara_diag_GenericRoutine, PUB_ara_diag_GenericUDSService, PUB_ara_diag_SecurityAccess, PUB_ara_diag_Authentication, PUB_ara_diag_ExternalAuthentication, PUB_ara_diag_ClientAuthentication, PUB_ara_diag_ClientAuthenticationHandle, PUB_ara_diag_ServiceValidation, PUB_ara_diag_DiagnosticServiceDynamicAccessList, PUB_ara_diag_DynamicAccessListDiagServiceBuilder, PUB_ara_diag_TypedDataIdentifier, PUB_ara_diag_TypedRoutine, PUB_ara_diag_CancellationHandler, PUB_bosch_vrte_dia_GenericDataElement, PUB_ara_diag_MetaInfo

   Required Interfaces:
   """"""""""""""""""""
   .. uml:: ../../libs/rb-diag/src/bosch/vrte/dia/rb_diag_common/docs/interfaces_rb_diag_common.plantuml
   .. uml:: ../../libs/rb-diag/src/bosch/vrte/dia/rb_diag_eventmanagement/docs/interfaces_rb_diag_eventmanagement.plantuml
   .. uml:: ../../libs/rb-diag/src/bosch/vrte/dia/rb_diag_udsservices/docs/interfaces_rb_diag_udsservices.plantuml

   Dynamic Behavior:
   """""""""""""""""

   See the detailed design sections of :ref:`RbDiagCommon <sect:rb_diag_common_detailed_design>`, :ref:`RbDiagEventManagement <sect:rb_diag_eventmanagement_detailed_design>`, :ref:`RbDiagUdsServices <sect:rb_diag_udsservices_detailed_design>` for a high level overview.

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
   :includes: SC_dia_vrteplugin_rbdiag_udsservices, SB_dia_vrte_rbdiag_diagnosticservices, SB_dia_ukernel, SB_dia_coreplugin_engine, SB_dia_coreplugin_routines, SB_dia_service_interfaces_vrte, SB_dia_vrte_flatcfg
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_vrteplugin_rbdiag_udsservices`

.. sw_bin:: librb-dm-rbdiag-diagnosticservices-vrte
   :id: SB_dia_vrte_rbdiag_diagnosticservices
   :status: accepted
   :includes: SC_dia_vrte_rbdiag_diagnosticservices, SB_dia_ukernel, SB_dia_service_interfaces_vrte, SB_dia_vrte_flatcfg
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_vrte_rbdiag_diagnosticservices`

.. sw_bin:: librb-dm-app_state_management-vrte
   :id: SB_dia_vrteadapter_app_state_management
   :status: draft
   :includes: SC_dia_vrteadapter_app_state_management
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_vrteadapter_app_state_management`.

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
   :includes: SC_dia_vrteplugin_dem, SB_dia_vrte_rbdiag_diagnosticservices, SB_dia_ukernel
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
   :includes: SC_rb_dm, SB_dia_coreplugin_dem_base, SB_dia_coreplugin_doip, SB_dia_coreplugin_engine, SB_dia_coreplugin_dem_srvhdl, SB_dia_coreplugin_ecureset, SB_dia_coreplugin_props, SB_dia_coreplugin_roe, SB_dia_coreplugin_routines, SB_dia_coreplugin_security, SB_dia_coreplugin_udd, SB_dia_plugin_persistence, SB_dia_ukernel, SB_dia_vrteplugin_dcm, SB_dia_vrteplugin_dem, SB_dia_vrte_flatcfg, SB_dia_service_interfaces_vrte, SB_dia_vrteplugin_rbdiag_udsservices, SB_dia_vrteplugin_rbdiag_eventmanagement
   :bin_type: executable
   :safety_level: QM
