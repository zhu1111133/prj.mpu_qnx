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

.. sw_comp:: dia_coreplugin_dynamic_loader
   :id: SC_dia_coreplugin_dynamic_loader
   :status: accepted

   The **Dynamic Loader** will handle dynamic loading of :code:`dia::ukernel::Plugin` from shared library.
   To be able to load plugins on request we must add a wrapper to our Plugin library. This wrapper
   is generated via cmake during configuration step. The files are generated into the build directory
   and filename starts with :code:`dyn_`.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_dynamic_loader library.

.. sw_bin:: libdia_coreplugin_dynamic_loader
   :id: SB_dia_coreplugin_dynamic_loader
   :status: accepted
   :includes: SC_dia_coreplugin_dynamic_loader, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_dynamic_loader`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin DynamicLoader <classdia_1_1dynamic__loader_1_1CorePluginDynamicLoader.html>`).

