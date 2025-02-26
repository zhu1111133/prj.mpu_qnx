..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

UDS 0x19 SubFunction 0x0A: reportSupportedDTC
================================================

[:term:`ISO` 14229-1:2020(E)] A client can retrieve the status of all :term:`DTCs<DTC>` supported by the server by sending a request
for this service with the SubFunction set to reportSupportedDTCs. The response to this request contains
the :code:`DTCStatusAvailabilityMask`, which provides an indication of :term:`DTC` status bits that are supported by the server for masking purposes.
Following the :code:`DTCStatusAvailabilityMask`, the response also contains the listOfDTCAndStatusRecord, which contains the :term:`DTC` number and
associated status for every diagnostic trouble code supported by the server.

.. note:: The target memory is the Primary Memory.

.. uml:: ../model/sequence_report_supported_dtc.plantuml
   :caption: EventMemoryManager Sequence Report Supported DTC
