..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

This guide gives a detailed overview of the configuration and information about the internal behavior
that is of interest to the end user.

Software Component Description
==============================

.. sw_comp:: dia_coreplugin_srvhdl_internal
   :id: SC_dia_coreplugin_srvhdl_internal
   :status: accepted

   This plugin provides several internal services like enabling/disabling of traces, persisting data,
   generate fake test reports and more.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_srvhdl_internal library.

.. sw_bin:: libdia_coreplugin_srvhdl_internal
   :id: SB_dia_coreplugin_srvhdl_internal
   :status: accepted
   :includes: SC_dia_coreplugin_srvhdl_internal, SB_dia_coreplugin_engine, SB_dia_coreplugin_dem_base, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_srvhdl_internal`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin SrvHdl Internal <classdia_1_1srvhdl__internal_1_1CorePluginServiceHandlersInternal.html>`).

