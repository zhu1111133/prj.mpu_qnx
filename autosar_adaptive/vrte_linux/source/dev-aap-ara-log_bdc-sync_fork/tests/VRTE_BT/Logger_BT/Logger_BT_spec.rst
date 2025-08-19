Logger Tests
============

.. test_spec:: LoggerTest
     :id: TS_BINARY_LOGGER
     :status: accepted
     :tests: SWS_LOG_00005, SWS_LOG_00098, SWS_LOG_00070, PUB_LOG_LOGGER_INTERFACE_R21-11, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF

     **Test Design**

     | Google test framework, with usage of the CreateLogger and GetId APIs.

     **Test Scope**

     | Logger objects are created via CreateLogger API with a specific context ID.
     | The provided context ID is retrieved via the GetId API and compared.
     | Built-in operators for natively supported types are tested.

     **Expected Result**

     | All test-cases must pass successfully, without any errors reported.
