.. test_spec:: BtFileInfo
   :id: TS_BINARY_FILE_INFO
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00437, SWS_PER_00441, SWS_PER_00442, SWS_PER_00443, SWS_PER_00444, SWS_PER_00445, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_FILE_INFO
   :tags: test_req_based, test_interface

   **Test Design**

      This test verifies that ``FileInfo`` meets its requirements

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``FileInfo`` struct is defined
      - Scenario 2: ``FileInfo.creationTime`` is defined
      - Scenario 3: ``FileInfo.modificationTime`` is defined
      - Scenario 4: ``FileInfo.accessTime`` is defined
      - Scenario 5: ``FileInfo.fileCreationState`` is defined
      - Scenario 6: ``FileInfo.fileModificationState`` is defined

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation:

        This test requires no preparation, and no manifest.


      - Scenario 1: ``FileInfo`` struct is defined

        #. Verify that ``FileInfo`` is defined

           **Description**

              Check that ``FileInfo`` is a defined struct

           **Expected Result**

              ``creationTime`` is a defined member of the ``FileInfo``


      - Scenario 2: ``FileInfo.creationTime`` is defined

        #. Verify that ``FileInfo.creationTime`` is defined

           **Description**

              Check that ``creationTime`` is a defined member of the ``FileInfo`` struct

           **Expected Result**

              ``creationTime`` is a defined member of the ``FileInfo``


      - Scenario 3: ``FileInfo.modificationTime`` is defined

        #. Verify that ``FileInfo.modificationTime`` is defined

           **Description**

              Check that ``modificationTime`` is a defined member of the ``FileInfo`` struct

           **Expected Result**

              ``modificationTime`` is a defined member of the ``FileInfo``


      - Scenario 4: ``FileInfo.accessTime`` is defined

        #. Verify that ``FileInfo.accessTime`` is defined

           **Description**

              Check that ``accessTime`` is a defined member of the ``FileInfo`` struct

           **Expected Result**

              ``accessTime`` is a defined member of the ``FileInfo``


      - Scenario 5: ``FileInfo.fileCreationState`` is defined

        #. Verify that ``FileInfo.fileCreationState`` is defined

           **Description**

              Check that ``fileCreationState`` is a defined member of the ``FileInfo`` struct

           **Expected Result**

              ``fileCreationState`` is a defined member of the ``FileInfo``


      - Scenario 6: ``FileInfo.fileModificationState`` is defined

        #. Verify that ``FileInfo.fileModificationState`` is defined

           **Description**

              Check that ``fileModificationState`` is a defined member of the ``FileInfo`` struct

           **Expected Result**

              ``fileModificationState`` is a defined member of the ``FileInfo``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtFileInfo`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtFileInfo' with filter '*' was successful``
            - File ``BtFileInfo.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtFileInfo_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
