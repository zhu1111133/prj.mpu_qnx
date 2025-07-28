..
   (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

This guide gives a detailed overview of the configuration and information about the internal behavior
that is of interest to the end user.

Software Component Description
==============================

.. sw_comp:: dia_plugin_persistence
   :id: SC_dia_plugin_persistence
   :status: accepted

   This plugin gives the possibility to persist data into a file.


Internal Dependencies
---------------------

Dependencies of the dia_plugin_persistence library.

.. sw_bin:: libdia_plugin_persistence
   :id: SB_dia_plugin_persistence
   :status: accepted
   :includes: SC_dia_plugin_persistence, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_plugin_persistence`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`Plugin Persistence <classdia_1_1persistence_1_1PluginPersistence.html>`).