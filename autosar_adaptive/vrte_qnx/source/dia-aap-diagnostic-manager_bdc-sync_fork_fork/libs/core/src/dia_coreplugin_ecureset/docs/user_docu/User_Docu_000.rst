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

.. sw_comp:: dia_coreplugin_ecureset
   :id: SC_dia_coreplugin_ecureset
   :status: accepted

   This plugin performs an ECU reset and provides a default strategy for a reset.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_ecureset library.

.. sw_bin:: libdia_coreplugin_ecureset
   :id: SB_dia_coreplugin_ecureset
   :status: accepted
   :includes: SC_dia_coreplugin_ecureset, SB_dia_coreplugin_props, SB_dia_coreplugin_udd, SB_dia_coreplugin_security, SB_dia_coreplugin_engine, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_ecureset`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin EcuReset <classdia_1_1ecureset_1_1CorePluginEcuReset.html>`).

