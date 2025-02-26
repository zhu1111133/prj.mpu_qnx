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

.. sw_comp:: dia_coreadapter_trace_aralog
   :id: SC_dia_coreadapter_trace_aralog
   :status: accepted

   Simple adapter for tracing internal messages which forwards every message to autosar ARA::LOG.
   This adapter can be used by different projects to realize their own state tracing adapter.


Internal Dependencies
---------------------

Dependencies of the dia_coreadapter_trace_aralog library.

.. sw_bin:: libdia_coreadapter_trace_aralog
   :id: SB_dia_coreadapter_trace_aralog
   :status: accepted
   :includes: SC_dia_coreadapter_trace_aralog, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreadapter_trace_aralog`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CoreAdapter AraLog Trace <classdia_1_1CoreAdapter__Trace__AraLog.html>`).

