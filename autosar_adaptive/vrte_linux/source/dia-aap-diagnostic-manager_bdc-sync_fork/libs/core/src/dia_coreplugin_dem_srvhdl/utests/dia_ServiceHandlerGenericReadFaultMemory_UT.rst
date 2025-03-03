..
    ATTENTION: This file is NOT automatically generated! Please edit it manually.



dia_ServiceHandlerGenericReadFaultMemory_UT
===========================================

.. test_spec:: dia_UTServiceHandlerGenericReadFaultMemory::vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_1
    :id: TS_UT_dia_UTServiceHandlerGenericReadFaultMemory_vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_1
    :status: accepted
    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00006

    Test case to check that if a DTCSnapshotRecord contains 255 dataIdentifiers, the response parameter DTCSnapshotRecordNumberOfIdentifiers (DTCSSRNI) is set to 0xFF.

    Test Steps
    ----------

    1. Compare expected response vs current response (positive response with DTCSSRNI equal to 0xFF)

        **Expected Result:**
        equal


.. test_spec:: dia_UTServiceHandlerGenericReadFaultMemory::vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_2
    :id: TS_UT_dia_UTServiceHandlerGenericReadFaultMemory_vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_2
    :status: accepted
    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00006

    Test case to check that if a DTCSnapshotRecord contains 257 (or more) dataIdentifiers, the response parameter DTCSnapshotRecordNumberOfIdentifiers (DTCSSRNI) is set to 0.

    Test Steps
    ----------

    1. Compare expected response vs current response (positive response with DTCSSRNI equal to 0)

        **Expected Result:**
        equal
