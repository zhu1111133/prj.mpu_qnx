DisableLogging Tests
====================

.. test_spec:: SCT_DisableLogging
     :id: TS_COMPONENT_DISABLELOGGING
     :status: accepted
     :tests: SC_LOG_ADAPTER_R21-11

     **Test Scope**

     | ara-log shall disable all the log messages when `disableLogging` is set to 1 (True) in ARXML.

     **Test Design**

     | The application is designed to call ara::core::Initialize() where the configuration is
     | loaded. A Logger Context object is created with its log level set to Info but when logging when
     | disable logging set to 1 (true) in flatcfg, the log level given through CreateLogger() call
     | will be overridden and disabled logging is considered and the log level is set to kOff. Hence no log
     | messages get printed. The application also uses IsEnabled() API with LogLevel::kVerbose
     | passed as an argument to verify that logging is disabled.

     **Expected Result**

     | The application should execute successfully, without any errors reported.
     | The regular expression comparison against the set of regex patterns mentioned
     | in the test_disable_logging.py file must succeed, after being captured on console.


   Test cases
   ==========

   **Test case: DisableLogging_SCT**

   Verifies:
      - Disable Logging

   ara::log shall provide a mechanism to disable the logging by reading flatcfg configuration

   ========= ===================================================================== ============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_SCT/DisableLogging_SCT/"            reported.
