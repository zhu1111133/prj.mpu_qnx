..
   (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

UDS 0x19 SubFunction 0x14: reportDTCFaultDetectionCounter
=========================================================

[:term:`ISO` 14229-1:2020(E)] The client can retrieve a list of all current "prefailed" :term:`DTCs<DTC>` which have or have not yet
been detected as "pending" or "confirmed" at the time of the client's request.

.. note:: The target memory is the Primary Memory.

.. uml:: ../model/sequence_report_dtc_fault_detection_counter.plantuml
   :caption: EventMemoryManager Sequence Report DTC Fault Detection Counter
