..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

Software Architecture Overview
==============================


Static View
-----------

.. uml:: ../model/static_structure_ecureset.plantuml
   :caption: Static View of ECU Reset Management.


State Diagram
--------------------------

.. uml:: ../model/statechart-EcuResetImmediate.plantuml
   :caption: ECUReset State Diagram


Dynamic View
--------------------------

Cancellation
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_dia_coreplugin_ecureset_cancel_process.plantuml
   :caption: Routines Cancellation
