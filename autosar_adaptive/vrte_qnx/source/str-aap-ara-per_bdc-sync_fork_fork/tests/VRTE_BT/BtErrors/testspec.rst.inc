.. test_spec:: BtErrors
   :id: TS_BINARY_ERRORS
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00312, SWS_PER_00313, SWS_PER_00314, SWS_PER_00315, SWS_PER_00350,
           SWS_PER_00351, SWS_PER_00352, SWS_PER_00353, SWS_PER_00354, SWS_PER_00355, SWS_PER_00411,
           SWS_PER_00412, SWS_PER_00473, SWS_PER_00474, SWS_PER_00475, SWS_PER_00476, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_ERRORS
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test verifies that various classes related to persistency errors, and their methods and relevant enums meets their requirements

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``PerErrorDomain`` class is defined
      - Scenario 2: ``PerErrorDomain::Errc`` is derived from ``PerErrc``
      - Scenario 3: ``PerErrorDomain::Exception`` is derived from ``PerException``
      - Scenario 4: ``PerErrorDomain`` is default constructible
      - Scenario 5: ``PerErrorDomain::Name()`` returns the correct name
      - Scenario 6: ``PerErrorDomain::Message()`` returns the error message for each error
      - Scenario 7: ``PerErrorDomain::ThrowAsException()`` throws an error when called
      - Scenario 8: ``GetPerDomain()`` returns a valid reference to ``ara::core::ErrorDomain``
      - Scenario 9: ``MakeErrorCode`` returns a valid ``ara::core::ErrorCode`` object with valid ``PerErrc``
      - Scenario 10: ``PerException`` class is defined
      - Scenario 11: ``PerException`` is constructible
      - Scenario 12: ``GetPerDomain()`` returns ``ara::per::PerErrorDomain``
      - Scenario 13: ``PerException`` is thrown by ``PerErrorDomain`` when passed error code

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation:

        This test requires no preparation, and no manifest.


      - Scenario 1: ``PerErrorDomain`` class is defined

        #. Check that PerErrorDomain is defined

           **Description**

              Check the value of ``tests::common::is_defined<PerErrorDomain>::value``

           **Expected Result**

              Member value is ``true``


      - Scenario 2: ``PerErrorDomain::Errc`` is derived from ``PerErrc``

        #. Check that PerErrorDomain::Errc and PerErrc are the same type

           **Description**

              Call ``std::is_same<PerErrorDomain::Errc, PerErrc>``;

           **Expected Result**

              Function returns ``true``


      - Scenario 3: ``PerErrorDomain::Exception`` is derived from ``PerException``

        #. Check that PerErrorDomain::Exception and PerException are the same type

           **Description**

              Call ``std::is_same<PerErrorDomain::Exception, PerException>``;

           **Expected Result**

              Function returns ``true``


      - Scenario 4: ``PerErrorDomain`` is default constructible

        #. Check that PerErrorDomain is default constructible

           **Description**

              Call ``std::is_default_constructible<PerErrorDomain>()``

           **Expected Result**

              Function returns ``true``


      - Scenario 5: ``PerErrorDomain::Name()`` returns the correct name

        #. Call PerErrorDomain::Name()

           **Description**

              Call ``GetPerDomain().Name()``

           **Expected Result**

              Function returns string ``"Per"``


      - Scenario 6: ``PerErrorDomain::Message()`` returns the error message for each error

        #. Call PerErrorDomain::Message() with all PerErrc error codes

           **Description**

              Call ``PerErrorDomain::Message(ErrorDomain::CodeType(error))`` with the following error codes:

              - ``kStorageNotFound``
              - ``kKeyNotFound``
              - ``kIllegalWriteAccess``
              - ``kPhysicalStorageFailure``
              - ``kIntegrityCorrupted``
              - ``kValidationFailed``
              - ``kEncryptionFailed``
              - ``kDataTypeMismatch``
              - ``kInitValueNotAvailable``
              - ``kResourceBusy``
              - ``kOutOfStorageSpace``
              - ``kFileNotFound``
              - ``kInvalidPosition``
              - ``kIsEof``
              - ``kInvalidOpenMode``
              - ``kInvalidSize``

           **Expected Result**

              All function calls return a non-zero length string.


      - Scenario 7: ``PerErrorDomain::ThrowAsException()`` throws an error when called

        #. Call ThrowAsException()

           **Description**

              Call ``GetPerDomain().ThrowAsException(PerErrc::kOutOfStorageSpace)``

           **Expected Result**

              Exception of type ``PerErrorDomain::Exception`` is thrown


      - Scenario 8: ``GetPerDomain()`` returns a valid reference to ``ara::core::ErrorDomain``

        #. Call GetPerDomain()

           **Description**

              Call ``GetPerDomain()``

           **Expected Result**

              Returned value is of type ara::core::ErrorDomain

        #. Check that the returned result is of type const ErrorDomain&

           **Description**

              Call ``std::is_same<decltype(res), const ara::core::ErrorDomain&>``

           **Expected Result**

              Function returns ``true``


      - Scenario 9: ``MakeErrorCode`` returns a valid ``ara::core::ErrorCode`` object

        #. Call MakeErrorCode()

           **Description**

              Call ``ara::core::ErrorCode errorCode = MakeErrorCode(256, 15)``

           **Expected Result**

              Function returns an ``ErrorCode`` object

        #. Check that the returned ``ErrorCode`` object has the correct domain

           **Description**

              Call ``errorCode.Domain()``

           **Expected Result**

              Function returns the same value as ``GetPerDomain()``

        #. Check that the returned ``ErrorCode`` object contains the expected value

           **Description**

              Call ``errorCode.Value()``

           **Expected Result**

              Function returns ``256``

        #. Check that the returned ``ErrorCode`` object contains the expected support data

           **Description**

              Call ``errorCode.SupportData()``

           **Expected Result**

              Function returns ``15``


      - Scenario 10: ``PerException`` class is defined

        #. Check that PerException is defined

           **Description**

              Check the value of ``tests::common::is_defined<PerException>::value``

           **Expected Result**

              Member value is ``true``


      - Scenario 11: ``PerException`` is constructible

        #. Check that PerException is constructible

           **Description**

              Call ``std::is_constructible<PerException, ara::core::ErrorCode>()``

           **Expected Result**

              Function returns ``true``


      - Scenario 12: ``GetPerDomain()`` returns ``ara::per::PerErrorDomain``

        #. Check that ``GetPerDomain()`` returns the global ``ara::per::PerErrorDomain`` object

            **Description**

                Call ``GetPerDomain()``

            **Expected Result**

                Function returns ``ara::per::PerErrorDomain``


      - Scenario 13: ``PerException`` is thrown by ``PerErrorDomain`` when passed error code

        #. Check that PerException is thrown by PerErrorDomain when passed error code

            **Description**

                Call ``ThrowAsException()`` from ``PerErrorDomain``

            **Expected Result**

                Function throws ``PerException``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtErrors`` and execute ``BtErrors``

         **Expected Result**

            - Output: ``Execution of the binary './BtErrors' with filter '*' was successful``
            - File ``BtErrors.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtErrors_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 13 tests.``
