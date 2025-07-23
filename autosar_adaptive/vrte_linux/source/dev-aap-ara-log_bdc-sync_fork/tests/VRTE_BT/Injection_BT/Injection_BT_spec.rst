Injection Tests
================

Tests the injection feature of :need:`SB_LOG-FRAMEWORK-CORE`.

Setup
-----

.. uml::

   () fifo_control
   () fifo_data
   package "process" {
    [BT] - [librb-aralog-if.so] : uses
    [librb-aralog-if.so] - [librb-aralog-core.so] : uses
    fifo_control --> [librb-aralog-core.so]
    [librb-aralog-core.so] <<under test>>
    [librb-aralog-core.so] --> fifo_data
   }


.. test_spec:: VRTE_BT.Injection_BT.test_injection
   :id: TS_BINARY_INJECTION
   :status: accepted
   :tests: PUB_LOG_LOGGING_INTERFACE_R21-11, SWS_AUTOSAR_LOGANDTRACE_EXT_10006, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON

   **Test Scope**

   | ara::log shall create a safe IPC application control to receive injection messages
   | from the logging backend.

   | Multiple Logger Contexts are created, they have log level Info, Verbose and Fatal.
   | We then use a DLT Control callback to set the context object's log level to Warn,
   | and expect log messages of a lesser severity level to be filtered out or shown up again,
   | depending on the previous context log level.

   | For logger creation without context ID, we can also do log level injection, provided
   | we have already information about log level postion (from dlt side) or log offset
   | (from ara::log side). After that, we can change the default log level (e.g., warning)
   | of that logger to whatever log level we want.

   **Test Design**

   | The application has three contexts, which are configured with log level Info, Verbose
   | and Fatal. All has remote logging and a dlt-daemon is running in the background.
   | While the application waits (for the user input) we set all log levels to Warn and
   | write the data to Application Control FIFO (ACF) via Pytest framework. Receiver
   | thread on ara::log reads the ACF and changes the log level to Warn. With the log level
   | set to Warn, messages of a lesser severity level will be discarded or shown up,
   | depending of previous log level. Consumer thread writes the filtered logs to LOG
   | Message FIFO (created by dlt-daemon). DltDaemon uses the LMF to send the logs to Console,
   | Remote.

   **Expected Result**

   | The application should execute successfully, without any errors reported.
   | The regular expression comparison against the set of regex patterns mentioned
   | in the test_injection.py file must succeed, after being captured on console.


   Test cases
   ==========

   **Test case: Injection_IPCApplicationControl**

   Verifies:
      - [:need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10006`] safe IPC application control

   ara::log shall create a safe IPC application control to receive injection messages from the logging backend.

   ========= ===================================================================== ============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_BT/Injection_BT/"                   reported.
   ========= ===================================================================== ============================================================
