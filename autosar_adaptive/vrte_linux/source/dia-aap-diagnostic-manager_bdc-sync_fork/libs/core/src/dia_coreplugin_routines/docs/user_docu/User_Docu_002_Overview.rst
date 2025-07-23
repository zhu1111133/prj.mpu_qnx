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

State Diagram
--------------------------

.. uml:: ../model/statechart-RoutineCtrl_Manager.plantuml
   :caption: Routines State Diagram

Dynamic View
--------------------------

Cancellation
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_dia_coreplugin_routines_cancel_process.plantuml
   :caption: Routines Cancellation

Start and GetRoutineResult
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_dia_coreplugin_routines_start_getroutineresult.plantuml
   :caption: Routines Start and GetRoutineResult
