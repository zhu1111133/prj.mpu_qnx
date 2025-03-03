..
   (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Event occurrence
================

Event occurrence represents the number of repetitions of the same DTC. An occurrence counter exists per :code:`EventRecord` as
part of the event related data and can be read via Read DTC Information (0x19) service, subfunction 0x06 - reportDTCExtDataRecordByDTCNumber.

Occurrence Counter Sequence Diagram
-----------------------------------

.. uml:: ../model/sequence_event_record_occurrence_counter.plantuml
   :caption: Event Record sequence with occurrence counter handling