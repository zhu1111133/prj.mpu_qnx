..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Event Record Status
===================

The status of an :code:`EventRecord` is represented in an 8 bit mask. Performing a clear :term:`DTC` we will have status :code:`0x50`.


+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
| Meaning of the bit                 | Bit Pos |         Examples                                             |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
|                                    |         |  80  |  16  |  39  |  44  |  46  |  47  | 101  | 108  | 109  |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
|                                    |         | 0x50 | 0x10 | 0x27 | 0x2C | 0x2E | 0x2F | 0x65 | 0x6C | 0x6D |
+====================================+=========+======+======+======+======+======+======+======+======+======+
| testFailed                         | 0       |   0  |   0  |   1  |   0  |   0  |   1  |   1  |   0  |  1   |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
| testFailedThisOperatingCycle       | 1       |   0  |   0  |   1  |   0  |   1  |   1  |   0  |   0  |  0   |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
| pendingDTC                         | 2       |   0  |   0  |   1  |   1  |   1  |   1  |   1  |   1  |  1   |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
| confirmedDTC                       | 3       |   0  |   0  |   0  |   1  |   1  |   1  |   0  |   1  |  1   |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
| testNotCompletedSinceLastClear     | 4       |   1  |   1  |   0  |   0  |   0  |   0  |   0  |   0  |  0   |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
| testFailedSinceLastClear           | 5       |   0  |   0  |   1  |   1  |   1  |   1  |   1  |   1  |  1   |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
| testNotCompletedThisOperatingCycle | 6       |   1  |   0  |   0  |   0  |   0  |   0  |   1  |   1  |  1   |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+
| warningIndicatorRequested          | 7       |   0  |   0  |   0  |   0  |   0  |   0  |   0  |   0  |  0   |
+------------------------------------+---------+------+------+------+------+------+------+------+------+------+


Status Bit Mask -- State Changes
--------------------------------

.. uml:: ../model/activity_event_record_status_bits_counter_once_a_operation_cycle.plantuml
   :caption: Activity diagram to depict changes of status bits depending on events like
             test reports and operation cycle changes in case of handling counter on
             test failed once within an operation cycle.

.. uml:: ../model/activity_event_record_status_bits_counter_on_each_failed.plantuml
   :caption: Activity diagram to depict changes of status bits depending on events like
             test reports and operation cycle changes in case of handling counter on each
             test failed report.