Example Use cases 
==================

Writing Log messages
---------------------

| Please note that specific log message types are always called on context.
Types- LogFatal(), LogError(), LogWarn(), LogInfo(), LogDebug(), LogVerbose()

.. code-block:: cpp
  :linenos:

   /*
   ********************************************************************************************************************
   *
   * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
   * The reproduction, distribution and utilization of this document as well as the communication of its contents to
   * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
   * All rights reserved in the event of the grant of a patent, utility model or design.
   *
   **********************************************************************************************************************
   */
   Logger& TestCtx0 = CreateLogger("TST0", "test context 0");
   for (u_int8_t cnt{0u}; cnt < LOOP_CNT; ++cnt)
    {
     TestCtx0.LogInfo() << "loopCnt:" << cnt; 
    }

.. code-block:: cpp
  :linenos:

   /*
   ********************************************************************************************************************
   *
   * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
   * The reproduction, distribution and utilization of this document as well as the communication of its contents to
   * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
   * All rights reserved in the event of the grant of a patent, utility model or design.
   *
   **********************************************************************************************************************
   */

   Uint_8 threadID;
   if (TestCtx0.IsLogEnabled(LogLevel::kVerbose)) 
    {
     TestCtx0.LogVerbose() << "IsLogEnabled from thread:" << threadID; 
    }

LogStream 
-----------

LogStream Arguments-
* Logger- Has to be pre-registered before making this function call.
* logLevel- To be specified as per the discretion of developer.

1. Without a registered Context-

.. code-block:: cpp
  :linenos:

   /*
   ********************************************************************************************************************
   *
   * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
   * The reproduction, distribution and utilization of this document as well as the communication of its contents to
   * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
   * All rights reserved in the event of the grant of a patent, utility model or design.
   *
   **********************************************************************************************************************
   */

   LogStream log{LogInfo()};
   log << "example message...";
   log << 123;
   log << "one more part.";
   log.Flush(); // send out what is in the buffer so far
   log << "this is a new message using last stream object";

2. With a registered Context-

.. code-block:: cpp
  :linenos:

   /*
   ********************************************************************************************************************
   *
   * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
   * The reproduction, distribution and utilization of this document as well as the communication of its contents to
   * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
   * All rights reserved in the event of the grant of a patent, utility model or design.
   *
   **********************************************************************************************************************
   */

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

Sync
-------

.. code-block:: cpp
  :linenos:

   /*
   ********************************************************************************************************************
   *
   * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
   * The reproduction, distribution and utilization of this document as well as the communication of its contents to
   * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
   * All rights reserved in the event of the grant of a patent, utility model or design.
   *
   **********************************************************************************************************************
   */

   Logger& Test = CreateLogger("SYN0", "context 0");
   Test.LogInfo() << "Test message 1";
   Test.LogInfo() << "Test message 2";
   ara::log::Sync(); //forward buffered messages to the OS
   #TODO: Add sync options once they are tested


.. _app-example:

Use log framework APIs in an application
------------------------------------------------

.. code-block:: cpp
  :linenos:

   /*
   ********************************************************************************************************************
   *
   * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
   * The reproduction, distribution and utilization of this document as well as the communication of its contents to
   * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
   * All rights reserved in the event of the grant of a patent, utility model or design.
   *
   **********************************************************************************************************************
   */
    
   #include <ara/core/initialization.h>
   #include <ara/log/logging.h>
    
   void test_aralog()
   {
       char buffer[20] = {'H','e','l','l','o',' ','w','o','r','l','d'};
       uint8_t num{127};
       int8_t num2{-127};
    
       ara::core::Initialize();    // overall initialization of AR platform, includes Logging Framework
    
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
       log << "this is a new message using last stream object";
    
       ara::core::Deinitialize(); // overall de-initialization of AR platform, includes Logging Framework
   }

Log Mock
----------

The following mocks are available to be used by developer for Unit tests

* LoggerMock.h
* LoggingMock.h 
* LogStreamStub.h

.. code-block:: cpp
  :linenos:

   /*
   ********************************************************************************************************************
   *
   * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
   * The reproduction, distribution and utilization of this document as well as the communication of its contents to
   * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
   * All rights reserved in the event of the grant of a patent, utility model or design.
   *
   **********************************************************************************************************************
   */

   #include <gmock/gmock.h>
   #include <gtest/gtest.h>
   
   #include <LoggingMock.h>

   class LogMock : public ::testing::Test
   {
       public:
           std::shared_ptr<ara::log::LoggingMock> ara_logging_mock{std::make_shared<ara::log::LoggingMock>()};
           std::shared_ptr<ara::log::LoggerMock> ara_logger_mock{std::make_shared<ara::log::LoggerMock>()};
   };

   TEST_F(LogMock, IdTest)
   {
       ara::log::LogLevel log_level = ara::log::LogLevel::kVerbose;
       ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
       EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
       ara::log::Logger & ctx = ara::log::CreateLogger("ctxId", "ctxDescription");
   
       EXPECT_CALL(*ara_logger_mock, getId()).WillOnce(::testing::Return(std::string("IDT0")));
       EXPECT_EQ(ctx.getId(),"IDT0");
   }