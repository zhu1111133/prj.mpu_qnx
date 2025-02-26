.. test_spec:: BtFileStorage
   :id: TS_BINARY_FILE_STORAGE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00326, SWS_PER_00327, SWS_PER_00328, SWS_PER_00329, SWS_PER_00330, SWS_PER_00340,
           SWS_PER_00460, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_FILE_STORAGE
   :tags: test_req_based, test_interface

   **Test Design**

      This test verifies that ``FileStorage`` meets its requirements

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``FileStorage()`` default constructed
      - Scenario 2: ``FileStorage()`` move constructed
      - Scenario 3: ``FileStorage()`` copy constructed
      - Scenario 4: ``FileStorage()`` move assigned
      - Scenario 5: ``FileStorage()`` copy assigned
      - Scenario 6: ``FileStorage()`` destructed

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation:

        This test requires no preparation, and no manifest.


      - Scenario 1: ``FileStorage()`` default constructed

        #. Check that FileStorage can not be default constructed

           **Description**

              Call ``std::is_default_constructible<FileStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 2: ``FileStorage()`` move constructed

        #. Check that FileStorage can not be move constructed

           **Description**

              Call ``std::is_move_constructible<FileStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 3: ``FileStorage()`` copy constructed

        #. Check that FileStorage can not be copy constructed

           **Description**

              Call ``std::is_copy_constructible<FileStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 4: ``FileStorage()`` move assigned

        #. Check that FileStorage can not be move assigned

           **Description**

              Call ``std::is_move_assignable<FileStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 5: ``FileStorage()`` copy assigned

        #. Check that FileStorage can not be copy assigned

           **Description**

              Call ``std::is_copy_assignable<FileStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 6: ``FileStorage()`` destructed

        #. Check that FileStorage can be destructed

           **Description**

              Call ``std::is_destructible<FileStorage>()``

           **Expected Result**

              Function returns ``true``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtFileStorage`` and execute ``run.sh``

         **Expected Result**

            - Output: ``Execution of the binary './BtFileStorage' with filter '*' was successful``
            - File ``BtFileStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtFileStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
