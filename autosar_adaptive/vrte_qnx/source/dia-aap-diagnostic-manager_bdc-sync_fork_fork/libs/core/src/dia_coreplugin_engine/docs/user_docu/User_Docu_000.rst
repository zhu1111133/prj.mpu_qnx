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

.. sw_comp:: dia_coreplugin_engine
   :id: SC_dia_coreplugin_engine
   :status: accepted

   The **Diagnostics Engine** *(Engine)* handles basic operations which are needed for the diagnostic system.
   These are session handling (session change with condition check), conversation handling,
   validation of messages (validation chain), service access information and handling, and more
   responsibilities are handled within this plugin.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_engine library.

.. sw_bin:: libdia_coreplugin_engine
   :id: SB_dia_coreplugin_engine
   :status: accepted
   :includes: SC_dia_coreplugin_engine, SB_dia_coreplugin_udd, SB_dia_coreplugin_security, SB_dia_coreplugin_props, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_engine`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin Engines <classdia_1_1engine_1_1CorePluginEngines.html>`).


Conversation Manager Detailed Design
------------------------------------

:linkdoxygen:`ConversationManager <classdia_1_1engine_1_1ConversationManager.html>`

Conversation Detailed Design
----------------------------

:linkdoxygen:`Conversation <classdia_1_1engine_1_1Conversation.html>`
