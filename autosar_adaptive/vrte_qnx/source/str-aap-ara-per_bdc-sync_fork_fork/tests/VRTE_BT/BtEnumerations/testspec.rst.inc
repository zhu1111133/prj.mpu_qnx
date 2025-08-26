.. test_spec:: BtEnumerations
   :id: TS_BINARY_ENUMERATIONS
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00144, SWS_PER_00146, SWS_PER_00147, SWS_PER_00311, SWS_PER_00432, SWS_PER_00434,
           SWS_PER_00435, SWS_PER_00436, SWS_PER_00514, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_ENUMERATIONS
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test verifies that the enumerations specified in Persistency are as expected, and that the specified operators for it work as specified

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``OpenMode`` contains the required enum values with the expected numeric values
      - Scenario 2: Combine ``kAtTheBeginning`` and ``kTruncate`` using operator ``|`` of ``OpenMode``
      - Scenario 3: Combine ``kAtTheEnd`` and ``kAppend`` using operator ``|`` of ``OpenMode``
      - Scenario 4: Combine ``kAtTheEnd`` and ``kTruncate`` using operator ``|=`` of ``OpenMode``
      - Scenario 5: Combine ``kAtTheBeginning`` and ``kAppend`` using operator ``|=`` of ``OpenMode``
      - Scenario 6: ``PerErrc`` contains the required enum values with the expected numeric values
      - Scenario 7: ``FileCreationState`` contains the required enum values with the expected numeric values
      - Scenario 8: ``FileModificationState`` contains the required enum values with the expected numeric values
      - Scenario 9: ``RecoveryReportKind`` contains the required enum values with the expected numeric values
      - Scenario 10: ``Origin`` contains the required enum values with the expected numeric values

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation:

        This test requires no preparation, and no manifest.


      - Scenario 1: ``OpenMode`` contains the required enum values with the expected numeric value

        #. Check that all of the OpenMode values match the expected numeric values

           **Description**

              Call ``static_cast<std::uint32_t>(mode)`` with the mode returning the following values:

              ===============  =============
              mode             Numeric Value
              ===============  =============
              kAtTheBeginning  1 << 0
              kAtTheEnd        1 << 1
              kTruncate        1 << 2
              kAppend          1 << 3
              ===============  =============

           **Expected Result**

              All of the above ``OpenMode`` error codes match their expected numeric values


      - Scenario 2: Combine ``kAtTheBeginning`` and ``kTruncate`` using operator ``|`` of ``OpenMode``

        #. Use ``operator|`` to combine ``kAtTheBeginning`` and ``kTruncate``

           **Description**

              Call ``OpenMode mode = OpenMode::kAtTheBeginning | OpenMode::kTruncate``

           **Expected Result**

              Operation completes successfully

        #. Check the combined mode

           **Description**

              Compare the combined ``mode`` to the expected value

              .. code:: cpp

                 mode == static_cast<std::uint32_t>(OpenMode::kAtTheBeginning) |
                         static_cast<std::uint32_t>(OpenMode::kTruncate)

           **Expected Result**

              Operation returns ``true``


      - Scenario 3: Combine ``kAtTheEnd`` and ``kAppend`` using operator ``|`` of ``OpenMode``

        #. Use ``operator|`` to combine ``kAtTheEnd`` and ``kAppend``

           **Description**

              Call ``OpenMode mode = OpenMode::kAtTheEnd | OpenMode::kAppend``

           **Expected Result**

              Operation completes successfully

        #. Check the combined mode

           **Description**

              Compare the combined ``mode`` to the expected value

              .. code:: cpp

                 mode == static_cast<std::uint32_t>(OpenMode::kAtTheEnd) |
                         static_cast<std::uint32_t>(OpenMode::kAppend)

           **Expected Result**

              Operation returns ``true``


      - Scenario 4: Combine ``kAtTheEnd`` and ``kTruncate`` using operator ``|=`` of ``OpenMode``

        #. Use ``operator|=`` to combine ``kAtTheEnd`` and ``kTruncate``

           **Description**

              Call ``OpenMode mode = OpenMode::kAtTheEnd``
              Call ``mode |= OpenMode::kTruncate``

           **Expected Result**

              Operations complete successfully

        #. Check the combined mode

           **Description**

              Compare the combined ``mode`` to the expected value

              .. code:: cpp

                 mode == static_cast<std::uint32_t>(OpenMode::kAtTheEnd) |
                         static_cast<std::uint32_t>(OpenMode::kTruncate)

           **Expected Result**

              Operation returns ``true``


      - Scenario 5: Combine ``kAtTheBeginning`` and ``kAppend`` using operator ``|=`` of ``OpenMode``

        #. Use ``operator|=`` to combine ``kAtTheBeginning`` and ``kAppend``

           **Description**

              Call ``OpenMode mode = OpenMode::kAtTheBeginning``
              Call ``mode |= OpenMode::kAppend``

           **Expected Result**

              Operations complete successfully

        #. Check the combined mode

           **Description**

              Compare the combined ``mode`` to the expected value

              .. code:: cpp

                 mode == static_cast<std::uint32_t>(OpenMode::kAtTheBeginning) |
                         static_cast<std::uint32_t>(OpenMode::kAppend)

           **Expected Result**

              Operation returns ``true``


      - Scenario 6: ``PerErrc`` contains the required enum values with the expected numeric values

        #. Check that all of the PerErrc errors match the expected numeric value

           **Description**

              Call ``static_cast<ara::core::ErrorDomain::CodeType>(errorCode)`` with error codes returning the following values:

              ======================  =============
              errorCode               Numeric Value
              ======================  =============
              kStorageNotFound        1
              kKeyNotFound            2
              kIllegalWriteAccess     3
              kIntegrityCorrupted     5
              kValidationFailed       6
              kEncryptionFailed       7
              kDataTypeMismatch       8
              kInitValueNotAvailable  9
              kResourceBusy           10
              kOutOfStorageSpace      12
              kFileNotFound           13
              kInvalidPosition        15
              kIsEof                  16
              kInvalidOpenMode        17
              kInvalidSize            18
              kExtGeneric             256
              kExtParameter           257
              kExtInternal            258
              kExtNotImplemented      259
              ======================  =============

           **Expected Result**

              All of the above ``PerErrc`` error codes match their expected numeric values


      - Scenario 7: ``FileCreationState`` contains the required enum values with the expected numeric values

        #. Check that all of the FileCreationState values match the expected numeric value

           **Description**

              Call ``static_cast<std::uint32_t>(creationState)`` with creationStates returning the following values:

              ========================  =============
              creationState             Numeric Value
              ========================  =============
              kCreatedDuringInstallion  1
              kCreatedDuringUpdate      2
              kCreatedDuringReset       3
              kCreatedDuringRecovery    4
              kCreatedByApplication     5
              ========================  =============

           **Expected Result**

              All of the above ``FileCreationState`` error codes match their expected numeric values


      - Scenario 8: ``FileModificationState`` contains the required enum values with the expected numeric values

        #. Check that all of the FileModificationState values match the expected numeric value

           **Description**

              Call ``static_cast<std::uint32_t>(modificationState)`` with modificationStates returning the following values:

              ========================  =============
              modificationState         Numeric Value
              ========================  =============
              kModifiedDuringUpdate     2
              kModifiedDuringReset      3
              kModifiedDuringRecovery   4
              kModifiedByApplication    5
              ========================  =============

           **Expected Result**

              All of the above ``FileModificationState`` error codes match their expected numeric values


      - Scenario 9: ``RecoveryReportKind`` contains the required enum values with the expected numeric values

        #. Check that all of the RecoveryReportKind values match the expected numeric value

           **Description**

              Call ``static_cast<std::uint32_t>(reportKind)`` with reportKinds returning the following values:

              ==============================  =============
              reportKind                      Numeric Value
              ==============================  =============
              kKeyValueStorageRecoveryFailed  1
              kKeyValueStorageRecovered       2
              kKeyRecoveryFailed              3
              kKeyRecovered                   4
              kFileStorageRecoveryFailed      5
              kFileStorageRecovered           6
              kFileRecoveryFailed             7
              kFileRecovered                  8
              ==============================  =============

           **Expected Result**

              All of the above ``RecoveryReportKind`` error codes match their expected numeric values


      - Scenario 10: ``Origin`` contains the required enum values with the expected numeric values

        #. Check that all of the Origin values match the expected numeric value

           **Description**

              Call ``static_cast<std::uint32_t>(origin)`` with origins returning the following values:

              ==========  =============
              origin      Numeric Value
              ==========  =============
              kBeginning  0
              kCurrent    1
              kEnd        2
              ==========  =============

           **Expected Result**

              All of the above ``Origin`` error codes match their expected numeric values


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtEnumerations`` and execute ``BtEnumerations``

         **Expected Result**

            - Output: ``Execution of the binary './BtEnumerations' with filter '*' was successful``
            - File ``BtEnumerations.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtEnumerations_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 10 tests.``
