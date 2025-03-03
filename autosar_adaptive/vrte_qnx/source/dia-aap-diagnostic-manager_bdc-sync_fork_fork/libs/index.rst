..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

DIA Software Components
=======================

This section lists the software components of the dia-diagnostic-manager.

µCore - Core Adapters & Plugins
-------------------------------

.. toctree-filt::
   :maxdepth: 1

   dia_ukernel <core/src/dia_ukernel/docs/user_docu/index>
   :notUsedInVrte:dia_coreadapter_app_state_management <core/src/dia_coreadapter_app_state_management/docs/user_docu/index.rst>
   :notUsedInVrte:dia_coreadapter_trace <core/src/dia_coreadapter_trace/docs/user_docu/index.rst>
   :notUsedInVrte:dia_coreadapter_trace_aralog <core/src/dia_coreadapter_trace_aralog/docs/user_docu/index.rst>
   dia_coreplugin_dem_base <core/src/dia_coreplugin_dem_base/docs/user_docu/index>
   dia_coreplugin_dem_srvhdl <core/src/dia_coreplugin_dem_srvhdl/docs/user_docu/index>
   dia_coreplugin_doip <core/src/dia_coreplugin_doip/docs/user_docu/index>
   :notUsedInVrte:dia_coreplugin_dynamic_loader <core/src/dia_coreplugin_dynamic_loader/docs/user_docu/index>
   dia_coreplugin_ecureset <core/src/dia_coreplugin_ecureset/docs/user_docu/index>
   dia_coreplugin_engine <core/src/dia_coreplugin_engine/docs/user_docu/index>
   dia_coreplugin_props <core/src/dia_coreplugin_props/docs/user_docu/index>
   dia_coreplugin_roe <core/src/dia_coreplugin_roe/docs/user_docu/index>
   dia_coreplugin_routines <core/src/dia_coreplugin_routines/docs/user_docu/index>
   dia_coreplugin_security <core/src/dia_coreplugin_security/docs/user_docu/index>
   :notUsedInVrte:dia_coreplugin_srvhdl_internal <core/src/dia_coreplugin_srvhdl_internal/docs/user_docu/index>
   dia_coreplugin_udd <core/src/dia_coreplugin_udd/docs/user_docu/index>
   dia_plugin_persistence <core/src/dia_plugin_persistence/docs/user_docu/index>
   :notUsedInVrte:dia_coreplugin_updownload <core/src/dia_coreplugin_updownload/docs/user_docu/index.rst>


VRTE Adapters & Plugins
-----------------------

.. toctree::
   :maxdepth: 1

   dia_vrte_flatcfg/docs/dia_vrte_flatcfg.rst
   dia_vrte_aracom_service_interfaces/docs/dia_vrte_aracom_service_interfaces.rst
   dia_vrteplugin_dem/docs/dia_vrteplugin_dem.rst
   dia_vrteplugin_dcm/dia_vrte_application_state_management_adapter/docs/dia_vrteadapter_app_state_management.rst
   dia_vrteplugin_dcm/docs/dia_vrteplugin_dcm.rst
   dia_vrteplugin_dcm/dia_vrte_logger/docs/dia_vrte_logger.rst
   dia_vrte_rbdiag_diagnosticservices/docs/dia_vrte_rbdiag_diagnosticservices.rst
   dia_vrteplugin_rbdiag_eventmanagement/docs/dia_vrteplugin_rbdiag_eventmanagement.rst
   dia_vrteplugin_rbdiag_udsservices/docs/dia_vrteplugin_rbdiag_udsservices.rst

VRTE ara::diag Application API Library
--------------------------------------

.. toctree::
   :maxdepth: 1

   rb-diag/src/bosch/vrte/dia/rb_diag_common/docs/rb_diag_common.rst
   rb-diag/src/bosch/vrte/dia/rb_diag_eventmanagement/docs/rb_diag_eventmanagement.rst
   rb-diag/src/bosch/vrte/dia/rb_diag_udsservices/docs/rb_diag_udsservices.rst
   rb-diag/docs/rb-diag_design_decisions.rst
