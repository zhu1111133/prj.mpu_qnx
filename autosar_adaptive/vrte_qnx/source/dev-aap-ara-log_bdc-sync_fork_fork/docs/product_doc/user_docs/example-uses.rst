.. _example_uses:

*****************
Example Use-Cases
*****************

Streaming Log Messages
======================

- Please note that specific log message types are always called on the Logger/Context instance.
- Types based on the loglevel - LogFatal(), LogError(), LogWarn(), LogInfo(), LogDebug(), LogVerbose()

.. code-block:: cpp
  :linenos:

   Logger& TestCtx0 = CreateLogger("TST0", "test context 0");
   for (u_int8_t cnt{0u}; cnt < LOOP_CNT; ++cnt) {
       TestCtx0.LogInfo() << "loopCnt:" << cnt;
   }

.. code-block:: cpp
  :linenos:

   Uint_8 threadID;
   if (TestCtx0.IsEnabled(LogLevel::kVerbose)) {
       TestCtx0.LogVerbose() << "IsEnabled from thread:" << threadID;
   }


Creating explicit LogStream objects
===================================

.. note::
   Unless absolutely necessary, the AUTOSAR specification strongly discourages the creation of explicit LogStream
   objects, and recommends using the manner described in `Streaming Log Messages`_. It is, however, beneficial when
   generating a high frequency of log messages inside code-blocks or functions.
   
   **Please DO NOT hold global references to a LogStream object or use the same object from multiple threads without any
   synchronization primitive, since accessing a LogStream object is NOT multi-thread safe!**

**LogStream Arguments:**

* ``Logger`` - Has to be pre-registered before making this function call.
* ``LogLevel`` - May be specified as desired by the developer.

Without a registered Context
----------------------------

.. code-block:: cpp
  :linenos:

   LogStream log{LogInfo()};
   log << "example message...";
   log << 123;
   log << "one more part.";
   log.Flush(); // send out what is in the buffer so far
   log << "this is a new message using last stream object";

With a registered Context
-------------------------

.. code-block:: cpp
  :linenos:

   // This call triggers the read of the LOG configuration from flatbuffers/flatcfg
   ara::core::Initialize();

   Logger& TestCtx0 = CreateLogger("TST0", "test context 0");
   LogStream logVerb_TestCtx0{TestCtx0.LogVerbose()};

   for (uint8 cnt=0; cnt < 100; cnt++)
   {
      ctxPerf0.LogInfo() << "loopCnt:" << cnt;
      for (uint8 msgCnt=0; msgCnt < 50; msgCnt++)
      {
        logVerb_TestCtx0 << "msgCnt:" << msgCnt;
        logVerb_TestCtx0.Flush();
        logVerb_TestCtx0 << "msgCnt:" << (msgCnt+1);
        logVerb_TestCtx0.Flush();
        logVerb_TestCtx0 << "msgCnt:" << (msgCnt+2);
        logVerb_TestCtx0.Flush();
      }
   }
   logVerb_ctxPerf0.Flush();

   ara::core::Deinitialize();


.. _app-sync-example:

Sync() API
==========

- The :cpp:func:`ara::log::Sync` API is provided for use-cases where time-critical reception of log messages is expected.
- An example could be a test-case that expects a log message to be received immediately, before a timeout expires and
  the test-case fails.
- :need:`DD_LOG_CONSOLE_SYNC` further explains the rationale and design-decision behind providing this API.
- ``Sync()`` is a **blocking call** i.e it blocks until all messages currently present inside ara-log library ringbuffer
  are dequeued and flushed to the registered LogSinks (Console, Remote, File) before returning to its caller.
- The API is designed to take effect **ONLY** when a Console LogSink is configured/added. If a user application has
  configured Remote or File LogSinks, a call to ``Sync()`` is non-blocking and has no effect.
- Other threads which invoke :cpp:func:`ara::log::LogStream::Flush` or destructor of ``LogStream`` :cpp:func:`ara::log::LogStream::~LogStream` will be 
  blocked until ``Sync()`` is completed.

