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

.. sw_comp:: dia_coreplugin_routines
   :id: SC_dia_coreplugin_routines
   :status: accepted

   This plugin provides the possibility to start a routine that is embedded in the ECU.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_routines library.

.. sw_bin:: libdia_coreplugin_routines
   :id: SB_dia_coreplugin_routines
   :status: accepted
   :includes: SC_dia_coreplugin_routines, SB_dia_coreplugin_security, SB_dia_coreplugin_engine, SB_dia_coreplugin_props, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_routines`.

Code Documentation
==================

Have a look at the Doxygen of dia_coreplugin_routines.

:linkdoxygen:`CorePluginRoutines <classdia_1_1routines_1_1CorePluginRoutines.html>`
:linkdoxygen:`ServiceHandlerGenericRoutineCtrl <classdia_1_1routines_1_1ServiceHandlerGenericRoutineCtrl.html>`
