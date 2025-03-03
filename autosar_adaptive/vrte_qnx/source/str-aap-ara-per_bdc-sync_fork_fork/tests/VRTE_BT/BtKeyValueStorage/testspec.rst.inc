.. test_spec:: BtKeyValueStorage
   :id: TS_BINARY_KEY_VALUE_STORAGE
   :status: accepted
   :tests: BP_ARA_PER, SB_LIB_RB_PER,
           SWS_PER_00050, SWS_PER_00322, SWS_PER_00323, SWS_PER_00324, SWS_PER_00325, SWS_PER_00339,
           SWS_PER_00459,
           SWS_AUTOSAR_PERSISTENCY_EXT_00002,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020
   :satisfied_by: TR_BINARY_KEY_VALUE_STORAGE
   :tags: test_req_based, test_interface

   **Test Design**

      This test verifies that ``KeyValueStorage`` meets its requirements

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``KeyValueStorage()`` default constructed
      - Scenario 2: ``KeyValueStorage()`` move constructed
      - Scenario 3: ``KeyValueStorage()`` copy constructed
      - Scenario 4: ``KeyValueStorage()`` move assigned
      - Scenario 5: ``KeyValueStorage()`` copy assigned
      - Scenario 6: ``KeyValueStorage()`` destructed

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation:

        This test requires no preparation, and no manifest.


      - Scenario 1: ``KeyValueStorage()`` default constructed

        #. Check that KeyValueStorage can not be default constructed

           **Description**

              Call ``std::is_default_constructible<KeyValueStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 2: ``KeyValueStorage()`` move constructed

        #. Check that KeyValueStorage can not be move constructed

           **Description**

              Call ``std::is_move_constructible<KeyValueStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 3: ``KeyValueStorage()`` copy constructed

        #. Check that KeyValueStorage can not be copy constructed

           **Description**

              Call ``std::is_copy_constructible<KeyValueStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 4: ``KeyValueStorage()`` move assigned

        #. Check that KeyValueStorage can not be move assigned

           **Description**

              Call ``std::is_move_assignable<KeyValueStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 5: ``KeyValueStorage()`` copy assigned

        #. Check that KeyValueStorage can not be copy assigned

           **Description**

              Call ``std::is_destructible<KeyValueStorage>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 6: ``KeyValueStorage()`` destructed

        #. Check that KeyValueStorage can be destructed

           **Description**

              Call ``std::is_destructible<KeyValueStorage>()``

           **Expected Result**

              Function returns ``true``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtKeyValueStorage`` and execute ``BtKeyValueStorage``

         **Expected Result**

            - Output: ``Execution of the binary './BtKeyValueStorage' with filter '*' was successful``
            - File ``BtKeyValueStorage.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtKeyValueStorage_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
