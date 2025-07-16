..
   (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4
   https://titlecaseconverter.com/rules/
   https://titlecaseconverter.com/

Routine Handling
================

Routines are managed within :linkdoxygen:`RoutineCtrlManager <classdia_1_1routines_1_1RoutineCtrlManager.html>`.


.. doxygenclass:: dia::routines::RoutineCtrlManager
   :members:
   :outline:

Specific routines can be added via :code:`RoutineCtrlManager` interface. An external
tester can interact with the routines via :term:`UDS` request -- RoutineControl (0x31) Service
(:code:`ServiceHandlerGenericRoutineCtrl`)

Subfunctions supported by Routine:

* Start Routine (0x01) -- STR
* Stop Routine (0x02)  (optional) -- STPR
* Request Routine Result (0x03)  (optional) -- RRR


Status of Routine
-----------------

The current status of a routine shall be maintained within the routine
implementation, because only the routine knows it status.

Here you can find the different states:

.. doxygenenum:: dia::routines::RoutineStatus

Changing a status of a routine can be done via :code:`setStatus( RoutineStatus )`.


Mapping of Routine Status an Execution Status
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. In case the execution of the routine was **successful** the status shall be set to:

   .. code-block:: c++

      setStatus( RoutineStatus::COMPLETED_AND_OK )

#. In case the execution of the routine was **not successful** the status shall be set to:

   .. code-block:: c++

      setStatus( RoutineStatus::COMPLETED_AND_NOK )


#. In case of a timeout of the routine the status shall be set to:

   .. code-block:: c++

      setStatus( RoutineStatus::TIMED_OUT )


You can find several use case for routine state changes within :ref:`dia_plugin_routine_overview_dynamic_view`.