.. test_spec:: BtReadAccessor
   :id: TS_BINARY_READ_ACCESSOR
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00342, SWS_PER_00413, SWS_PER_00414, SWS_PER_00415, SWS_PER_00416, SWS_PER_00417, SWS_PER_00461, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_READ_ACCESSOR
   :tags: test_req_based, test_interface

   **Test Design**

      This test verifies that ``ReadAccessor`` meets its requirements

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ReadAccessor()`` default constructed
      - Scenario 2: ``ReadAccessor()`` move constructed
      - Scenario 3: ``ReadAccessor()`` copy constructed
      - Scenario 4: ``ReadAccessor()`` move assigned
      - Scenario 5: ``ReadAccessor()`` copy assigned
      - Scenario 6: ``ReadAccessor()`` destructed

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation:

        This test requires no preparation, and no manifest.


      - Scenario 1: ``ReadAccessor()`` default constructed

        #. Check that ReadAccessor can not be default constructed

           **Description**

              Call ``std::is_default_constructible<ReadAccessor>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 2: ``ReadAccessor()`` move constructed

        #. Check that ReadAccessor can not be move constructed

           **Description**

              Call ``std::is_move_constructible<ReadAccessor>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 3: ``ReadAccessor()`` copy constructed

        #. Check that ReadAccessor can not be copy constructed

           **Description**

              Call ``std::is_copy_constructible<ReadAccessor>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 4: ``ReadAccessor()`` move assigned

        #. Check that ReadAccessor can not be move assigned

           **Description**

              Call ``std::is_move_assignable<ReadAccessor>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 5: ``ReadAccessor()`` copy assigned

        #. Check that ReadAccessor can not be copy assigned

           **Description**

              Call ``std::is_copy_assignable<ReadAccessor>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 6: ``ReadAccessor()`` destructed

        #. Check that ReadAccessor can be destructed

           **Description**

              Call ``std::is_destructible<ReadAccessor>()``

           **Expected Result**

              Function returns ``true``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtReadAccessor`` and execute ``BtReadAccessor``

         **Expected Result**

            - Output: ``Execution of the binary './BtReadAccessor' with filter '*' was successful``
            - File ``BtReadAccessor.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtReadAccessor_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
