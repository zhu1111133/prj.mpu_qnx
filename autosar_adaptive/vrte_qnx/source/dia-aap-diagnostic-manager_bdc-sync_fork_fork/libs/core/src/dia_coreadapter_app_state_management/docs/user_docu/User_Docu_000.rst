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

.. sw_comp:: dia_coreadapter_app_state_management
   :id: SC_dia_coreadapter_app_state_management
   :status: accepted

   Simple adapter to manage different states of the Diagnostic System Running and Shutdown.
   This adapter can be used by different projects to realize their own state management adapter.

Internal Dependencies
---------------------

Dependencies of the dia_coreadapter_app_state_management library.

.. sw_bin:: libdia_coreadapter_app_state_management
   :id: SB_dia_coreadapter_app_state_management
   :status: accepted
   :includes: SC_dia_coreadapter_app_state_management, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreadapter_app_state_management`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CoreAdapter AppStateManagement <classdia_1_1adapter__app__state__management_1_1CoreAdapter__AppStateManagement.html>`).

