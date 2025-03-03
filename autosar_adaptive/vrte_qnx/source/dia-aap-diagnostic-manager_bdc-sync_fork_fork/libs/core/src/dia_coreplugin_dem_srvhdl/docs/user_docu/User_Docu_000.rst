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

.. sw_comp:: dia_coreplugin_dem_srvhdl
   :id: SC_dia_coreplugin_dem_srvhdl
   :status: accepted

   Provides several services for Applications to interact with the **Diagnostics Event Memory** *(DEM)*.

   * :cpp:class:`dia::dem_srvhdl::ServiceHandlerGenericReadFaultMemory`
   * :cpp:class:`dia::dem_srvhdl::ServiceHandlerGenericControlFaultMemory`


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_dem_srvhdl library.

.. sw_bin:: libdia_coreplugin_dem_srvhdl
   :id: SB_dia_coreplugin_dem_srvhdl
   :status: accepted
   :includes: SC_dia_coreplugin_dem_srvhdl, SB_dia_coreplugin_engine, SB_dia_coreplugin_dem_base, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_dem_srvhdl`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin DemServiceHandler <classdia_1_1dem__srvhdl_1_1CorePluginDemServiceHandler.html>`).

