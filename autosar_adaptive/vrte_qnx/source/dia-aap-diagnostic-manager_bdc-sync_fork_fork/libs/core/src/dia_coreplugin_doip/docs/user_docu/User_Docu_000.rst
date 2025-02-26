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

.. sw_comp:: dia_coreplugin_doip
   :id: SC_dia_coreplugin_doip
   :status: accepted

   The **Diagnostic over IP** (DoIP) Plugin will provide a vehicle diagnostics and communication DoIP
   Stack defined in ISO 13400-2.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_doip library.

.. sw_bin:: libdia_coreplugin_doip
   :id: SB_dia_coreplugin_doip
   :status: accepted
   :includes: SC_dia_coreplugin_doip, SB_dia_coreplugin_props, SB_dia_coreplugin_udd, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_doip`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin DoIP <classdia_1_1doip_1_1CorePluginDoIP.html>`).


