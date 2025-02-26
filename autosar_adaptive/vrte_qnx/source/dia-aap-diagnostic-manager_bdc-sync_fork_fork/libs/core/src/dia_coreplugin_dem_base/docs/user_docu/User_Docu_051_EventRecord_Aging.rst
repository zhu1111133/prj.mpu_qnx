..
   (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Aging
=====

This section gives an overview about the aging handling. The implementation is based on the :term:`ISO` 14229-1.

Aging means that an :code:`EventRecord` is cleared after a certain amount of operation cycles with passed tests
had been observed.

.. table:: The following parameters can be configured to handle aging

  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | Parameter                                 | Possible values                | Description                                                                                                      |
  +===========================================+================================+==================================================================================================================+
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | AgingAllowed                              | true, false                    | Only in case of true, the aging counter is changed and aging is performed                                        |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | AgingRequiresTestedCycle                  | true, false                    | In case of true, the aging cylce must have been tested to change the counter                                     |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | AgingCycle                                | e.g. POWER, DEM_IGNITION       | Only if the parameterized cycle fits to the current cycle, the aging counter is changed and aging is performed   |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | AgingThreshold                            | e.g. 3                         | This means that after 3 passed operation cycles, an :code:`EventRecord` is cleared                               |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | AgingStrategy                             | TBD                            | future extension, TBD                                                                                            |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | StatusBitHandlingTestFailedSinceLastClear | NORMAL, AGING_AND_DISPLACEMENT | The :code:`TestFailedSinceLastClear` status bit will only be set to false,                                       |
  |                                           |                                | if :code:`AGING_AND_DISPLACEMENT` is set. The confirmed bit will always be set to false.                         |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+

There are several requirements which will lead to the necessity to provide and handle further parameters for aging in future.
E.g. depending on :code:`memoryEntryStorageTrigger`, the aging counter is changed only if confirmed and/or pending bit are set.

Aging handling is done when an operation cycle ends. The function :code:`operationCycleEnd` has the :code:`AgingCycle` as parameter. The :code:`AgingCycle` of the operation cycle
is checked against the :code:`AgingCycle` of the :code:`EventRecord`. Aging is only performed, if the aging cycles are the same and if :code:`AgingAllowed` is true.
In case of :code:`AgingRequiresTestedCycle`, the aging counter is only changed, if the cycle has been tested.

The :code:`AgingCounter`, which starts at :code:`AgingThreshold`, will then be decreased by 1. If it reaches value 0, the snapshot data and extended data of the :code:`EventRecord` are cleared
and the :code:`confirmed` status bit is set to false. If :code:`StatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT` is set, also the :code:`TestFailedSinceLastClear` bit is set to false.
Finally the :code:`AgingCounter` is reset to the :code:`AgingThreshold` and the :code:`TripCounter` is reset to 0.


Aging Sequence Diagrams
-----------------------

.. uml:: ../model/sequence_agingcounter_failure_case.plantuml
   :caption: Event Record sequence with aging counter handling where aging counter does not reach the aging counter threshold

.. uml:: ../model/sequence_agingcounter_success_case.plantuml
   :caption: Event Record sequence with aging counter handling where aging counter reaches the aging counter threshold

