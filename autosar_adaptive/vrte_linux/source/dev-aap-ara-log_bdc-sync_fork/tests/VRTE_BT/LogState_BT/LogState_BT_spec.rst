LogState Tests
==============

Tests the log state change feature of :need:`SB_LOG-FRAMEWORK-CORE`.

Control Flow
------------

.. uml::

   actor "LogState_BT" as BT
   entity "ara_core_fcinit" as INIT
   entity "LogManager" as LM
   entity "Receiver thread" as RCVTHR
   entity "Application Control FIFO" as ACF
   entity "Pytest Framework" as TF

   BT -> INIT : ara::core::Initialize()
   INIT -> ACF : creates
   INIT -> LM :  Initialize()
   LM -> RCVTHR: Setup()/Start()
   BT -> LM : ara::log::RegisterConnectionStateHandler(first_callback)
   LM -> LM : SetConnectionStateHandler(first_callback)
   BT -> BT : first_future waits until first_callback is called

   TF -> ACF : writes (set client_state to kNotConnected)
   TF -> TF : sleep()
   RCVTHR <-- ACF : reads
   RCVTHR --> LM : LogStateChange(ClientState)
   LM -> LM : FireConnectionStateHandler()

   BT -> BT : first_future is ready
   BT -> BT : output ClientState to console

   BT -> LM : ara::log::RegisterConnectionStateHandler(second_callback)
   LM -> LM : SetConnectionStateHandler(second_callback)
   BT -> BT : second_future waits until second_callback is called

   TF -> ACF : writes (set client_state to kConnected)
   TF -> TF : sleep()
   RCVTHR <-- ACF : reads
   RCVTHR --> LM : LogStateChange(ClientState)
   LM -> LM : FireConnectionStateHandler()

   BT -> BT : second_future is ready
   BT -> BT : output ClientState to console

   TF -> TF : assert the console output


.. test_spec:: VRTE_BT.LogState_BT.test_log_state
   :id: TS_BINARY_LOGSTATE
   :status: accepted
   :tests:  SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, SB_LOG-DLT-DAEMON, PUB_LOG_LOGGING_INTERFACE_R21-11, SWS_LOG_00205

   **Test Scope**

   | This test verifies the behaviour of the log library when it receives log state change
   | messages from the logging backend.

   **Test Design**

   | 1. The application is configured with console logging and with dlt-daemon running
   |    in the background and not conneted to any client. By default the connection state would be
        `kUnknown`.
   | 2. A Connection State Handler is registered  using `ara::log::RegisterConnectionStateHandler()`
   |    to log the connection status to console.
   | 3. While the application waits for given TIMEOUT, the log state is changed to `kNotConnected`
        by writing the data to Application Control FIFO (ACF) via Pytest framework.
   | 4. Receiver thread on ara::log reads the ACF and changes the log state to kConnected and
   |    invokes Connection State Handler.
   | 5. The behavior is tested with a second callback registered changing state to `kConnected` as well.
   | 6. The logs are verified after a state change message was transmitted using Pytest framework.

   **Expected Result**

   | The application should execute successfully, without any errors reported.
   | The regular expression comparison against the set of regex patterns mentioned
   | in the test_log_state.py file must succeed, after being captured on console.

   Test cases
   ==========

   **Test case: LogState_LogStateChange**

   Verifies:
      - Log State Change Behaviour

   ara::log shall create a safe IPC application control to receive injection messages from the logging backend.
   The client state is updated and a ConnectionStateHandler is called if registered using `RegisterConnectionStateHandler`
   The state change should be visible in the console logs.

   ========= ===================================================================== ============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_BT/LogState_BT/"                    reported.
   ========= ===================================================================== ============================================================
