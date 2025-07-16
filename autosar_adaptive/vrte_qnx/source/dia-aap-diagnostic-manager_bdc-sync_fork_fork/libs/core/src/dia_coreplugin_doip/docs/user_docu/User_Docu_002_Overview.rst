..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

Software Architecture Overview
==============================

This Plugin *(DoIP)* contains several managers, each of them is a :code:`singleton` and handles a specific support task.


Startup Sequence
================

.. uml:: ../model/sequence_doip_plugin_startup.plantuml
   :caption: DoIP Startup Sequence Diagram

Usage of static/dynamic VIN
===========================

.. uml:: ../model/sequence_getActiveVIN.plantuml
   :caption: DoIP Active VIN Determination Sequence Diagram
