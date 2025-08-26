..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4
   https://titlecaseconverter.com/rules/
   https://titlecaseconverter.com/

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

Software Architecture Overview
==============================

State Diagram
-------------

.. uml:: ../model/statechart-RoutineCtrl_Manager.plantuml
   :caption: Routines State Diagram

.. _dia_plugin_routine_overview_dynamic_view:

Dynamic View
------------

Cancellation
~~~~~~~~~~~~

.. uml:: ../model/sequence_dia_coreplugin_routines_cancel_process.plantuml
   :caption: Routines Cancellation

Start and GetRoutineResult
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_dia_coreplugin_routines_start_getroutineresult.plantuml
   :caption: Routines Start and GetRoutineResult

Session Change
~~~~~~~~~~~~~~

.. uml:: ../model/sequence_sessionChangeOnRoutineControl.plantuml
   :caption: Session Change

Start Routine
~~~~~~~~~~~~~

.. uml:: ../model/sequence_startRoutineExternal.plantuml
   :caption: Start Routine

Stop Routine From Tester
~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_stopRoutineExternal.plantuml
   :caption: Stop Routine from Tester

.. _stop_routine_internally_by_session_change:

Stop Routine Internally (by Session Change)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_stopRoutineInternal.plantuml
   :caption: Stop Routine internally

.. _stop_routine_internally_and_start_same_routine_immediately:

Stop Routine Internally and Start the Same Routine Immediately
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_sessionChangeStopRoutineInternalAndStartSameRoutineImmediately.plantuml
   :caption: Stop Routine internally and start the same routine immediately

.. _stop_routine_internally_and_timeout_occurs:

Stop Routine Internally and Timeout occurs
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_sessionChangeStopRoutineInternalTimeout.plantuml
   :caption: Stop Routine internally and start the same routine immediately