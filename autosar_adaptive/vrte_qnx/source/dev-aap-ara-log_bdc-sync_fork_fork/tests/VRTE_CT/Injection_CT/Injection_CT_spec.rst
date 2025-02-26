Injection Component Test
========================

- Tests the interaction between :need:`SC_LOG_MSG_HANDLER` and :need:`SC_LOG_DLT_MGR` components.
- An injection message via the Application Control FIFO is sent by :need:`SB_LOG-DLT-DAEMON` to the test application,
  which triggers the callback defined in :need:`SB_LOG-FRAMEWORK-CORE`

Test Specification
------------------

.. test_spec:: VRTE_CT.Injection_CT.test_injection
     :id: TS_CT_INJECTION
     :status: accepted
     :tests: SC_LOG_ADAPTER_R21-11, SC_LOG_DLT_MGR, SWS_AUTOSAR_LOGANDTRACE_EXT_10005
     :tags: test_req_based, test_interface
     :satisfied_by: CT_TC_INJECTION

     **Test Scope:**

          A DLT Client object is instantiated, by passing the host IP address and port no
          as cmd line arguments. Inside the main function, a Logger Context object created
          has its loglevel set to Info initially. We then use a DLT Control callback to set
          the context object's loglevel to Warn, and expect log messages of a lesser severity
          level to be filtered out when the regex comparison set via CMake is performed.

     **Test Design**

          Individual test functions are implemented in a modular manner, one to initialize the
          DLT client object and the other being the main function. The passed cmd line arguments
          are captured inside main() and used to create the DLT Client object. The control test
          set of regex patterns are specified in the ``test_injection.py`` file.

     **Expected Result**

          All test-cases must pass successfully, without any errors reported.
          The regular expression comparison against the control test set of regex patterns
          must succeed, after being captured on console.


Test Results
------------

.. test-file:: Injection_CT Component-Test results
   :id: CT_TC_INJECTION
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :tags: CT
   :auto_suites:
   :auto_cases:
