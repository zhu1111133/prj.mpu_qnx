.. test_spec:: BtNamespace
   :id: TS_BINARY_NAMESPACE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00002, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_NAMESPACE
   :tags: test_req_based, test_interface

   **Test Design**

      This test verifies that all of the classes specified in the Persistency specification reside within the C++ namespace ``ara::per``

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: The ``SharedHandle()`` class resides in the ``ara::per`` namespace
      - Scenario 2: The ``UniqueHandle()`` class resides in the ``ara::per`` namespace
      - Scenario 3: The ``PerException()`` class resides in the ``ara::per`` namespace
      - Scenario 4: The ``PerErrorDomain()`` class resides in the ``ara::per`` namespace
      - Scenario 5: The ``KeyValueStorage()`` class resides in the ``ara::per`` namespace
      - Scenario 6: The ``FileStorage()`` class resides in the ``ara::per`` namespace
      - Scenario 7: The ``ReadAccessor()`` class resides in the ``ara::per`` namespace
      - Scenario 8: The ``ReadWriteAccessor()`` class resides in the ``ara::per`` namespace

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation:

        This test requires no preparation, and no manifest.


      - Scenario 1: The ``SharedHandle()`` class resides in the ``ara::per`` namespace

        #. Check that SharedHandle() is in the ara::per namespace

           **Description**

              Call ``tests::common::is_defined<ara::per::SharedHandle<MockItem>>::value``

           **Expected Result**

              Function returns ``true``


      - Scenario 2: The ``UniqueHandle()`` class resides in the ``ara::per`` namespace

        #. Check that UniqueHandle() is in the ara::per namespace

           **Description**

              Call ``tests::common::is_defined<ara::per::UniqueHandle<MockItem>>::value``

           **Expected Result**

              Function returns ``true``


      - Scenario 3: The ``PerException()`` class resides in the ``ara::per`` namespace

        #. Check that PerException() is in the ara::per namespace

           **Description**

              Call ``tests::common::is_defined<ara::per::PerException<MockItem>>::value``

           **Expected Result**

              Function returns ``true``


      - Scenario 4: The ``PerErrorDomain()`` class resides in the ``ara::per`` namespace

        #. Check that PerErrorDomain() is in the ara::per namespace

           **Description**

              Call ``tests::common::is_defined<ara::per::PerErrorDomain<MockItem>>::value``

           **Expected Result**

              Function returns ``true``


      - Scenario 5: The ``KeyValueStorage()`` class resides in the ``ara::per`` namespace

        #. Check that KeyValueStorage() is in the ara::per namespace

           **Description**

              Call ``tests::common::is_defined<ara::per::KeyValueStorage<MockItem>>::value``

           **Expected Result**

              Function returns ``true``


      - Scenario 6: The ``FileStorage()`` class resides in the ``ara::per`` namespace

        #. Check that FileStorage() is in the ara::per namespace

           **Description**

              Call ``tests::common::is_defined<ara::per::FileStorage<MockItem>>::value``

           **Expected Result**

              Function returns ``true``


      - Scenario 7: The ``ReadAccessor()`` class resides in the ``ara::per`` namespace

        #. Check that ReadAccessor() is in the ara::per namespace

           **Description**

              Call ``tests::common::is_defined<ara::per::ReadAccessor<MockItem>>::value``

           **Expected Result**

              Function returns ``true``


      - Scenario 8: The ``ReadWriteAccessor()`` class resides in the ``ara::per`` namespace

        #. Check that ReadWriteAccessor() is in the ara::per namespace

           **Description**

              Call ``tests::common::is_defined<ara::per::ReadWriteAccessor<MockItem>>::value``

           **Expected Result**

              Function returns ``true``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtNamespace`` and execute ``BtNamespace``

         **Expected Result**

            - Output: ``Execution of the binary './BtNamespace' with filter '*' was successful``
            - File ``BtNamespace.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtNamespace_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 8 tests.``
