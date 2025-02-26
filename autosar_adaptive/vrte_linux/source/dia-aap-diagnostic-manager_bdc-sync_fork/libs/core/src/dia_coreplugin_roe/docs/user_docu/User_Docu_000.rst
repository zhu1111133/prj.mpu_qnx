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

.. sw_comp:: dia_coreplugin_roe
   :id: SC_dia_coreplugin_roe
   :status: accepted

   This plugin provides the possibility to automatically execute a diagnostic service in case a specified event occurs in the server.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_roe library.

.. sw_bin:: libdia_coreplugin_roe
   :id: SB_dia_coreplugin_roe
   :status: accepted
   :includes: SC_dia_coreplugin_roe, SB_dia_coreplugin_props, SB_dia_coreplugin_engine, SB_dia_coreplugin_dem_base, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_roe`.

Code Documentation
==================

.. note::
   For source code documentation we want to refer to the Doxygen documentation.

:linkdoxygen:`ResponseOnEventManager <classdia_1_1roe_1_1ResponseOnEventManager.html>`
:linkdoxygen:`ResponseOnEventDIDScheduler <classdia_1_1roe_1_1ResponseOnEventDIDScheduler.html>`
:linkdoxygen:`ServiceHandlerResponseOnEvent <classdia_1_1roe_1_1ServiceHandlerResponseOnEvent.html>`
:linkdoxygen:`ROECollectionStrategyDID <classdia_1_1roe_1_1ROECollectionStrategyDID.html>`
