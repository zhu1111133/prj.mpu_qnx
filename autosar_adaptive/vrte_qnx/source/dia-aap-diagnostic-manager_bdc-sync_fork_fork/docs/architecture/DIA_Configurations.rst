..
   @copyright 2024 ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

DIA Configurations
==================

This section given an overview of configuration used by the binaries of the dia-diagnostic-manager and its dependencies.

.. config:: <libaradiag_<process_name>_<swcl_name>_flatcfg.bin>
   :id: CFG_rb_diag
   :status: accepted
   :cfg_type: file
   :realized_by: SC_rb_diag_common

   Description:
   """"""""""""

   Flatbuffer configuration file for applications using the ara::diag library.
   Session, SecurityLevel, OperationCycle, Monitor, Event, DTCInformation, EnableCondition, ExternalAuthentication and DoIpNetworkConfiguration parameters can be configured.

   Integration:
   """"""""""""

   Please see section :ref:`sect:configuration_and_integration` for a detailed overview.

.. config:: <aradiagd__<swcl_name>_flatcfg.bin>
   :id: CFG_rb_dm
   :status: accepted
   :cfg_type: file
   :realized_by: SC_dia_vrte_flatcfg

   Description:
   """"""""""""

   Flatbuffer configuration file of the diagnostic manager daemon.
   Diagnostic Communication Management, Diagnostic Event Management parameters can be configured.

   Integration:
   """"""""""""

   Please see section :ref:`sect:configuration_and_integration` for a detailed overview.
