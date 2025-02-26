DisableLogging Component Test
=============================

- This tests the interaction between :need:`SC_LOG_CONFIG` and :need:`SC_LOG_MSG_HANDLER`.
- When the ``DisableLogging`` configuration parameter is set to ``TRUE`` and read in via configuration, it must disable
  the generation of any log messages from within the test application.

Test Specification
------------------

.. test_spec:: VRTE_CT.DisableLogging_CT.test_disable_logging
   :id: TS_CT_DISABLELOGGING
   :status: accepted
   :tests: SWS_LOG_00007, SWS_AUTOSAR_LOGANDTRACE_EXT_10011, SC_LOG_CONFIG, SC_LOG_MSG_PARSER
   :tags: test_interface, test_req_based
   :satisfied_by: CT_TC_DISABLELOGGING

   **Test Scope:**

      ara-log shall disable all the log messages when ``disableLogging`` is set to 1 (True) in ARXML.

   **Test Design:**

      - The application is designed to call ``ara::core::Initialize()`` where the configuration is loaded. A Logger
        Context object is created with its log level set to ``Info``.
      - When logging with DisableLogging set to 1 (true) in flatcfg, the log level given through ``CreateLogger()`` call
        will be overridden and disabled logging is considered and the log level is set to kOff.
      - Hence no log messages are printed.
      - The application also uses ``IsEnabled()`` API with ``LogLevel::kVerbose`` passed as an argument to verify that
        logging is disabled.

   **Expected Result:**

      - The application should execute successfully, without any errors reported.
      - The regular expression comparison against the set of regex patterns mentioned
        in the ``test_disable_logging.py`` file must succeed, after being captured on console.

   Test Cases
   ==========

   **Test Case: DisableLogging_CT**

   Verifies:
      - :need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10011`
      - Interaction between the SW components :need:`SC_LOG_CONFIG` and :need:`SC_LOG_MSG_PARSER`

   ========= ===================================================================== ============================================================
   Test Step Description                                                           Expected Result
   ========= ===================================================================== ============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_CT/DisableLogging_CT/"              reported.
   ========= ===================================================================== ============================================================


Test Results
------------

.. test-file:: DisableLogging_CT Component-Test results
   :id: CT_TC_DISABLELOGGING
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :tags: CT
   :auto_suites:
   :auto_cases:
