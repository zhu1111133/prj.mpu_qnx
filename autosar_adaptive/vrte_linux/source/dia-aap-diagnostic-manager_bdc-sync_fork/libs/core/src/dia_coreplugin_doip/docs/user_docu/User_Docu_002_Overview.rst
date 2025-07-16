..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.


High-Level Design Overview
==========================

This Plugin *(DoIP)* contains several Manager, each of them is a :code:`singleton` and handles a specific support task.


Startup Sequence
================

.. uml:: ../model/sequence_doip_plugin_startup.plantuml
   :caption: DoIP Startup Sequence Diagram