.. code-block:: cpp
  :linenos:

   // Ensure that a console LogSink has been configured via arxml/flatcfg
   ara::core::Initialize();

   Logger& Test = CreateLogger("SYN0", "context 0");
   Test.LogInfo() << "Test message 1";
   Test.LogInfo() << "Test message 2";
 
   // Blocks until ALL buffered messages are forwarded to the Console and any other registered LogSink
   ara::log::Sync();

   ara::core::Deinitialize();


.. _withloc_api_example:

WithLocation() API
==================

- The ``WithLocation()`` API can be used to add SourceFileName and SourceCodeLine information into a log message.
- The information is formatted and prepended to the message payload, as per the Adaptive Platform specification.
- Please note, that the API **ONLY** takes effect if called **before** logging any other data into the stream buffer -
  otherwise, it has no impact (the call is simply ignored)

.. code-block:: cpp
  :linenos:

   ara::core::Initialize();

   Logger& Test = CreateLogger("SYN0", "context 0");
   // Positive Case: FileName and SourceLine are pre-pended into the log message
   // The expected message format should be, according to SWS_LOG_00129, <FileName>:<LineNum> <Payload>
   Test.LogInfo().WithLocation("MyTest.cpp", 10) << "Test Payload, with SourceFileName and SourceCodeLine data!";
    
   // Negative Case: Some payload has been logged before WithLocation() is called
   auto stream{Test.LogInfo()};
   stream << "Before calling WithLocation():";
   stream.WithLocation("MyTest.cpp", 20); // API will have NO effect
   stream << "Alas! No FileName or SourceLine info available";
   stream.Flush();

    ara::core::Deinitialize();


.. _argwrapper_api_example:

ArgumentWrapper Type and Arg() API
==================================

- The ``Arg()`` API allows users to create custom objects of type ``ArgumentWrapper`` that can then be logged via the
  LogStream overload for the type.
- 3 attributes are supported for the ArgumentWrapper type:

  - Value (19, 273, 35.24)
  - Name ("Speed", "Temperature", "Cost")
  - Unit ("km/hr", "Kelvin", "USD")

- The Name and Unit attributes are optional, and can be omitted if not required.

.. code-block:: cpp
  :linenos:

    ara::core::Initialize();
    Logger& Test = CreateLogger("TEST", "context 0");

    auto speed_arg = ara::log::Arg(190, "Speed", "km/hr");
    Test.LogWarn() << "Overspeed! " << speed_arg;

    uint8_t day = 24;
    auto day_arg = ara::log::Arg(day, "Day of the Month");
    Test.LogInfo() << day_arg;

    auto temp_arg = ara::log::Arg(100);
    Test.LogVerbose() << temp_arg;

    ara::core::Deinitialize();


.. _app-example:

Usage of LOG APIs in an application
===================================

