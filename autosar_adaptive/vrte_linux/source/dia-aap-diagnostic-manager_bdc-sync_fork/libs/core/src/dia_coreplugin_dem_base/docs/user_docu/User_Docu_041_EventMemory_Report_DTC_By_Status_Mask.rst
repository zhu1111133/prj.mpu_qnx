..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

UDS 0x19 SubFunction 0x02: reportDTCByStatusMask
================================================

[:term:`ISO` 14229-1:2020(E)] The client can retrieve a list of DTCs, which satisfy a client defined status mask by sending a request
with the SubFunction byte set to reportDTCByStatusMask. This SubFunction allows the client to request
the server to report all DTCs that are "testFailed" OR "confirmed" OR "etc.".

.. note:: The target memory is the Primary Memory. Use UDS 0x19 SubFunction 0x17 to query the User Defined Memory DTCs by status mask

.. uml:: ../model/sequence_report_dtc_by_status_mask.plantuml
   :caption: EventMemoryManager Sequence Report DTC by Status Mask
