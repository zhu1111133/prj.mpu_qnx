Public_Interface Tests
======================

.. test_spec:: VRTE_BT.Public_Interface_BT.test_pub_interface
     :id: TS_BINARY_PUBLIC_INTERFACE
     :status: accepted
     :tests: SWS_LOG_00062, SWS_AUTOSAR_LOGANDTRACE_EXT_10003, SWS_LOG_00126, SWS_LOG_00129, SWS_LOG_00125, SWS_LOG_00128, SWS_AUTOSAR_LOGANDTRACE_EXT_00128, SB_LOG-FRAMEWORK-IF

     **Test Design**
        **Setup**
          1. A Logger Context object is created inside the main() function.
          2. The Logger is then used to log the following set of payload types -
             a. core::String
             b. core::InstanceSpecifier
             c. core::Span< const core::Byte >
             d. Permutations of std::chrono, based on resolution
             e. Filename and linenumber [using the WithLocation() API]
          3. pytest is used to validate if all the different payload strings are printed onto the console.

        **Pre-requisites**
          1. The test DIA flatcfg file (log_rb_dm__prp_class1_SWCL_flatcfg.bin) is available in the test workspace.
          2. The ECUCFG_ENV_VAR_ROOTFOLDER environmental variable is exported for the example test process rb_dm.

        **Executing the test**
          
          1. Build the dev-aap-ara-log repo with tests enabled, to generate the ara-log libraries and Public_Interface_BT test binary.
          3. Execute the Public_Interface_BT binary using the command `pytest -s tests/VRTE_BT/Public_Interface_BT`

        **Expected Result**
          1. All test-cases must pass successfully, without any errors reported.
          2. The console prints on test execution captured by pytest are successfully validated via a regex comparison.

        **Test Case:**
        Verify that the LogStream operator << overload is invoked for the core::String/StringView types from the ara-log interface lib.

        **Verifies:**
        - :need:`SWS_LOG_00062`
        - :need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10003`

        **Expected Result:**
        The core::String/StringView data provided are streamed out successfully as the payload of log messages.
        The console output is captured and matched against the expected regex pattern format of the payload data.

        **Test Case:**
        Verify that the LogStream operator << overload for the core::InstanceSpecifier type is invoked from the ara-log interface lib.

        **Verifies:**
        - :need:`SWS_LOG_00126`

        **Expected Result:**
        The core::InstanceSpecifier data provided is streamed out successfully as the payload of a log message.
        The console output is captured and matched against the expected regex pattern format of the payload data.

        **Test Case:**
        Verify that the LogStream WithLocation() API is invoked for the provided data in the ara-log interface lib.

        **Verifies:**
        - :need:`SWS_LOG_00129`

        **Expected Result:**
        The source filename and line data provided is streamed out successfully as the payload of a log message.
        The console output is captured and matched against the expected regex pattern format of the payload data.

        **Test Case:**
        Verify that the LogStream operator << overload for the std::chrono type is invoked from the ara-log interface lib.

        **Verifies:**
        - :need:`SWS_LOG_00125`

        **Expected Result:**
        The std::chrono data provided is streamed out successfully as the payload of log messages.
        The console output is captured and matched against the expected regex pattern format of the payload data.

        **Test Case:**
        Verify that the LogStream operator << overload for the core::Span<core::Byte> type is invoked from the ara-log interface lib.

        **Verifies:**
        - :need:`SWS_LOG_00128`
        - :need:`SWS_AUTOSAR_LOGANDTRACE_EXT_00128`

        **Expected Result:**
        The core::Span<core::Byte> data provided is streamed out successfully as the payload of log messages.
        The console output is captured and matched against the expected regex pattern format of the payload data.
