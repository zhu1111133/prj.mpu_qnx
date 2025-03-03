..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Read DTC Information (0x19)
===========================

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

[:term:`ISO` 14229-1:2020(E)]
This service allows a client to read the status of server resident Diagnostic Trouble Code (DTC)
information from any server, or group of servers within a vehicle.

[:term:`ISO` 14229-1:2020(E)]
This service allows the client to do the following (:term:`UDS` 0x19 sub-services):

.. toctree::
   :name: :term:`UDS` 0x19 Sub services
   :maxdepth: 1

   Report User Defined Memory SnapshotData by DTC Number    <User_Docu_041_EventMemory_ReadDTCInformation_GenericReadFaultMemory.rst>
   DTC Snapshot Identification                              <User_Docu_041_EventMemory_DTC_Snapshot_Identification.rst>
   DTC Snapshot Record by DTC Number                        <User_Docu_041_EventMemory_DTC_Snapshot_Record_By_DTC_Number.rst>
   DTC ExtendedData Record by DTC Number                    <User_Docu_041_EventMemory_DTC_ExtData_Record_By_DTC_Number.rst>
   Report DTC Filtered by Status Mask (Primary Memory)      <User_Docu_041_EventMemory_Report_DTC_By_Status_Mask.rst>
   Report DTC Filtered by Status Mask (User Defined Memory) <User_Docu_041_EventMemory_Report_UserDefinedMemory_DTC_By_Status_Mask.rst>
   Report Number Of DTC by Status Mask                      <User_Docu_041_EventMemory_Report_Number_Of_DTC_By_Status_Mask.rst>
   Report Supported DTC                                     <User_Docu_041_EventMemory_Report_Supported_DTC.rst>
   Report DTC Fault Detection Counter                       <User_Docu_041_EventMemory_Report_DTC_FaultDetectionCounter.rst>
