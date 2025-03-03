.. test_spec:: BtSharedHandle
   :id: TS_BINARY_SHARED_HANDLE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00362, SWS_PER_00363, SWS_PER_00364, SWS_PER_00367, SWS_PER_00368,
           SWS_PER_00369, SWS_PER_00370, SWS_PER_00398, SWS_PER_00402, SWS_PER_00403,
           SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_SHARED_HANDLE
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks if the SharedHandle-class is implemented and behaving as specified.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``SharedHandle`` constructed (:need:`SWS_PER_00362`)
      - Scenario 2: ``SharedHandle`` move constructed (:need:`SWS_PER_00367`)
      - Scenario 3: ``SharedHandle`` copy constructed (:need:`SWS_PER_00369`)
      - Scenario 4: ``SharedHandle`` move assigned (:need:`SWS_PER_00368`)
      - Scenario 5: ``SharedHandle`` copy assigned (:need:`SWS_PER_00370`)
      - Scenario 6: ``SharedHandle`` checked for validity (:need:`SWS_PER_00398`)
      - Scenario 7: ``SharedHandle`` accessed by pointer (:need:`SWS_PER_00363`)
      - Scenario 8: ``SharedHandle`` accessed by const pointer (:need:`SWS_PER_00364`)
      - Scenario 9: ``SharedHandle`` accessed by reference (:need:`SWS_PER_00402`)
      - Scenario 10: ``SharedHandle`` accessed by const reference (:need:`SWS_PER_00403`)


      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test


   **Test Details**

      - Scenario 1: ``SharedHandle`` constructed (:need:`SWS_PER_00362`)

        #. Construct a SharedHandle from a mock item

           **Description**

              Call ``SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed


      - Scenario 2: ``SharedHandle`` move constructed (:need:`SWS_PER_00367`)

        #. Construct a SharedHandle from a mock item

           **Description**

              Call ``SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Construct a SharedHandle by move-assigning from the previously created one

           **Description**

              Call ``SharedHandle<MockItem> newHandle(std::move(handle))``

           **Expected Result**

              - The new SharedHandle is successfully constructed
              - The object held by both of the SharedHandles is the same as the initial mockItem object


      - Scenario 3: ``SharedHandle`` copy constructed (:need:`SWS_PER_00369`)

        #. Construct a valid SharedHandle from a mock item

           **Description**

              Call ``SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Copy-construct the old SharedHandle into the new SharedHandle

           **Description**

              Call ``SharedHandle<MockItem> newHandle(handle)``

           **Expected Result**

              - The new SharedHandle is successfully constructed
              - The object held by both of the SharedHandles is the same as the initial mockItem object


      - Scenario 4: ``SharedHandle`` move assigned (:need:`SWS_PER_00368`)

        #. Construct a SharedHandle from a mock item

           **Description**

              Call ``SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Construct a SharedHandle<MockItem> from a nullptr

           **Description**

              Call ``SharedHandle<MockItem> newHandle(nullptr)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Move-assign the old SharedHandle into the new SharedHandle

           **Description**

              Call ``newHandle = std::move(handle)``

           **Expected Result**

              - The new SharedHandle is successfully constructed
              - The object held by both of the SharedHandles is the same as the initial mockItem object


      - Scenario 5: ``SharedHandle`` copy assigned (:need:`SWS_PER_00370`)

        #. Construct a valid SharedHandle from a mock item

           **Description**

              Call ``SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Construct a SharedHandle<MockItem> from a nullptr

           **Description**

              Call ``SharedHandle<MockItem> newHandle(nullptr)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Copy-assign the old SharedHandle into the new SharedHandle

           **Description**

              Call ``newHandle = handle``

           **Expected Result**

              - The new SharedHandle is successfully constructed
              - The object held by both of the SharedHandles is the same as the initial mockItem object


      - Scenario 6: ``SharedHandle`` checked for validity (:need:`SWS_PER_00398`)

        #. Construct a valid SharedHandle from a mock item

           **Description**

              Call ``SharedHandle<MockItem> validHandle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Construct an invalid SharedHandle<MockItem> from a nullptr

           **Description**

              Call ``SharedHandle<MockItem> invalidHandle(nullptr)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Check the validity of the constructed SharedHandles

           **Description**

              Call ``EXPECT_TRUE(validHandle)``
              Call ``EXPECT_FALSE(invalidHandle)``

           **Expected Result**

              Both functions returns succeed


      - Scenario 7: ``SharedHandle`` accessed by pointer (:need:`SWS_PER_00363`)

        #. Construct a non-const SharedHandle from a mock item

           **Description**

              Call ``SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Call derefencing operator ``->``

           **Description**

              Call ``handle.operator->()``

           **Expected Result**

              A pointer to the initial item is returned


      - Scenario 8: ``SharedHandle`` accessed by const pointer (:need:`SWS_PER_00364`)

        #. Construct a const SharedHandle from a mock item

           **Description**

              Call ``const SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Call derefencing operator ``->``

           **Description**

              Call ``handle.operator->()``

           **Expected Result**

              A pointer to the initial item is returned


      - Scenario 9: ``SharedHandle`` accessed by reference (:need:`SWS_PER_00402`)

        #. Construct a non-const SharedHandle from a mock item

           **Description**

              Call ``SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Construct a non-const mock item object from a reference to the SharedHandle

           **Description**

              Call ``MockItem item = (*handle)``

           **Expected Result**

              The object held by ``item`` is the same as the object used to create the old handle


      - Scenario 10: ``SharedHandle`` accessed by const reference (:need:`SWS_PER_00403`)

        #. Construct a const SharedHandle from a mock item

           **Description**

              Call ``const SharedHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A SharedHandle is successfully constructed

        #. Construct a const mock item object from a reference to the SharedHandle

           **Description**

              Call ``const MockItem item = (*handle)``

           **Expected Result**

              The object held by ``item`` is the same as the object used to create the old handle


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtSharedHandle`` and execute ``BtSharedHandle``

         **Expected Result**

            - Output: ``Execution of the binary './BtSharedHandle' with filter '*' was successful``
            - File ``BtSharedHandle.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtSharedHandle_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 10 tests.``
