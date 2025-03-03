..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

.. sw_comp:: dia_coreplugin_security
   :id: SC_dia_coreplugin_security
   :status: accepted

   With this plugin we provide the possibility for security access.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_security library.

.. sw_bin:: libdia_coreplugin_security
   :id: SB_dia_coreplugin_security
   :status: accepted
   :includes: SC_dia_coreplugin_security, SB_dia_plugin_persistence, SB_dia_coreplugin_engine, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_security`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin Security <classdia_1_1security_1_1CorePluginSecurity.html>`).

