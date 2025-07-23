.. test_spec:: BtUniqueHandle
   :id: TS_BINARY_UNIQUE_HANDLE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00359, SWS_PER_00360, SWS_PER_00361, SWS_PER_00371,
           SWS_PER_00372, SWS_PER_00373, SWS_PER_00374, SWS_PER_00399,
           SWS_PER_00400, SWS_PER_00401, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_UNIQUE_HANDLE
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks if the UniqueHandle-class is implemented and behaving as specified.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``UniqueHandle`` constructed (:need:`SWS_PER_00359`)
      - Scenario 2: ``UniqueHandle`` move constructed (:need:`SWS_PER_00371`)
      - Scenario 3: ``UniqueHandle`` copy constructed (:need:`SWS_PER_00373`)
      - Scenario 4: ``UniqueHandle`` move assigned (:need:`SWS_PER_00372`)
      - Scenario 5: ``UniqueHandle`` copy assigned (:need:`SWS_PER_00374`)
      - Scenario 6: ``UniqueHandle`` checked for validity (:need:`SWS_PER_00399`)
      - Scenario 7: ``UniqueHandle`` accessed by pointer (:need:`SWS_PER_00360`)
      - Scenario 8: ``UniqueHandle`` accessed by const pointer (:need:`SWS_PER_00361`)
      - Scenario 9: ``UniqueHandle`` accessed by reference (:need:`SWS_PER_00400`)
      - Scenario 10: ``UniqueHandle`` accessed by const reference (:need:`SWS_PER_00401`)

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test


      **Test Details**

      - Scenario 1: ``UniqueHandle`` constructed (:need:`SWS_PER_00359`)

        #. Construct a UniqueHandle from a mock item

           **Description**

              Call ``UniqueHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A UniqueHandle is successfully constructed


      - Scenario 2: ``UniqueHandle`` move constructed (:need:`SWS_PER_00371`)

        #. Construct a UniqueHandle from a mock item

           **Description**

              Call ``UniqueHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Construct a UniqueHandle by move-assigning from the previously created one

           **Description**

              Call ``UniqueHandle<MockItem> newHandle(std::move(handle))``

           **Expected Result**

              - The new UniqueHandle is successfully constructed
              - The old UniqueHandle is invalidated
              - The object held by the new UniqueHandle is the same as the object used to create the old handle


      - Scenario 3: ``UniqueHandle`` copy constructed (:need:`SWS_PER_00373`)

        #. Check that UniqueHandle can not be copy constructed

           **Description**

              Call ``std::is_copy_constructible<UniqueHandle<MockItem>>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 4: ``UniqueHandle`` move assigned (:need:`SWS_PER_00372`)

        #. Construct a UniqueHandle from a mock item

           **Description**

              Call ``UniqueHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Construct a UniqueHandle<MockItem> from a nullptr

           **Description**

              Call ``UniqueHandle<MockItem> newHandle(nullptr)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Move-assign the old UniqueHandle into the new UniqueHandle

           **Description**

              Call ``newHandle = std::move(handle)``

           **Expected Result**

              - The new UniqueHandle is successfully constructed
              - The old UniqueHandle is invalidated
              - The object held by the new UniqueHandle is the same as the object used to create the old handle


      - Scenario 5: ``UniqueHandle`` copy assigned (:need:`SWS_PER_00374`)

        #. Check that UniqueHandle can not be copy assigned

           **Description**

              Call ``std::is_copy_assignable<UniqueHandle<MockItem>>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 6: ``UniqueHandle`` checked for validity (:need:`SWS_PER_00399`)

        #. Construct a valid UniqueHandle from a mock item

           **Description**

              Call ``UniqueHandle<MockItem> validHandle(mockItem)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Construct an invalid UniqueHandle<MockItem> from a nullptr

           **Description**

              Call ``UniqueHandle<MockItem> invalidHandle(nullptr)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Check the validity of the constructed UniqueHandles

           **Description**

              Call ``EXPECT_TRUE(validHandle)``
              Call ``EXPECT_FALSE(invalidHandle)``

           **Expected Result**

              Both functions returns succeed


      - Scenario 7: ``UniqueHandle`` accessed by pointer (:need:`SWS_PER_00360`)

        #. Construct a non-const UniqueHandle from a mock item

           **Description**

              Call ``UniqueHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Call derefencing operator ``->``

           **Description**

              Call ``handle.operator->()``

           **Expected Result**

              A pointer to the initial item is returned


      - Scenario 8: ``UniqueHandle`` accessed by const pointer (:need:`SWS_PER_00361`)

        #. Construct a const UniqueHandle from a mock item

           **Description**

              Call ``const UniqueHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Call derefencing operator ``->``

           **Description**

              Call ``handle.operator->()``

           **Expected Result**

              A pointer to the initial item is returned


      - Scenario 9: ``UniqueHandle`` accessed by reference (:need:`SWS_PER_00400`)

        #. Construct a non-const UniqueHandle from a mock item

           **Description**

              Call ``UniqueHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Construct a non-const mock item object from a reference to the UniqueHandle

           **Description**

              Call ``MockItem item = (*handle)``

           **Expected Result**

              The object held by ``item`` is the same as the object used to create the old handle


      - Scenario 10: ``UniqueHandle`` accessed by const reference (:need:`SWS_PER_00401`)

        #. Construct a const UniqueHandle from a mock item

           **Description**

              Call ``const UniqueHandle<MockItem> handle(mockItem)``

           **Expected Result**

              A UniqueHandle is successfully constructed

        #. Construct a const mock item object from a reference to the UniqueHandle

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

            Change into the test folder ``/opt/vrte/VRTE_BT/BtUniqueHandle`` and execute ``BtUniqueHandle``

         **Expected Result**

            - Output: ``Execution of the binary './BtUniqueHandle' with filter '*' was successful``
            - File ``BtUniqueHandle.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtUniqueHandle_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 10 tests.``
