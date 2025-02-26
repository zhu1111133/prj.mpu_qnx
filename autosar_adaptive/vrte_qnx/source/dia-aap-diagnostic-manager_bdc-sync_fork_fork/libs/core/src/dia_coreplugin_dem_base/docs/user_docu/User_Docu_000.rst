..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

This guide gives a detailed overview of the configuration and information about the internal behavior
that is of interest to the end user.

Software Component Description
==============================

.. sw_comp:: dia_coreplugin_dem_base
   :id: SC_dia_coreplugin_dem_base
   :status: accepted

   The **Diagnostics Event Memory** *(DEM)* will handle all Event Reports reported by Test applications.
   This plugin is responsible for processing and storing diagnostic events and associated data (snapshot data,
   extended data etc. pp.).
   Further, the :term:`DEM` provides fault information to the :term:`DCM` (e.g. clear or read all stored
   :term:`DTCs<DTC>` from the event memory). The :term:`DEM` offers interfaces to the application layer and
   to other plugins.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_dem_base library.

.. sw_bin:: libdia_coreplugin_dem_base
   :id: SB_dia_coreplugin_dem_base
   :status: accepted
   :includes: SC_dia_coreplugin_dem_base, SB_dia_plugin_persistence, SB_dia_coreplugin_props, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_dem_base`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin DemBase <classdia_1_1dem_1_1CorePluginDemBase.html>`).