.. code-block:: cpp
  :linenos:

   #include <ara/core/initialization.h>
   #include <ara/log/logging.h>
    
   void test_aralog() {
       char buffer[20] = {'H','e','l','l','o',' ','w','o','r','l','d'};
       uint8_t num{127};
       int8_t num2{-127};
    
       // This call triggers the initialization of the LOG library, which then reads the LOG configuration from flatbuffers/flatcfg
       ara::core::Initialize();
    
       Logger& ctx_test = CreateLogger("TF0", "test context 0");    //CreateLogger() API to create an application context, here CtxID = 'TF0'
    
       ctx_test.LogInfo() << 1u << 2L << "bla" << 1.23f << buffer << false << true;    //LogInfo() is called on the context to denote the severity level of the dlt log, here severity level = 'Info'
    
       // The temp LogStream object created by invoking ctx_test.LogInfo() is destroyed after this statement is executed
       // In the LogStream destructor, Flush() is implicitly invoked - flushing the internal ara-log buffer, framing the entire data below as the payload of 1 single DLT message
       ctx_test.LogInfo() << "some raw data:" << RawBuffer(buffer);
    
       ctx_test.LogInfo() << "some number in hex:" << HexFormat(num);
       ctx_test.LogInfo() << "some number in bin:" << BinFormat(num);
    
       ctx_test.LogInfo() << "some negative number in hex:" << HexFormat(num2);
       ctx_test.LogInfo() << "some negative number in bin:" << BinFormat(num2);
    
       ctx_test.LogInfo() << "some big big number in hex:" << HexFormat(9223372036854775807);
       ctx_test.LogInfo() << "some big big number in bin:" << BinFormat(9223372036854775807);
    
    
       // The below example is generally DISCOURAGED to be used in application code, unless it is highly necessary to reuse the LogStream object to chain multiple arguments over multiple linesinto a single log message
       // In general, the preferred method are the example statements above - <Logger_object>.Log<Severity_Level>() approach as mandated by the Adaptive Platform specification
       LogStream log{ctx_test.LogInfo()};
       log << "message builder...";
       log << 123;
       log << "one more part.";
       log.Flush();  // Flush() is called to send out what is in the buffer so far...

       // Next message will not be forwarded as LogStream destructor will be invoked after ara::core::Deinitialize()
       // To have this forwarded, LogStream.Flush() needs to be explicitly called
       log << "this is a new message using last stream object";
    
       // DO NOT FORGET TO CALL THIS API before application exit - else users will observe segmentation faults/crashes
       ara::core::Deinitialize();
   }


Log Mocks
=========

The following mocks are provided to users of the LOG service, to be used in their respective Unit tests -

* LoggerMock.h
* LoggingMock.h 
* LogStreamStub.h

.. code-block:: cpp
  :linenos:

   #include <gmock/gmock.h>
   #include <gtest/gtest.h>
   
   #include <LoggingMock.h>

   class LogMock : public ::testing::Test {
       public:
           std::shared_ptr<ara::log::LoggingMock> ara_logging_mock{std::make_shared<ara::log::LoggingMock>()};
           std::shared_ptr<ara::log::LoggerMock> ara_logger_mock{std::make_shared<ara::log::LoggerMock>()};
   };

   TEST_F(LogMock, IdTest) {
       ara::log::LogLevel log_level = ara::log::LogLevel::kVerbose;
       ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
       EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
       ara::log::Logger & ctx = ara::log::CreateLogger("ctxId", "ctxDescription");
   
       EXPECT_CALL(*ara_logger_mock, getId()).WillOnce(::testing::Return(std::string("IDT0")));
       EXPECT_EQ(ctx.getId(),"IDT0");
   }


Generate minimal LOG configuration
==================================

.. literalinclude:: ../arxml/config.arxml
   :language: xml
   :linenos:

.. code-block:: bash
   :linenos:

   source activate.sh
   VRTE_FS="${VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs"
   $VRTE_FS -b <base folder> -fp "**.arxml" flatc -bin -functioncluster LOG -o <output_folder>


.. _custom_ipc_path_example:

Using custom IPC Path
=====================

This section describes the common LOG process startup procedure, when specifying a custom IPC path.

.. note::
   Environment variables in the Adaptive Autosar world are generally specified inside the Execution Manifest of each process.
   Hence, it may also be used to set the value for ``DLT_PIPE_DIR``. For test applications that do not depend on EXM, the
   export can be performed manually.

.. code-block:: bash
   :emphasize-lines: 3,12

   # start DLT Daemon by passing the custom IPC path to "-t" cmd line argument
   export ECUCFG_ENV_VAR_ROOTFOLDER=<dlt-daemon configuration path>
   /opt/vrte/dev-aap-dlt/bin/rb-dltd -t <IPC path>

   # Setup the application process environment
   export LD_LIBRARY_PATH=<library path>
   export ECUCFG_ENV_VAR_ROOTFOLDER=<log library configuration path>

   # IF needed, enable the internal logging option for the ara-log library
   export ENABLE_INTERNAL_LOG=ON;

   # Export the same custom IPC path passed to DLT Daemon for the ara-log library & start the process
   export DLT_PIPE_DIR=<IPC path>
   /opt/vrte/test/bin/RemoteSink_BT
